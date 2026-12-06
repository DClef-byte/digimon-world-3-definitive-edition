# Music arrangements

The two scores the Definitive Edition plays that are not the game's own. Both are community octet arrangements,
shared publicly for anyone to download and play; all credit goes to their arrangers.

| File | Piece | Arranger | Source |
|---|---|---|---|
| `Persona 5 - Aria of the Soul - Octet - Aragi Shota.mid` | *Aria of the Soul* (Shoji Meguro, *Persona*), the Velvet Room's music | **Aragi Shota** | [MuseScore](https://musescore.com/user/13123/scores/5098505), [XIVMIDI](https://xivmidi.com/files/39e11427-6d8b-43e9-9790-d141f33cb030) |
| `Digimon Adventure OP1 - Butterfly (Full) - Octet - Thymm Rayne.mid` | *Butter-Fly* (Kōji Wada, *Digimon Adventure* OP1), the Digimon Adventure score | **Thymm Rayne** | [MuseScore](https://musescore.com/animeandflute/digimon-butterfly-full), [XIVMIDI](https://xivmidi.com/files/05f38f35-7b9d-40ef-9959-dbfe87bde75e) |

The files are as downloaded from XIVMIDI, unchanged. At configure time `tools/gen_velvet_music.py` and
`tools/gen_adventure_music.py` turn them into the PS1's sequence format (SEP) for the game's own sound driver, played on
the disc's instruments; the piano and the guitar they borrow from other banks are read from the player's disc when the
game runs (`port/game/definitive_bank_sample.c`).

*Aria of the Soul* belongs to Atlus and *Butter-Fly* to its rights holders; this fan project is not affiliated with or
endorsed by them.
