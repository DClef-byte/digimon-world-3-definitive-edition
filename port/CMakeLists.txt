# The PC port (docs/PORT.md): the game's C units, its adapter (port/game/: the
# probes, the mods, the asm data stand-ins; game.json) and psxstack (the runtime, the Psy-Q shim, the build) linked
# into one host binary, build/port/dw2003.
#
#   cmake -S port -B build/port -G Ninja && cmake --build build/port && build/port/dw2003 --max-frames 60
#
# psxstack is the submodule at ../psxstack (PSXSTACK_DIR; scripts/worktree_init.sh checks it out at the pin, and
# offline links the sibling clone there instead); tools/port_inputs.py writes the
# build inputs psxstack_add_game() takes (build/port/gen/inputs/: the units, the overlays, the tag sites, the
# volatile ranges) from the tracked sources at configure time. The PS1 build (configure.py, build.ninja) is untouched.
cmake_minimum_required(VERSION 3.20)
project(dw2003port C)

get_filename_component(DW3_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(PSXSTACK_DIR "${DW3_ROOT}/psxstack" CACHE PATH "The psxstack checkout (the submodule; or another checkout of the stack)")
if(NOT EXISTS "${PSXSTACK_DIR}/cmake/psxstack.cmake")
    message(FATAL_ERROR "psxstack not found at ${PSXSTACK_DIR}: the submodule is not checked out (git submodule update "
                        "--init psxstack, or scripts/worktree_init.sh; or -DPSXSTACK_DIR=<path>)")
endif()
if(EXISTS "${DW3_ROOT}/tools/venv/bin/python" AND NOT PSXSTACK_PYTHON)
    set(PSXSTACK_PYTHON "${DW3_ROOT}/tools/venv/bin/python" CACHE FILEPATH "" FORCE)
elseif(NOT PSXSTACK_PYTHON)
    find_program(PSXSTACK_PYTHON NAMES python3 python REQUIRED)
endif()
# The built tools (SDL3, DXC) are this checkout's tools/ (the main checkout's in a worktree, linked there).
if(NOT PSXSTACK_TOOLS_DIR)
    set(PSXSTACK_TOOLS_DIR "${DW3_ROOT}/tools" CACHE PATH "" FORCE)
endif()
set(PSXSTACK_VERSION_ROOT "${DW3_ROOT}" CACHE PATH "" FORCE)   # the game's tags name the build
include("${PSXSTACK_DIR}/cmake/psxstack.cmake")

# ---- The build inputs (tools/port_inputs.py), regenerated when their sources change.
set(DW3_INPUTS "${CMAKE_BINARY_DIR}/gen/inputs")
execute_process(COMMAND "${PSXSTACK_PYTHON}" "${DW3_ROOT}/tools/port_inputs.py" --out "${DW3_INPUTS}"
                RESULT_VARIABLE r OUTPUT_VARIABLE out ERROR_VARIABLE err)
if(NOT r EQUAL 0)
    message(FATAL_ERROR "tools/port_inputs.py failed:\n${out}${err}")
endif()
string(STRIP "${out}" out)
message(STATUS "${out}")
# The Velvet Room's score (tools/gen_velvet_music.py): from the committed MIDI in port/music/, no disc needed, so every
# platform's build has it (the piano it borrows is read from the player's disc at run time). The .inc is gitignored.
execute_process(COMMAND "${PSXSTACK_PYTHON}" "${DW3_ROOT}/tools/gen_velvet_music.py" --apply --quiet
                RESULT_VARIABLE velvet_music_r OUTPUT_VARIABLE velvet_music_out ERROR_VARIABLE velvet_music_out)
if(NOT velvet_music_r EQUAL 0)
    message(FATAL_ERROR "tools/gen_velvet_music.py failed:\n${velvet_music_out}")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${DW3_ROOT}/tools/gen_velvet_music.py"
             "${DW3_ROOT}/port/music/Persona 5 - Aria of the Soul - Octet - Aragi Shota.mid")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/game/definitive_velvet_music.inc")
    set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/game/definitive_velvet_music.c" PROPERTIES
                                OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/game/definitive_velvet_music.inc")
endif()
# Digimon Adventure ("Butter-Fly") score (tools/gen_adventure_music.py): the same, from port/music/ (the guitar it
# borrows is read from the player's disc at run time). The .inc is gitignored.
execute_process(COMMAND "${PSXSTACK_PYTHON}" "${DW3_ROOT}/tools/gen_adventure_music.py" --apply --quiet
                RESULT_VARIABLE adventure_music_r OUTPUT_VARIABLE adventure_music_out ERROR_VARIABLE adventure_music_out)
if(NOT adventure_music_r EQUAL 0)
    message(FATAL_ERROR "tools/gen_adventure_music.py failed:\n${adventure_music_out}")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${DW3_ROOT}/tools/gen_adventure_music.py"
             "${DW3_ROOT}/port/music/Digimon Adventure OP1 - Butterfly (Full) - Octet - Thymm Rayne.mid")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/game/definitive_adventure_music.inc")
    set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/game/definitive_adventure_music.c" PROPERTIES
                                OBJECT_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/game/definitive_adventure_music.inc")
endif()
file(GLOB DW3_CONFIG_DEPS "${DW3_ROOT}/config/*.symbols.txt" "${DW3_ROOT}/config/wstag/*.symbols.txt")
file(GLOB DW3_ADAPTER_SRCS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/game/*.c")
# Vendored (docs/THIRD_PARTY.md): cJSON, the expansion save's JSON (game/definitive_expansion.c). Built as the adapter is,
# -Werror included; it is clean at -Wall -Wextra.
list(APPEND DW3_ADAPTER_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cjson/cJSON.c")

# -O2 for the game's own C crashes at boot here: sound_init -> sound_update_loading -> cdload_get_subfile, SIGSEGV,
# reproducible (three runs out of three, and a core dump with that stack). Under -O0 it does not, so the decompilation
# has undefined behaviour the optimiser is entitled to exploit. The game's objects stay at -O0 until it is found.
# A Release build (the release's packages: .ci-cd/linux/package_appimage.sh, .ci-cd/windows/package_windows.sh) would compile
# them at the build type's -O3: they stay at -O0 there too, the level the tests and the handheld run them at (the
# runtime, the shim and the renderers keep their -O3). -DPSXSTACK_GAME_OPT= (empty) gives the game -O3 back.
if(NOT DEFINED PSXSTACK_GAME_OPT AND (CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo" OR CMAKE_BUILD_TYPE STREQUAL "MinSizeRel"))
    set(PSXSTACK_GAME_OPT -O0)
endif()

if(ANDROID)
    psxstack_add_game(main
        GAME_JSON "${CMAKE_CURRENT_SOURCE_DIR}/game/game.json"
        UNITS "${DW3_INPUTS}/units.txt"
        MAIN_UNIT "${DW3_ROOT}/src/main/main.c"
        OVERLAYS "${DW3_INPUTS}/overlays.txt"
        TAG_SITES "${DW3_INPUTS}/tag_sites.txt"
        EXE_SYMBOLS "${DW3_ROOT}/config/symbol_addrs.txt"
        VOLATILE "${DW3_INPUTS}/volatile.txt"
        GTEMAC "${DW3_ROOT}/include/psyq/gtemac.h"
        INCLUDE_DIRS "${DW3_ROOT}/include" "${DW3_ROOT}"
        ADAPTER ${DW3_ADAPTER_SRCS}
        MODS_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/mods"
        DEFINES NON_MATCHING
        CONFIGURE_DEPENDS "${DW3_ROOT}/tools/port_inputs.py" "${DW3_ROOT}/config/wstag.txt" "${DW3_ROOT}/config/wstag_c.txt"
                          "${DW3_ROOT}/src/main/overlay.c" "${DW3_ROOT}/src/fieldstg/fieldstg_80087DB0.c"
                          "${DW3_ROOT}/tests/replay/replay.py" ${DW3_CONFIG_DEPS})

    target_sources(main PRIVATE
        "${DW3_ROOT}/launcher/main_android.c"
        "${DW3_ROOT}/launcher/ui.c"
        "${DW3_ROOT}/launcher/plat.c"
        "${DW3_ROOT}/launcher/cfg.c"
        "${DW3_ROOT}/launcher/migrate.c"
        "${DW3_ROOT}/launcher/loading.c"
        "${DW3_ROOT}/launcher/cloud.c"
        "${DW3_ROOT}/launcher/update.c"
        "${DW3_ROOT}/launcher/sha256.c"
        "${DW3_ROOT}/launcher/assets/assets.c"
        "${DW3_ROOT}/android/android_entry.c"
        "${DW3_ROOT}/android/touch_pad.c"
    )
    target_compile_definitions(main PRIVATE HAVE_SDL3 DW3_TARGET_ANDROID)
    target_include_directories(main PRIVATE "${DW3_ROOT}/launcher" "${DW3_ROOT}/android")
else()
    # Windows: the game's own resource script (the icon, the manifest and the version information; the stack's default has the
    # manifest only). The version is the release's X.Y.Z (PSXSTACK_VERSION, as the launcher's), else 0.0.0.0 and "dev".
    set(DW3_GAME_RC "")
    if(WIN32)
        set(DW3_GAME_VERSION "dev")
        set(DW3_RC_NUM "0,0,0,0")
        if("$ENV{PSXSTACK_VERSION}" MATCHES "^v?([0-9]+[.][0-9]+[.][0-9]+)$")
            set(DW3_GAME_VERSION "${CMAKE_MATCH_1}")
            string(REPLACE "." "," DW3_RC_NUM "${DW3_GAME_VERSION},0")
        endif()
        set(DW3_ICON "${DW3_ROOT}/launcher/windows/dw2003.ico")
        set(DW3_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/windows/dw2003.manifest")
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/windows/dw2003.rc.in" "${CMAKE_BINARY_DIR}/gen/dw2003.rc" @ONLY)
        set(DW3_GAME_RC "${CMAKE_BINARY_DIR}/gen/dw2003.rc")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${DW3_ICON}" "${DW3_MANIFEST}")
    endif()
    psxstack_add_game(dw2003
        RC "${DW3_GAME_RC}"
        GAME_JSON "${CMAKE_CURRENT_SOURCE_DIR}/game/game.json"
        UNITS "${DW3_INPUTS}/units.txt"
        MAIN_UNIT "${DW3_ROOT}/src/main/main.c"
        OVERLAYS "${DW3_INPUTS}/overlays.txt"
        TAG_SITES "${DW3_INPUTS}/tag_sites.txt"
        EXE_SYMBOLS "${DW3_ROOT}/config/symbol_addrs.txt"
        VOLATILE "${DW3_INPUTS}/volatile.txt"
        GTEMAC "${DW3_ROOT}/include/psyq/gtemac.h"
        INCLUDE_DIRS "${DW3_ROOT}/include" "${DW3_ROOT}"
        ADAPTER ${DW3_ADAPTER_SRCS}
        MODS_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/mods"
        DEFINES NON_MATCHING
        CONFIGURE_DEPENDS "${DW3_ROOT}/tools/port_inputs.py" "${DW3_ROOT}/config/wstag.txt" "${DW3_ROOT}/config/wstag_c.txt"
                          "${DW3_ROOT}/src/main/overlay.c" "${DW3_ROOT}/src/fieldstg/fieldstg_80087DB0.c"
                          "${DW3_ROOT}/tests/replay/replay.py" ${DW3_CONFIG_DEPS})
endif()
