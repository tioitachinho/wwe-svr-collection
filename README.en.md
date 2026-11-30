# WWE SmackDown vs. Raw Collection 0.1.0 Early Access

The Collection brings the PC ports of WWE SmackDown vs. Raw 2008, 2009, 2010 and 2011 together in one interface. The main application is `WWECollection.exe`; `Collection.exe` ships next to it as the configuration and launch backend.

**You only provide each game's ISO.** The four ports are already in the `ports/` folder, copied from each project's official Windows release. The one exception: 2011 comes without the NVIDIA DLSS files (see below). The package contains no disc images, XEX/XEXP, game files, DLC, saves, mods or extracted data. The interface is in Brazilian Portuguese.

## Installation and first start

1. Extract the whole ZIP to a writable folder outside `Program Files` and outside synced folders (OneDrive, Dropbox, etc.).
2. Start `WWECollection.exe`. The Collection finds the ports in `ports/2008`, `ports/2009`, `ports/2010` and `ports/2011` by itself.
3. Drag the game's ISO onto the window (or use **Configurações > Conteúdo > Escolher a ISO...**; for 2011, **Instalar a ISO...**).
   - **2008, 2009 and 2010** read the ISO directly. The ISO stays where it is and is only read.
   - **2011** needs a one-time extraction: after dropping the ISO, confirm **Instalar**. The port's own installer copies the disc (about 5.3 GB) into `ports/2011`. After that the ISO is no longer needed.
4. Press **Jogar** (Play) when the title shows as ready.

The Collection identifies the game from the ISO and refuses titles or editions the ports don't accept (USA/Europe edition). Three Visual C++ runtime DLLs ship next to the executables, under the Microsoft redistribution terms listed in `THIRD_PARTY_NOTICES.md`.

## Interface and settings

The interface follows COGBox's layout: a carousel of the four games, mouse, keyboard and controller, fullscreen (F11) and per-game settings pages. The **Display, Graphics, Controls, Gameplay and Audio** pages show only the options each port actually reads — the same as the in-game F1 menu (2008–2010) and the 2011 launcher's Settings tab. They are written to the port's `svr<year>.toml` when you press **SALVAR** (Save) or **Jogar**. Options a port doesn't offer are not shown.

**Profiles and saves** backs up and restores saves; **Content** registers the ISO, imports DLC (2009–2011) and opens the 2011 native tools (Mod Maker, music, entrance movies); **About** shows versions, credits, licenses, each port's source code, port updates and session diagnostics. COGBox's Achievements, Social and Fabricator are not part of the Collection: they are services of the Gears of War games.

No game covers or backgrounds are in the ZIP. When covers are missing, the launcher requests them from the community x360db database (via GitHub) at startup and when **BAIXAR CAPAS** is pressed. Backgrounds are not downloaded in this version. You can drop your own picture on the window to replace the selected game's cover.

## Updates

- In the Collection folder, `powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Collection.ps1 -Package <zip> -Sha256 <hash>` updates the Collection and the port programs listed in the new package's manifest. It keeps the ISO, the 2011 extraction, saves, DLC, mods, music, each port's settings (`svr<year>.toml`), `covers/`, `Collection.ini` and `WWECollection.ini`. It keeps a copy of everything it replaces in `update-backups/`; the same command with `-Rollback` instead of `-Package` and `-Sha256` undoes the last update.
- `Update-Ports.ps1` remains available for port updates from a JSON plan.
- Close the Collection and the games before updating.

## Included ports

| Game | Port | License | Source code (exact commit) |
| --- | --- | --- | --- |
| 2008 | SVR2008-NATIVE v2.2.1, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2008-RECOMP @ `92e93446954e5cbe15ffeb7f46f11f85dbc92dc2` |
| 2009 | SVR2009-NATIVE v3.0, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2009-RECOMP @ `cafdb13638ddaa293cfb75cdfea8919ff89f0b51` |
| 2010 | SVR2010-NATIVE v2.2.1, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2010-RECOMP @ `ad9af9c30dfc560076f8d4398729337a4ac5af0c` |
| 2011 | SvR2011-PC v2.2.6, by KaikoClanworth1 and contributors | MIT, with LGPL-2.1 and other third-party components | github.com/KaikoClanworth1/wwe-svr2011-pc @ `bc033bc4cff8a5c7bee385f954c78a279d4d2fb6` |

Each `ports/<year>` folder carries its release's own licenses and notices and a `SOURCE.txt` with the source-code offer. Source-code requests: <<CONTATO-OFERTA-FONTE>>. The 2011 Android build, Bundled Mods and NVIDIA DLSS files (`nvngx_dlss.dll` and its licence) are left out of the package, so the 2011 `release_files.txt` comes without their lines and the native launcher doesn't try to download them. If you have a compatible NVIDIA card and want DLSS in 2011, put your own `nvngx_dlss.dll` in `ports/2011`: the port only offers DLSS when the file is there.

## Compatibility and validation

The package is Windows x64, built with the Windows SDK. The creator's test PC is an AMD Ryzen 7 2700, NVIDIA GeForce GTX 1060 6 GB and 8 GB of RAM; this is not an official requirement.

This version's tests are summarised in `CHANGELOG.md`. They cover starting each game and returning to the launcher in isolated copies, not full gameplay. Back up your saves before using features that write data. The package's SHA-256 manifest is `SHA256SUMS.csv`.

## AI-assisted development

The project was led by a person with no prior programming training or knowledge. ChatGPT helped with planning and writing instructions; OpenAI Codex made code changes; Claude (Anthropic) reviewed the project state and documentation and made the code and packaging changes of the 0.1.0 refinement. The creator set the goals, evaluated the results and approved the changes. This does not claim that the creator personally wrote all the code or reviewed every line.

## Credits and licenses

See `CREDITS.md`, `LICENSE`, `LEGAL.md` and `THIRD_PARTY_NOTICES.md`. The interface adapts code from COGBox by Shagg under MIT. The Collection is not affiliated with, sponsored or endorsed by WWE, THQ, Yuke's or Microsoft.
