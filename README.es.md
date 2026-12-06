<p align="center"><img src="docs/images/definitive/hero.svg" width="900" alt="Digimon World 3: Definitive Edition. Encuentra la debilidad. Aturde. Uno más. Pasa el testigo."></p>

<p align="center"><a href="README.md">English</a> · <a href="README.pt-BR.md">Português (Brasil)</a> · <a href="README.fr.md">Français</a> · <a href="README.de.md">Deutsch</a> · <a href="README.it.md">Italiano</a> · <b>Español</b></p>

<p align="center"><a href="https://dw3-definitive.pages.dev/">Sitio de Digimon World 3: Definitive Edition</a></p>

<p align="center">
  <b>Digimon World 3, como podría haber sido.</b><br>
  Un remaster hecho por un fan que funciona de forma nativa, sin emulador, en portátiles RK3326, móviles Android y PC.
</p>

<p align="center">
  <sub><b>Gratis</b> · <b>sin emulador</b> · <b>trae tu propio disco</b> (el <i>Digimon World 2003</i> europeo) ·
  en inglés, portugués (Brasil), francés, alemán, italiano y español · versión de PortMaster en pruebas</sub>
</p>

<p align="center">
  <a href="#cómo-empezar">Cómo empezar</a> ·
  <a href="#combates-para-pensar">Combate</a> ·
  <a href="#una-aventura-que-respeta-tu-tiempo">Progresión</a> ·
  <a href="#la-caza">La caza</a> ·
  <a href="#la-velvet-room">Velvet Room</a> ·
  <a href="#una-historia-que-escucha">Historia</a> ·
  <a href="#blast-y-la-chosen-evolution">Blast</a> ·
  <a href="#cacerías-super-rare">Super Rares</a> ·
  <a href="#juega-donde-quieras">Plataformas</a> ·
  <a href="#lo-que-falta">Lo que falta</a>
</p>

<a href="https://recomplauncher.com/game/digimon-world-3-definitive-edition"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

---

En 2002, *Digimon World 3* nos dio un Mundo Digital entero que recorrer, un equipo de compañeros que criar y un sistema
de combate que, casi siempre, solo te pedía pulsar Fight hasta que el grind se acababa. Muchos jugadores lo dejaron
hacia el nivel 40, mucho antes del final del juego.

La **Definitive Edition** conserva el viaje y reconstruye todo lo que lo rodea. Los combates giran en torno a las
debilidades elementales, con el espíritu de *Persona*: encuentra el hueco, aturde al enemigo, consigue una acción más,
pasa el testigo. El final del juego llega justo donde los jugadores solían rendirse. Cada región esconde presas que
merecen la caza, y lo que traes de vuelta paga equipo que ninguna tienda vendió jamás. Una misteriosa sala azul se
abre en las posadas a medida que avanza la historia, con invitados, sueños y una decisión o dos solo tuyas. Puedes
jugar como **Kail**. Y tu partida guardada de antes sigue funcionando.

<p align="center"><img src="docs/images/definitive/shots/battle-weak.gif" width="640" alt="Una técnica Thunder da en una debilidad: WEAK!, el enemigo queda aturdido y vuelves a actuar; Inspect ahora muestra la familia que has descubierto."></p>
<p align="center"><sub>Una técnica Thunder encuentra una debilidad: <b>WEAK!</b>, el enemigo queda aturdido y el turno vuelve a ser tuyo.</sub></p>

<table>
<tr>
<td width="50%" valign="top">

**⚔️ Combates para pensar**<br>
Siete elementos en cinco familias, y solo la magia los lleva. Golpea una debilidad, aturde, consigue una acción más y encadénalo.

</td>
<td width="50%" valign="top">

**⏳ Menos grind, el mismo viaje**<br>
El final del juego llega hacia el nivel 40-50. Las formas suben de nivel 14× más rápido y todo el grupo crece a la vez.

</td>
</tr>
<tr>
<td valign="top">

**🧭 Un motivo para explorar**<br>
Las rachas de victorias hacen aparecer el Rare Target de cada región. Los materiales alimentan la forja, el Black Market y el DRI Gauntlet.

</td>
<td valign="top">

**🚪 La Velvet Room**<br>
Una sala entre mundos que crece con la historia: un anfitrión que lee el futuro de tus compañeros, un maestro de caza, un vendedor.

</td>
</tr>
<tr>
<td valign="top">

**🔥 Blast y la Chosen Evolution**<br>
Un poder maldito con su precio, una misión para purificarlo y un compañero que se gana una forma Mega propia.

</td>
<td valign="top">

**🎮 Juega donde quieras**<br>
Portátiles, Android y PC, pantalla panorámica 16:9, renderizador por GPU y shaders, y partidas guardadas en la nube con cross-play y gratis.

</td>
</tr>
</table>

> [!IMPORTANT]
> **Este repositorio no contiene ningún dato del juego.** Necesitas tu propia copia de *Digimon World 2003 (Europe) (En,Fr,De,Es,It)*,
> en `.bin` + `.cue` sin procesar, MODE2/2352, 692,146,560 bytes, SHA-1 `457cb233349ba841e03b33d8060f8fbcadd45cb3`.
> Este proyecto no está afiliado a Bandai, Bandai Namco ni Sony, ni cuenta con su respaldo.

## Cómo empezar

**Portátiles (PortMaster)**

> [!NOTE]
> **La versión de PortMaster está en marcha**: el port está en fase de pruebas en el Discord de PortMaster. Todavía no
> está en el catálogo de PortMaster, pero ya se ejecutó, bajo emulación, en todos los custom firmware de la matriz de pruebas.

1. Descarga `dw3.zip` desde las [releases](https://github.com/al4xdev/digimon-world-3-definitive-edition/releases) y
   descomprímelo en el directorio `ports` de tu PortMaster.
2. Copia la imagen de tu disco en `ports/dw3/game/`.
3. Inicia *Digimon World 3* desde el menú de ports.

Dispositivos probados, detalles de instalación y problemas conocidos: [`.ci-cd/portmaster/README.md`](.ci-cd/portmaster/README.md).

**Android (arm64, Android 7 o más reciente)**

1. Descarga `dw2003-*-android-arm64-v8a.apk` de las
   [releases](https://github.com/al4xdev/digimon-world-3-definitive-edition/releases) e instálalo (permite instalar
   desde tu navegador o gestor de archivos).
2. Toca **JUGAR** y elige tu `.bin` (y el `.cue`) en el selector de archivos del sistema: la app los copia.
3. Las flechas de la esquina superior derecha mueven y redimensionan los controles táctiles; el botón de la esquina
   izquierda los oculta. Un mando también funciona, y los controles táctiles se apartan mientras está conectado.

**PC (Linux y Windows)**

1. Descomprime la versión para PC (un AppImage en Linux, un `.zip` en Windows), o ejecuta
   `./launcher/dw3-launcher --sdl` desde un checkout ya compilado.
2. Elige tu `.cue` / `.bin` en el primer arranque (puedes cambiarlo cuando quieras en `GAME > DISC IMAGE`).
3. Abre `VIDEO` para activar **Widescreen** (sigue la forma de tu pantalla, hasta 16:9), **Fullscreen**, el escalado **`FILL` o `INTEGER`**, la
   **resolución** interna (3X por defecto), el renderizador por **GPU** o por software y los **filtros** de pantalla. El
   launcher se actualiza solo cuando sale una versión nueva.

**¿Vienes de una versión anterior?** Las partidas de la **0.9.1 o posterior** se abren y se juegan: el launcher pone
al día por sí solo sus ajustes y el guardado de expansión junto a la tarjeta (`card1.def.json`), guardando una copia
de seguridad. Las partidas **anteriores a la 0.9.1** no se migran (empieza una partida nueva). Las partidas originales
de PS1 también se abren y se juegan — ejecuta una vez `tools/convert_save_mp.py card1.mcd` para las nuevas tablas de
MP y TP (guarda una copia de seguridad).

---

## Combates para pensar

<p align="center"><img src="docs/images/definitive/combat-loop.svg" width="800" alt="Golpea una debilidad: WEAK!, el enemigo queda aturdido y vuelves a actuar. Luego golpea otra familia débil, usa Baton Pass o da cualquier otro golpe (+0.2, el aturdimiento termina). OVERFINISH: un enemigo derribado paga el 10% de cada golpe en Bits."></p>

Cada enemigo tiene debilidades y resistencias repartidas en **cinco familias de elementos**: Fire, Water + Ice, Wind,
Thunder + Machine y Dark. Los elementos emparejados siempre comparten el mismo valor, así que una familia es débil,
neutra o resistente en su conjunto.

**Solo la magia tiene elemento.** Lo físico es solo físico: una técnica física o un ataque normal nunca golpea una
debilidad ni da ONE MORE; contra un enemigo aturdido recibe el bonus fijo de "cualquier otro golpe" de abajo (+0.2). Si
conoces el juego original, sus golpes físicos elementales (Hot Head y similares) aquí son magia elemental. Las listas de
técnicas lo muestran de un vistazo: donde el juego dibujaba sus marcas roja (físico) y azul (magia), ahora ves un puño
para un golpe físico y el dibujo del elemento para la magia.

- **Golpea una debilidad** con magia elemental: un **WEAK!** inclinado, el enemigo queda **aturdido** y ganas una
  acción **ONE MORE**. Cada familia débil rinde una vez por ronda, así que dos debilidades encadenan varias acciones
  seguidas.
- **Mientras está aturdido**: golpea otra debilidad, cambia de compañero con un **Baton Pass** gratuito y conserva tu
  turno (una vez por ronda), o asesta cualquier otro golpe para un bonus que pone fin al aturdimiento.
- **OVERFINISH**: derriba a un enemigo con un golpe que da una acción más y se queda en el suelo para recibirla. Cada
  golpe que reciba paga Bits.
- **Tú abres el combate**, salvo que te tiendan una emboscada, y los turnos se alternan. Un enemigo el doble de rápido
  actúa dos veces, y la cola de turnos del panel INFO lo muestra. Tu propia ventaja de Speed te da una probabilidad de
  acción extra cada vez que actúas (como máximo un 25%); tus acciones extra seguras vienen del One More.
- **Tus golpes casi nunca fallan**: un 5% con Speed 1, bajando hasta el 1% con 999, sea cual sea el enemigo. Cada
  impacto siguiente de un ataque múltiple falla un poco más.
- **También se oye**: un sonido distinto para una debilidad, un golpe neutro y uno resistido.

<table>
<tr>
<td width="50%" align="center"><img src="docs/images/definitive/shots/battle-baton-pass.gif" alt="Mientras el enemigo está aturdido, Baton Pass mete a WarGreymon sin perder el turno."><br><sub><b>Baton Pass</b>: un cambio gratuito que conserva tu turno</sub></td>
<td width="50%" align="center"><img src="docs/images/definitive/shots/battle-overfinish.gif" alt="Los golpes a un enemigo derribado muestran OVERFINISH! y pagan Bits."><br><sub><b>OVERFINISH</b>: el enemigo se queda en el suelo, y cada golpe paga</sub></td>
</tr>
<tr>
<td width="50%" align="center"><img src="docs/images/definitive/shots/battle-tag.png" alt="Tag abre un primer plano de tu compañero en reserva con sus formas en un anillo; Switch o Baton Pass, que conserva tu turno."><br><sub><b>Tag</b>: las formas de tu compañero, luego Switch o Baton Pass</sub></td>
<td width="50%" align="center"><img src="docs/images/definitive/shots/battle-digivolve.gif" alt="Digivolve abre un primer plano de tu Digimon con sus formas en un anillo y una vista previa 3D; confirma dos veces y digievoluciona."><br><sub><b>Digivolve</b>: las formas en un anillo, con vista previa 3D en vivo</sub></td>
</tr>
</table>

<p align="center"><img src="docs/images/definitive/weakness-discovery.svg" width="800" alt="INFO empieza en ???. Un golpe de Fire muestra RESIST, un golpe de Ice muestra Water + Ice WEAK, Resist Down convierte el Wind neutro en una debilidad, y Libra revela el resto."></p>

**Conoce a tu enemigo.** Nada está oculto, pero tienes que descubrirlo. **INFO** (`L2`) muestra las cinco familias
del enemigo a medida que las vas conociendo, `???` hasta entonces, y quién actúa después; **Libra** (1000 MP) las revela todas de
golpe; el **Bestiary**, una pantalla propia con cada Digimon girando en 3D, guarda lo que has aprendido de cada especie,
Rare Target, Super Rare y línea DRI, con sus Hunt Materials. Cada lista de técnicas marca cada técnica (un puño, o su elemento), y cada descripción se reescribió a partir de lo que la técnica hace de verdad ("Magia de fuego.
Probabilidad de sueño.").

<p align="center"><img src="docs/images/definitive/shots/bestiary.gif" width="640" alt="El Bestiary: cada especie, Rare Target, Super Rare, línea DRI y forma oscura, con sus debilidades, Hunt Material y modelo 3D."><br><sub>El Bestiary, en una pantalla propia: pestañas por tipo, debilidades a medida que las descubres, cada Digimon girando en 3D.</sub></p>

**Tus estadísticas han cambiado de oficio.** Las antiguas estadísticas de "tolerancia" elemental de tu Digimon son
ahora **affinity**: ya no defienden, potencian tus ataques de ese elemento contra una debilidad o un enemigo aturdido.
La **Defense** ahora protege de la magia, y el **Spirit** es puramente tu ataque mágico.

<p align="center"><img src="docs/images/definitive/damage-scale.svg" width="800" alt="Multiplicador: resistido 0.5, neutro 1.0, sin elemento aturdido 1.2, neutro aturdido de 1.2 a 2.0, debilidad de 1.5 a 2.3, debilidad aturdido de 1.7 a 3.3. Affinity: tus antiguas estadísticas elementales ahora potencian tus ataques."></p>

**Buffs que forman un plan.** Los buffs y debuffs vienen en tres niveles fijos y nunca se acumulan: gana el más fuerte.
A los jefes los debuffs les entran de lleno: **Resist Down** y **Mega Break** pueden abrir una debilidad
que no existía. Se rehicieron cuatro técnicas para esto (Libra, Relay, Resist Down, Mega Break), y los rookies que se
quedaban sin MP ya no pasan hambre.

**Estados que valen un turno.** Poison, Sleep y Confusion entran más cuanto más supera tu **Wisdom** la del objetivo, y
mucho más contra un objetivo **aturdido**. Los jefes ya no son inmunes: los reciben con una probabilidad reducida
(Paralysis sigue sin entrar nunca en un jefe). El **veneno** muerde ahora cada turno una cantidad fija, hecha de la
técnica, tu Wisdom, tu Spirit y tu affinity de Wind, hasta el 8% de la vida máxima de un enemigo por turno. Sleep y
Confusion retienen a un enemigo dos turnos: úsalos para curarte o preparar el aturdimiento. Las reglas y un ejemplo con
números están en [la referencia de combate](docs/definitive-edition/combat.md#status-and-poison-for-the-player).

**Enemigos con una regla propia.** Los Rare Targets, los Super Rare, las líneas DRI, algunos jefes de la historia y,
desde el nivel 10, cerca de la mitad de las especies comunes traen un giro: una **guardia** que solo deja pasar el 30% de
tu daño hasta que lo aturdes, una **guardia roja** que solo atraviesa un golpe a su debilidad, un **SHIFT** que cambia su
debilidad (y sus colores) cada pocos turnos, una **velocidad** de dos o tres veces la tuya, o resistencia a todo con la
Defense blanda. INFO los marca con un `!` y dibuja una figura por regla, explicada con palabras sencillas al pie. Lo que
aprendes de uno se guarda, y la próxima vez que lo encuentres, INFO lo recuerda. Dos combates de la historia también son
camaleones: el VenomMyotismon de Oikawa (tras una guardia, una nueva debilidad cada 3 turnos) y los líderes de la Time
Room (cada 2).

<p align="center"><img src="docs/images/definitive/tempered-by-fire.svg" width="800" alt="Tempered by Fire: del Nv28 al Nv34 los golpes elementales enemigos escalan hasta 2.5x o 3.1x, y Fire templa el bonus linealmente hasta 1.0x al nivel del enemigo por 16."></p>

**Tempered by Fire.** Del nivel enemigo 28 al 34, los golpes elementales enemigos crecen hasta **2.5×** (**3.1×** en
técnicas fuertes), menos cuanto más superen la zona tus cinco estadísticas. Tu estadística de **Fire** templa ese bonus,
hasta anularlo al nivel del enemigo × 16 (448 en Nv28, 720 en Nv45). La guía de los gimnasios lo explica.

<p align="center"><img src="docs/images/definitive/shots/battle-persona.png" width="640" alt="El INFO de un Woodmon marcado con !: dos reglas, SHIFT cada 2 turnos y una guardia que solo deja pasar el 30% hasta aturdirlo."></p>

<p align="center"><img src="docs/images/definitive/hud.svg" width="800" alt="HUD de combate: Bag L1, Tech R1, Fight A, Run X, Digivolve Y, Tag B, Info L2, Blast R2. Reasignable desde BATTLE HUD en el launcher."></p>

**Un HUD de combate con un botón por acción**, dibujado como tu mando y reasignable desde el launcher. Tech y Bag se
despliegan como una hoja junto al INFO del enemigo, Tag y Digivolve abren un primer plano de tu compañero con un anillo
de opciones y una vista previa en 3D, el botón del Blast es el propio medidor, y Run pregunta antes de huir. Recuerda tu
última técnica y tu último objeto, guarda en búfer las pulsaciones anticipadas, y el texto de combate nunca detiene la
pelea.

<p align="center"><img src="docs/images/definitive/shots/battle-inspect.png" width="640" alt="El HUD de combate con botones directos y el panel de INFO mostrando las debilidades descubiertas hasta ahora."></p>

<details>
<summary><b>Los números, para los curiosos</b></summary>

| El golpe | Multiplicador |
|---|---|
| Elemento resistido | 0.5 |
| Elemento neutro | 1.0 |
| Debilidad | 1.5 + affinity |
| Elemento neutro, objetivo aturdido | 1.2 + affinity |
| Debilidad, objetivo aturdido | 1.7 + 2 × affinity |
| Sin elemento, objetivo aturdido | 1.2 |

La affinity crece con el cuadrado de la estadística y llega a 0.4 para Fire y Wind y a 0.8 para los pares y Dark, así
que el golpe más fuerte es 2.5 o 3.3. Los niveles de buff son +20 / +35 / +50% y los de debuff −15 / −25 / −35%. Todo el cálculo, paso a paso y con un
ejemplo resuelto, está en [la referencia de combate](docs/definitive-edition/combat.md).

<p align="center"><img src="docs/images/definitive/buffs.svg" width="800" alt="Buffs +20/+35/+50%, debuffs -15/-25/-35%, con una duración de 2 a 4 turnos. Nunca se acumulan: gana el nivel más fuerte, y el signo opuesto sobrescribe."></p>

</details>

## Una aventura que respeta tu tiempo

<p align="center"><img src="docs/images/definitive/progression.svg" width="800" alt="Puntos de entrenamiento acumulados: la Definitive Edition da 7, 9, 30 y luego 0 TP por nivel, 613 al nivel 50, frente a los 5 por nivel del original, 490 al nivel 99. Además: entrenamiento garantizado tras tres sesiones imperfectas, formas que suben de nivel 14x más rápido, todo el grupo gana XP, los boosters caen de 15 en 15."></p>

- **Más puntos de entrenamiento, antes.** Al nivel 50, un Digimon ha ganado más TP de los que daba el original al nivel
  99 (613 frente a 490), y los niveles 41 a 50 son donde moldeas sus estadísticas.
- **Entrenamiento garantizado.** Tres sesiones sin un resultado perfecto y la cuarta sale bien en cada ronda.
  El entrenamiento de resistencia ya no cuesta una estadística.
- **Las formas suben de nivel 14× más rápido**, así que probar una nueva digievolución es divertido en vez de una
  tarea pesada.
- **El grupo crece a la vez**: un compañero en el banquillo gana la misma experiencia, y las tres formas elegidas de
  cada Digimon ganan experiencia de forma hayan luchado o no.
- **Requisitos en pantalla**: el Digi-Lab muestra lo que necesita cada forma siguiente y cuánto te falta ("Greymon Lv 5 (3/5)").
  Que una forma suba deprisa no se salta el camino: una forma Perfect espera al nivel 20 de tu Digimon, una Mega al 40.
  La animación de digievolución se reproduce completa una vez, luego en versión corta; mantén un botón para saltarla.
- **Los card boosters caen de 15 en 15**, así que montar un mazo no exige una segunda partida completa.
- **Hard Mode**, elegido en New Game: tu grupo es de dos Digimon en lugar de tres, durante todo el juego.
- **Super Hard**, en cualquier momento: lleva contigo el Demon Bell de la Velvet Room y los enemigos tendrán un 50% más
  de velocidad y pegarán un 25% más fuerte, y tus golpes harán la mitad, pero pagarán el doble de Bits y experiencia y el triple de
  materiales comunes. Devuélvelo para desactivarlo.

## La caza

<p align="center"><img src="docs/images/definitive/hunt-chain.svg" width="800" alt="La cadena de caza: cada combate aleatorio ganado en una región suma uno; pasadas 5 victorias puede aparecer el Rare Target (20% a la 6.ª, seguro a la 10.ª). Lucha solo con sus colores girados 120 grados, y da el Core raro de su región, un pack de R-Booster y 10x de experiencia."></p>

Opcional y abierta durante todo el juego. Cada combate aleatorio que ganas suma a la **hunt chain** de la región en la
que estás. Pasadas cinco victorias, el siguiente encuentro puede ser el **Rare Target** de la región: un jefe
recoloreado y más duro, solo, seguro a la décima victoria. Cada una de las 71 regiones tiene su propia especie, y cada
una suelta su propio **Core** para tu colección.

<p align="center"><img src="docs/images/definitive/economy-flow.svg" width="800" alt="De la caza a tu equipo: los materiales comunes de los combates aleatorios y los Cores raros de los Rare Targets van a la forja de cada tienda, al Black Market y al DRI Gauntlet, que dan equipo de tienda, 32 réplicas y los accesorios Power."></p>

- **Hunt Materials**: dieciséis comunes por tramo de nivel, desde el Bit Shard hasta el Obsidian Digizoid, y 71 Cores
  raros. El Bestiary te dice quién suelta qué.
- **La forja**: las armas, armaduras y accesorios de cada tienda piden los materiales de las regiones de alrededor. La
  descripción muestra lo que tienes y lo que te falta.
- **41 variantes de equipo** construidas en torno a un estilo: armas de Speed, equipo Elemental que sube tu affinity,
  armaduras Tank, accesorios Trade-off.
- **El Black Market**: cambia un Core por doce comunes, o los Cores de dos jefes por una de las 32 **réplicas**
  que ninguna tienda vende, de los accesorios Power S a cinco armas supremas (y, al final de la lista, una marca que todo cazador desea).
- **El DRI Gauntlet**: los DRI Agents reviven combates clásicos de Tamers, dieciséis líneas en total. Un combate,
  cuatro etapas, de Rookie a Champion a Ultimate y a Mega con un **DIGIVOLVE!** entre medias, y un accesorio Power por
  el Champion, el Ultimate y el Mega que derrotes. Un accesorio Power suma 60, 120 o 200 a la estadística de su
  elemento: más affinity.
- **Los precios** del equipo avanzado subieron y la reventa bajó, así que un hallazgo afortunado ya no se vende por una
  fortuna y los Bits del OVERFINISH tienen adónde ir.

<p align="center"><img src="docs/images/definitive/shots/black-market-replicas.png" width="640" alt="El Black Market de Oikawa: las réplicas legendarias cuestan Cores raros."></p>
<p align="center"><sub>Las réplicas del Black Market: los Cores de dos jefes y los Bits, y el equipo es tuyo.</sub></p>

<details>
<summary><b>Las dieciséis líneas del DRI Gauntlet</b></summary>

| Agente | Línea | Etapas y niveles (de Rookie a Mega) | Recompensas |
|---|---|---|---|
| Ken | Kotemon | Kotemon 21, Dinohumon 24, Kyukimon 27, Marsmon 30 | Wind Power 1, 2, S |
| Yang | Monmon | Monmon 25, Hookmon 28, Armormon 31, GuardiAngemon 34 | Water Power 1, 2, S |
| Yuji | Kumamon | Kumamon 29, Grizzmon 32, GrapLeomon 35, Cannondramon 38 | Metal Power 1, 2, S |
| Bob | Veemon | Veemon 33, ExVeemon 36, Paildramon 39, Imperialdramon 42 | Bolt Power 1, 2, S |
| Kazuki | Patamon | Patamon 37, Angemon 40, MagnaAngemon 43, Seraphimon 46 | Wind Power 1, 2, S |
| Michael | Renamon | Renamon 41, Kyubimon 44, Taomon 47, Sakuyamon 50 | Ice Power 1, 2, S |
| Johann | Agumon | Agumon 45, Greymon 48, MetalGreymon 51, WarGreymon 54 | Fire Power 1, 2, S |
| Jimmy | Guilmon | Guilmon 49, Growlmon 52, WarGrowlmon 55, Gallantmon 58 | Dark Power 1, 2, S |
| Ken | Musyamon | Kotemon 53, Musyamon 56, Knightmon 59, MetalGarurumon 62 | Ice Power 1, 2, S |
| Yang | Terriermon | Hagurumon 57, Guardromon 60, Antylamon 63, MegaGargomon 66 | Metal Power 1, 2, S |
| Yuji | Kuwagamon | Kunemon 61, Kuwagamon 64, Okuwamon 67, GranKuwagamon 70 | Bolt Power 1, 2, S |
| Bob | Wormmon | Kunemon 65, Stingmon 68, Paildramon 71, Imperialdramon-F 74 | Bolt Power 1, 2, S |
| Kazuki | Devimon | DemiDevimon 69, Devimon 72, Myotismon 75, MaloMyotismon 78 | Dark Power 1, 2, S |
| Michael | Angewomon | Kiwimon 73, Angewomon 76, MagnaAngemon 79, Phoenixmon 82 | Water Power 1, 2, S |
| Johann | Agumon (dark) | Agumon 77, Greymon 80, SkullGreymon 83, BK WarGreymon 86 | Fire Power 1, 2, S |
| Jimmy | Impmon | Goburimon 81, Flarerizamon 84, Megadramon 87, Beelzemon 90 | Dark Power 1, 2, S |

Las líneas van de la más fácil a la más difícil. El Rookie no da nada; el Power 1 viene del Champion, el 2 del
Ultimate y la S del Mega, cada uno la primera vez que lo alcanzas. Perder no es un game over: vuelves al campo tal
como estabas, con HP y MP restaurados (los objetos gastados siguen gastados). Los costes de desbloqueo, las recetas de
la forja y cada variante están en [la referencia de la caza](docs/definitive-edition/hunt-and-economy.md).

</details>

## La Velvet Room

<table>
<tr>
<td width="50%" align="center"><img src="docs/images/definitive/shots/velvet-way-in.gif" alt="Una suave luz azul en la posada marca la entrada a la Velvet Room."><br><sub>Una suave luz azul en una posada, y el camino se abre</sub></td>
<td width="50%" align="center"><img src="docs/images/definitive/shots/velvet-room.png" alt="La Velvet Room y sus invitados."><br><sub>La sala en su apogeo, con Kail como héroe</sub></td>
</tr>
</table>

En algún lugar del Mundo Digital, una sala azul espera entre los servidores. Al principio sus puertas están cerradas.
Luego empieza a correr un rumor por Seiryu City y, en cada posada, una suave **luz azul** comienza a latir sobre un
trozo del decorado. Plántate en ella, pulsa Circle, y ya estás dentro.

<p align="center"><img src="docs/images/definitive/velvet-room.svg" width="800" alt="La Velvet Room crece con la historia: Sepikmon en el paso 4, Igor y Gennai en el 10, Guilmon con el Demon Bell en el 16, Etemon y el cerdo en el 22, el Black Market de Oikawa una vez derrotado, y la Time Room antes del punto sin retorno."></p>

La sala **crece con la historia**. Sus invitados van llegando uno a uno:

| Invitado | Qué hace |
|---|---|
| **Igor**, el anfitrión | lee las formas de ADN de tus compañeros y lo que aún les falta; de vez en cuando, sueña contigo |
| **El Sepikmon** | el maestro de las cacerías: cacerías Super Rare, sus cristales y las skins de héroe que desbloquean |
| **Gennai** | la misión del Blast y la Chosen Evolution |
| **Guilmon** | guarda el Demon Bell, Super Hard a demanda |
| **Etemon** | al piano. Ya ha oído esta música en otro juego, y toca tus propios archivos MIDI en los combates aleatorios, cada uno a su volumen |
| **El cerdo** | un actor que el juego incluyó y nunca usó, por fin sobre el escenario; mueve 100 puntos de un atributo (o Afinidad) de un compañero a otro, por un precio que sube con cada cambio (1.000 Bits el primero, 10.000 el segundo, 100.000 a partir del tercero) |
| **Oikawa** | tras el mostrador, cuando te lo hayas ganado: el Black Market |

En la sala suena su propio arreglo de *Aria of the Soul*, y una **red de Guardromon** une las posadas: guarda la partida o
teletranspórtate desde cualquier Guardromon a los que ya has conocido.

## Una historia que escucha

La Definitive Edition no cambia adónde va la historia. Cambia cómo se cuenta, y te da voz en ella.

<p align="center"><img src="docs/images/definitive/npc-time.svg" width="800" alt="La campaña va de Asuka a Amaterasu; tres personas a su lado: a quien visitaste siempre acaba con un vínculo, a quien viste de vez en cuando sigue su propio camino, a quien nunca visitaste vivió su historia igual. No crearás vínculo con todos, ni se espera que lo hagas."></p>

- **Cada uno tiene su tiempo.** La gente que conoces vive sus propias historias, y esas historias avanzan con la
  campaña principal, contigo o sin ti. Aprovecha el tiempo con ellos mientras puedas: no crearás vínculo con todos, ni
  se espera que lo hagas. Quien se quede atrás sigue sin ti, y verás adónde le llevó.
- **Los sueños de Igor.** En unos pocos puntos de giro te arrastra a solas a la sala y te pregunta algo. No hay
  respuesta incorrecta, y él recuerda lo que dijiste.
- **Tus decisiones, y sus ecos.** Más de 135 escenas y 27 mini-arcos de NPC dejan que el héroe responda con sus propias
  palabras, y cientos de líneas posteriores cambian según lo que elegiste. Cada decisión se recuerda — moldeando vínculos,
  reputación y 10 combates contra jefes, pudiendo hacer la aventura más fácil o más difícil.
- **Un guion reescrito** (escrito, revisado y curado personalmente en portugués de Brasil con la jerga y el tono de los
  doblajes clásicos de anime de los 80/90, y traducido a partir de él al inglés, francés, alemán, italiano y
 español): las frases infantiles se han hecho adultas, el orden y las misiones no se tocan, y el héroe está escrito
  para quien esté jugando.
- **Una figura encapuchada** corta el paso en el Bug Maze, y **una sala donde el tiempo se detiene** espera antes del
  punto sin retorno, para asegurarse de que estás listo.
- **La última batalla ya no termina donde terminaba.** No diremos más.

## Blast y la Chosen Evolution

<p align="center"><img src="docs/images/definitive/blast.svg" width="800" alt="Blast: llena el medidor con WEAK, aturdimiento, acciones extra y OVERFINISH, desátalo con R2, adopta una forma oscura y paga el precio. Purifica diez formas para ganarte la Chosen Evolution."></p>

Gana la cacería Super Rare del tutorial y despierta un nuevo poder. Luchar bien llena el **Blast Gauge**: debilidades,
aturdimientos, OVERFINISH. Cuando está lleno, `R2` libera la **forma oscura** de tu compañero. Es poder, y tiene un
precio: el combate termina con HP y MP en 1, estadísticas reducidas hasta la próxima posada y un compañero demasiado
sobrecalentado para digievolucionar. Alguien en la Velvet Room sabe cómo purificarla, si puedes fiarte de esa persona.
Al final de ese camino, un compañero se gana la **Chosen Evolution**: una forma Mega propia, sin maldición.

## Cacerías Super Rare

<p align="center"><img src="docs/images/definitive/super-rare-compass.svg" width="800" alt="Cacerías Super Rare: una brújula de temperatura (COLD a BURNING) te guía por el territorio del objetivo hasta su punto. Tras perder el 25% de su barra, huye a otro mapa, conservando el daño, y recibe un 10% menos de daño en cada nuevo encuentro. 13 cacerías en orden; cada victoria da un cristal y una skin de héroe."></p>

El tablón del Sepikmon enumera **doce Digimon Super Rare** (y un Ogremon de tutorial para aprender), del nivel 29 al 61,
desbloqueados uno tras otro. Cada uno se esconde en un mapa aleatorio de su territorio, y una **brújula de temperatura**
te avisa cuando te estás calentando. Hiérelo y huye, conservando el daño, y en cada nuevo encuentro recibe un 10% menos
del tuyo. Cada uno que derribas paga un cristal y desbloquea una **skin de héroe**.

**Tu nivel es lo que cuenta.** Al nivel recomendado de la cacería, el objetivo huye tras unos 5 a 10 golpes a su
debilidad; por debajo de ese nivel tu daño baja al 85% por cada nivel que te falte, y por encima no se suma nada (una
sola acción nunca quita más del 8% de la barra). Cada objetivo tiene un **patrón que puedes aprender** en el primer
encuentro (una carga cada pocos turnos, una curación, un sueño) y aprovechar en los siguientes. Mientras hay una cacería
abierta, su territorio está más revuelto: el Rare Target de la región puede salir a partir de dos victorias seguidas, y
huir de él funciona 4 de cada 10 veces.

<p align="center"><img src="docs/images/definitive/shots/super-hunt-dossier.gif" width="640" alt="El tablón del Sepikmon muestra el nivel y el objetivo de cada cacería; una bloqueada abre un Target Dossier con dónde anda, el precio de su cristal y la skin que desbloquea."><br><sub>El tablón de cacerías y un Target Dossier: por dónde anda el objetivo, cuánto vale su cristal, la skin que desbloquea.</sub></p>

## Tu héroe, a tu manera

**Girls Power**: en New Game, elige **Kail** o **Junior** como héroe. Los papeles se intercambian en los sprites del
campo, las escenas, las acciones de campo y los menús, con cada fotograma que le faltaba a Kail dibujado píxel a píxel, y el
texto de la historia sigue el intercambio. Trece **skins de héroe** de las cacerías Super Rare recolorean el pelo y la
ropa de tu héroe.

## Comodidad y calidad de vida

- **GUIDE**: el paso actual de la misión principal, las misiones secundarias abiertas y las dieciséis subastas de
  Asuka, con un salto directo a una abierta. Un banner se desliza cuando cambia un objetivo.
- **Overlevel Rush**: cuando tu Digimon más fuerte tiene 3 o más niveles por encima de todos los enemigos de un
  combate aleatorio (9 con el Demon Bell), el juego te ofrece saltártelo mientras sigues caminando, y las recompensas se
  deslizan en la parte superior de la pantalla.
- **La guía de los gimnasios**: el entrenador del gimnasio pregunta primero si quieres entrenar, leer la guía o salir.
  Nueve temas cortos para quien empieza en el juego (debilidades y ONE MORE, físico y magia, affinity, Speed, Tempered
  by Fire...), cada uno marcado al leerlo y con 100 BIT la primera vez.
- **Cyber Arenas** (activado por defecto; launcher → Game): la arena Digital Grid rota entre diez temas de color
  cyberpunk y se dibuja mucho más ligero, fluido en Android y PCs modestos.
- **Texto de combate que no detiene la pelea**, un marcador de objetivo en el mapa, avance rápido (también un botón en el mando táctil de Android), glifos de botones
  que coinciden con tu mando (Xbox, Nintendo, PS1) y reasignación completa.
- **60 Hz por defecto**: el disco europeo va a 50 Hz; el modo de 60 Hz del propio juego, con la velocidad compensada,
  viene activado (`GAME > REFRESH RATE` vuelve a 50 Hz).

<table>
<tr>
<td width="50%" align="center"><img src="docs/images/definitive/shots/overlevel-rush.gif" alt="Un combate demasiado fácil: hazle Rush, y las recompensas se deslizan mientras sigues caminando."><br><sub><b>Overlevel Rush</b>: sáltate el combate fácil, quédate con las recompensas</sub></td>
<td width="50%" align="center"><img src="docs/images/definitive/shots/guide-quest.png" alt="La Guide del juego muestra el paso actual de tu misión principal."><br><sub><b>GUIDE</b>: adónde ir ahora, en una frase</sub></td>
</tr>
</table>

## Juega donde quieras

| Dónde | Qué obtienes |
|---|---|
| **Portátiles RK3326** con PortMaster (la XF35H, la R36S y dispositivos similares) | ajustado de principio a fin en una XF35H real: presentación directa del framebuffer, un renderizador GLES, vídeos a velocidad completa, la barra LED. Cada custom firmware de la matriz de pruebas se ejecutó bajo emulación; los informes de dispositivos reales son bienvenidos |
| **PC Linux y Windows** | renderizador por GPU SDL3 (Vulkan, D3D12), **panorámico** en combates y en el campo que sigue a tu pantalla (16:10 o 16:9), resolución interna de 1X (PS1) a 8X (3X por defecto) con vértices 3D suaves, pantalla completa HighDPI con escalado `FILL`, filtros `SHARP` / `SCANLINES` / `CRT` / `SMOOTH`, avance rápido de hasta 8×, y un launcher que se actualiza solo |
| **Android** (arm64) | un APK con **pantalla panorámica 16:9**, controles táctiles grandes que puedes mover y redimensionar en pantalla (u ocultar), cualquier mando USB o Bluetooth, y un selector de disco que copia tu imagen dentro de la app |

<p align="center"><img src="docs/images/definitive/cross-play.svg" width="800" alt="Cloud Sync cross-play: el launcher sincroniza card1.mcd entre portátiles y PC mediante un Cloudflare Worker gratuito. Empareja un dispositivo con un código de 6 dígitos que aprueba el anfitrión, elige un lado cuando ambos han cambiado, y conserva de 1 a 100 snapshots locales rotativos."></p>

**Partidas guardadas con cross-play.** El **Cloud Sync** gratuito mantiene tu memory card al día entre un portátil, un móvil Android y un
PC: empareja un dispositivo con un código de 6 dígitos, resuelve conflictos, revoca un dispositivo perdido y conserva
hasta 100 snapshots locales con restauración en un botón. Un launcher pensado primero para consola se encarga del
disco, el vídeo, los controles, el HUD de combate y las partidas guardadas, y reproduce un pequeño juego de carreras
con Kumamon, Guilmon y Agumon mientras se comprueba tu disco.

Si lo pruebas en otro dispositivo, un informe en el
[issue tracker](https://github.com/al4xdev/digimon-world-3-definitive-edition/issues) ayuda mucho.

## Lo que falta

El juego se puede jugar de principio a fin, y todos los sistemas descritos arriba están implementados. También es
joven: parte de él solo se ha jugado unas pocas veces, así que cuenta con asperezas y hotfixes frecuentes. Lo que queda:

- **Revisión de las traducciones.** La historia reescrita fue escrita, revisada y curada personalmente en portugués de
  Brasil (con jerga y tono de animes clásicos de los 80/90), y traducida a partir de ella al inglés, francés, alemán,
  italiano y español. Los cuatro últimos aún no los han leído en el juego hablantes nativos: espera frases torpes y
  algunas etiquetas demasiado anchas para su caja.
- **El equilibrio general del juego.** Hasta ahora se equilibró solo por cálculo. Lo estoy jugando en paralelo y
  publicando hotfixes sobre la marcha, la Chosen Evolution y los combates secretos del final incluidos.
- **Cierres conocidos.** Algunos jugadores tienen cierres que aún no podemos reproducir, sobre todo en Windows (código
  `0xC0000005`). Si te pasa, pon DEBUG > REGISTROS en COMPLETO (o LEVE, para enviar menos), juega hasta que vuelva a pasar y
  luego DEBUG > ENVIAR LOGS: el registro del juego y su informe del cierre son lo que hace posible una corrección. Con
  enviarlo basta; una issue con el código del informe nos permite responderte.

No hay nada más planeado: de aquí en adelante el trabajo son hotfixes. Los errores van al
[issue tracker](https://github.com/al4xdev/digimon-world-3-definitive-edition/issues).

### Ritmo de actualizaciones

- **Ahora (0.9.x): la recta final de correcciones.** La 0.9.5 cierra lo que estaba planeado. Las próximas
  actualizaciones (0.9.6, 0.9.7, ...) son hotfixes: equilibrio, bugs y traducciones, publicados en cuanto cada uno
  está listo en lugar de con calendario, y sin cambios estructurales (ningún sistema nuevo, nada que rompa una
  partida). Una corrección mayor pasa antes por una release candidate.
- **1.0**: cuando se acaben los hotfixes y el equilibrio se sostenga jugando.
- **Después de la 1.0**: hotfixes cuando hagan falta, sin nuevas funciones previstas.

**Triaje de issues:** normalmente reviso las issues nuevas en 1 a 4 días y las marco con `next-release` cuando entran en la próxima ventana de actualización, o con `help wanted` si no puedo resolverlas por mi cuenta. Al ser un proyecto con un solo mantenedor, es difícil responder en todos los canales — guíate principalmente por las issues y sus etiquetas.

## Bajo el capó

Esto se construye sobre la [descompilación de Digimon World 2003](https://github.com/gascarcella/dw2003recomp) y su
port para PC, que son obra del proyecto original: cada archivo del juego se reconstruye idéntico byte a byte a partir
de C equivalente. Este fork añade la vía para portátiles y la Definitive Edition.

- **Cómo funciona la Definitive Edition**, cada regla, número, archivo y decisión de diseño:
  [`docs/definitive-edition/`](docs/definitive-edition/README.md).
- **La descompilación y el port**, formatos, rendimiento, el trabajo con la GPU: [`docs/`](docs/README.md).

| Para | Comando | Detalles |
|---|---|---|
| El binario y el paquete para portátiles ARM | `.ci-cd/portmaster/build_arm.sh` | [`docs/HANDHELD.md`](docs/HANDHELD.md#building) |
| El zip de PortMaster | `.ci-cd/portmaster/make_release.sh` | [`.ci-cd/portmaster/PUBLISHING.md`](.ci-cd/portmaster/PUBLISHING.md) |
| El port para PC y las pruebas | consulta la guía | [`docs/BUILDING.md`](docs/BUILDING.md) |

## Contribuir y soporte

Lee primero [`docs/CONTRIBUTING.md`](docs/CONTRIBUTING.md). Haz preguntas en el
[issue tracker](https://github.com/al4xdev/digimon-world-3-definitive-edition/issues).

**Para informar de un error:** en el launcher abre DEBUG, pon REGISTROS en COMPLETO, reproduce el problema y usa DEBUG > ENVIAR LOGS. Envía los registros y tu partida (datos de RPG) y muestra un código de reporte; abre un [bug report](https://github.com/al4xdev/digimon-world-3-definitive-edition/issues/new?template=bug_report.yml) y escribe el código (o fotografíalo). El formulario lo exige. Detalles: [`docs/CONTRIBUTING.md`](docs/CONTRIBUTING.md#reporting-issues).

## Créditos y licencia

La descompilación y el port para PC son obra del [proyecto original](https://github.com/gascarcella/dw2003recomp).
Este fork añade la Definitive Edition y la vía para portátiles: la presentación directa del framebuffer, la generación
de código para Cortex-A35, el trabajo con los vector spans, la disposición de filas de la VRAM, el medidor de frames y
los extras para portátiles, el renderizador GLES, el trabajo de audio y el paquete. El trabajo propio del proyecto está
bajo la [licencia MIT](LICENSE); el juego sigue siendo propiedad de su publisher.

Gracias a juandav y a [ReGame-Labs/dw3_decomp](https://github.com/ReGame-Labs/dw3_decomp), la otra descompilación de Digimon World 3, cuyos nombres y
formas de función ayudaron a cerrar las últimas funciones; cada idea aprovechada está en
[`docs/THIRD_PARTY.md`](docs/THIRD_PARTY.md).

La Velvet Room es un homenaje a la serie *Persona* de Atlus, y las cacerías (Rare Targets, materiales, la forja) a
*Monster Hunter* de Capcom. *Digimon* pertenece a Bandai / Bandai Namco, *Persona* a Atlus y *Monster Hunter* a
Capcom; este proyecto de fans no está afiliado a ninguno de ellos ni cuenta con su respaldo.
