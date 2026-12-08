# How to Upload & Auto-Build Pokémon Equinox on GitHub

1. Fork `pret/pokeemerald` on GitHub (`https://github.com/pret/pokeemerald`).
2. Extract this zip and copy all folders (`.github/`, `include/`, `src/`, `data/`, `web/`) into the root of your forked repository.
3. In `src/title_screen.c`, include `"equinox_gym1.h"` and call `CB2_InitEquinoxTitleScreen();` inside `CB2_InitTitleScreen()`.
4. In `data/event_scripts.s`, add `.include "data/scripts/equinox_act1_gym1.inc"`.
5. Commit and push to `main` (or `master`).
6. Open your GitHub repo **Settings -> Pages**, set **Source** to **GitHub Actions**, and run the **Build Equinox ROM & Browser Package** workflow.
7. Once green, download `pokeemerald.gba` from the workflow Artifacts or open your live GitHub Pages URL to play directly in the browser!
