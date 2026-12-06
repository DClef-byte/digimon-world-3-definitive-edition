#!/bin/bash
# build_android.sh: build the Android (arm64-v8a) APK using .ci-cd/android/Dockerfile (or host SDK/NDK if
# DW3_ANDROID_LOCAL=1). Outputs dist/dw2003-<version>-android-arm64-v8a.apk.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"   # .ci-cd/android/: the Dockerfile
REPO="$(cd "$HERE/../.." && pwd)"
IMAGE="dw3-android-builder:latest"

if [ -n "${DW3_VERSION:-}" ]; then
    VER=${DW3_VERSION#v}
else
    stamp=$(git -C "$REPO" describe --tags --match "v[0-9]*.[0-9]*.[0-9]*" --always --dirty)
    case "$stamp" in
        v[0-9]*) VER=${stamp#v} ;;
        *) VER=dev-$stamp ;;
    esac
fi
export DW3_VERSION="$VER"

if [ "${DW3_ANDROID_LOCAL:-0}" = "1" ]; then
    echo "=== Building Android APK locally ($VER, arm64-v8a) ==="
    gradle -p "$REPO/android" --no-daemon assembleRelease
else
    if ! command -v docker >/dev/null 2>&1; then
        echo "Error: docker is required (or set DW3_ANDROID_LOCAL=1 with ANDROID_HOME/NDK/SDL2)." >&2
        exit 1
    fi
    if [ "${DW3_REBUILD_IMAGE:-0}" = "1" ] || ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
        echo "Building Android toolchain image $IMAGE..."
        docker build -t "$IMAGE" -f "$HERE/Dockerfile" "$HERE"
    fi
    echo "=== Building Android APK in Docker ($VER, arm64-v8a) ==="
    mkdir -p "$REPO/.dumps/gradle-home" "$REPO/.dumps/android-home" "$REPO/.dumps/android-shaders"
    for hlsl in "$REPO"/psxstack/shaders/*.hlsl; do
        name=$(basename "$hlsl" .hlsl)
        case "$name" in
            *.vert) prof=vs_6_0 ;;
            *.frag) prof=ps_6_0 ;;
            *) continue ;;
        esac
        spv="$REPO/.dumps/android-shaders/${name}.spv"
        if [ ! -f "$spv" ] || [ "$hlsl" -nt "$spv" ]; then
            "$REPO/tools/dxc/bin/dxc" -T "$prof" -E main -spirv -fspv-target-env=vulkan1.0 -WX -Fo "$spv" "$hlsl"
        fi
    done
    cat > "$REPO/.dumps/dxc-android-wrap.sh" <<'EOF'
#!/bin/sh
out=""
src=""
prev=""
for a in "$@"; do
    if [ "$prev" = "-Fo" ]; then out="$a"; fi
    prev="$a"
    src="$a"
done
name=$(basename "$src" .hlsl)
cp "/work/.dumps/android-shaders/${name}.spv" "$out"
EOF
    chmod +x "$REPO/.dumps/dxc-android-wrap.sh"
    # The SDL source the build compiles, with scripts/setup.sh's patches (SDL3_PATCHES there): unpacked again when the
    # list of patches changes (the stamp holds their checksums).
    SDL3_PATCHES="sdl3-d3d12-descriptor-overflow.patch sdl3-vulkan-bind-changed-sets.patch"
    SDL3_STAMP=$(cd "$REPO/scripts" && cat $SDL3_PATCHES | sha256sum | cut -c1-16)
    if [ -f "$REPO/tools/src/SDL3-3.4.18.tar.gz" ] &&
        [ "$(cat "$REPO/.dumps/SDL3-3.4.18/.dw3-patches" 2>/dev/null)" != "$SDL3_STAMP" ]; then
        [ -d "$REPO/.dumps/SDL3-3.4.18" ] && mv "$REPO/.dumps/SDL3-3.4.18" "$REPO/.dumps/SDL3-3.4.18.old-$(date +%s)"
        tar -xzf "$REPO/tools/src/SDL3-3.4.18.tar.gz" -C "$REPO/.dumps"
        for p in $SDL3_PATCHES; do
            patch -d "$REPO/.dumps/SDL3-3.4.18" -p1 --quiet < "$REPO/scripts/$p" || { echo "Error: $p does not apply" >&2; exit 1; }
        done
        echo "$SDL3_STAMP" > "$REPO/.dumps/SDL3-3.4.18/.dw3-patches"
    fi
    SDL3_ENV=""
    if [ -f "$REPO/.dumps/SDL3-3.4.18/CMakeLists.txt" ]; then
        SDL3_ENV="/work/.dumps/SDL3-3.4.18"
    fi
    ABI_PROP=""
    if [ -n "${DW3_ANDROID_ABI:-}" ]; then
        ABI_PROP="-PabiFilters=${DW3_ANDROID_ABI}"
    fi
    # The release key (android/app/build.gradle): the keystore is mounted read-only, the passwords pass by name only.
    KEY_ARGS=()
    if [ -n "${DW3_ANDROID_KEYSTORE:-}" ]; then
        [ -f "$DW3_ANDROID_KEYSTORE" ] || { echo "Error: DW3_ANDROID_KEYSTORE=$DW3_ANDROID_KEYSTORE is not a file" >&2; exit 1; }
        KEY_ARGS=(-v "$(realpath "$DW3_ANDROID_KEYSTORE"):/run/dw3-release.jks:ro" -e DW3_ANDROID_KEYSTORE=/run/dw3-release.jks
                  -e DW3_ANDROID_KEYSTORE_PASSWORD -e DW3_ANDROID_KEY_ALIAS -e DW3_ANDROID_KEY_PASSWORD)
        echo "Signing with the release key ($DW3_ANDROID_KEYSTORE)"
    else
        echo "Warning: DW3_ANDROID_KEYSTORE is not set; the APK is signed with a debug key and will not install over one signed with the release key" >&2
    fi
    DW3_COMMIT=$(git -C "$REPO" rev-parse HEAD 2>/dev/null || echo unknown)
    run_gradle() {
        docker run --rm -u "$(id -u):$(id -g)" \
            -e DW3_VERSION \
            -e DW3_ANDROID_APP_SUFFIX \
            -e DW3_ANDROID_APP_LABEL \
            -e PSXSTACK_VERSION="$DW3_VERSION" \
            -e PSXSTACK_COMMIT="$DW3_COMMIT" \
            "${KEY_ARGS[@]}" \
            ${SDL3_ENV:+-e SDL3_ANDROID_DIR="$SDL3_ENV"} \
            -e HOME=/work/.dumps/android-home \
            -e ANDROID_USER_HOME=/work/.dumps/android-home/.android \
            -e GRADLE_USER_HOME=/work/.dumps/gradle-home \
            -v "$REPO:/work" \
            -w /work/android \
            "$IMAGE" \
            gradle --no-daemon ${ABI_PROP} -PdxcPath=/work/.dumps/dxc-android-wrap.sh assembleRelease
    }
    # Maven Central and the Gradle plugin portal answer CI runners with 429 (Too Many Requests) or a 5xx now and then:
    # a build that failed only on fetching dependencies is tried again after a pause; any other failure stops at once.
    GRADLE_LOG="$REPO/.dumps/android-gradle.log"
    for attempt in 1 2 3; do
        if run_gradle 2>&1 | tee "$GRADLE_LOG"; then break; fi
        if [ "$attempt" = 3 ] || ! grep -q -E "Could not (resolve|GET|HEAD)|status code (429|5[0-9][0-9])|Read timed out|Connection reset" "$GRADLE_LOG"; then
            exit 1
        fi
        echo "::warning::gradle could not fetch its dependencies (attempt $attempt of 3): trying again in $((attempt * 45)) s"
        sleep $((attempt * 45))
    done
fi

APK_SRC="$REPO/android/app/build/outputs/apk/release/app-release.apk"
[ -f "$APK_SRC" ] || { echo "Error: APK not produced at $APK_SRC" >&2; exit 1; }
mkdir -p "$REPO/dist"
APK_OUT="$REPO/dist/dw2003-${VER}-android-${DW3_ANDROID_ABI:-arm64-v8a}.apk"
cp "$APK_SRC" "$APK_OUT"
(cd "$REPO/dist" && sha256sum "$(basename "$APK_OUT")" > SHA256SUMS-android)
echo "=== Android APK ready: $APK_OUT ==="
ls -lh "$APK_OUT"
