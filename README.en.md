# WWE SmackDown vs. Raw Collection 0.1.5 Early Access

The Collection brings the PC ports of WWE SmackDown vs. Raw 2007, 2008, 2009, 2010 and 2011 together in one interface. The main application is `WWECollection.exe`; `Collection.exe` ships next to it as the configuration and launch backend.

**You only provide each game's ISO.** The five ports are already in the package (2007's comes in `port-2007/` and moves to `ports/2007` the first time the Collection opens), copied from each project's official Windows release. The one exception: 2011 comes without the NVIDIA DLSS files (see below). The package contains no disc images, XEX/XEXP, game files, DLC, saves, mods or extracted data. The interface is in Portuguese or English (About tab).

## Installation and first start

1. Extract the whole ZIP to a writable folder outside `Program Files` and outside synced folders (OneDrive, Dropbox, etc.).
2. Start `WWECollection.exe`. The Collection finds the ports in `ports/2007`, `ports/2008`, `ports/2009`, `ports/2010` and `ports/2011` by itself.
3. Drag the game's ISO onto the window (or use **Configurações > Conteúdo > Escolher a ISO...**; for 2011, **Instalar a ISO...**).
   - **2007, 2008, 2009 and 2010** read the ISO directly. The ISO stays where it is and is only read.
   - **2011** needs a one-time extraction: after dropping the ISO, confirm **Instalar**. The port's own installer copies the disc (about 5.3 GB) into `ports/2011`. After that the ISO is no longer needed.
4. Press **Jogar** (Play) when the title shows as ready.

The Collection identifies the game from the ISO and refuses titles or editions the ports don't accept. Use only the Xbox 360 USA/Europe edition, made from your own copy; other editions, regions and platforms do not work:

| Game | Edition | Title ID | Media ID | Size |
|---|---|---|---|---|
| SmackDown vs. Raw 2007 | Xbox 360, USA/Europe | `545107E0` | `31981C72` | about 7.8 GB |
| SmackDown vs. Raw 2008 | Xbox 360, USA/Europe | `5451080B` | `5E35F037` | about 7.8 GB |
| SmackDown vs. Raw 2009 | Xbox 360, USA/Europe | `54510826` | `7AFA4596` | about 7.3 GB |
| SmackDown vs. Raw 2010 | Xbox 360, USA/Europe | `54510844` | `518DE415` | about 7.3 GB |
| SmackDown vs. Raw 2011 | Xbox 360, USA/Europe | `5451085D` | not stated by the port | not stated by the port |

Details in [Which ISO to use](README.md#qual-iso-usar--which-iso-to-use). Three Visual C++ runtime DLLs ship next to the executables, under the Microsoft redistribution terms listed in `THIRD_PARTY_NOTICES.md`.

## Interface and settings

The interface has its own design, with code based on COGBox: the five games in a row in the library, mouse, keyboard and controller, fullscreen (F11) and per-game settings pages. The **Display, Graphics, Controls, Gameplay and Audio** pages show only the options each port actually reads — the same as the in-game F1 menu (2007–2010) and the 2011 launcher's Settings tab. They are written to the port's `svr<year>.toml` when you press **SALVAR** (Save) or **Jogar**. Options a port doesn't offer are not shown.

**In game, F1** opens the Collection's settings panel on top of the game, in all five titles (Back + Start, or Share + Start, on a controller as well). The **EXIT THE GAME** button closes the game and goes back to the library. With a game open, the launcher is hidden and comes back by itself when the game closes. On 2011 the port's Online menu moves to F3, and the F12 "Report a problem" screen is turned off: to report a problem, use **Relatar um problema do port** (Report a port problem) in the Content tab, which opens the port's GitHub Issues page. In 2007, 2009 and 2010, **F5** opens the port's mod list, to switch each one on or off.

**Profiles and saves** backs up and restores saves. Profiles are created, switched and deleted from the player plate at the top of the library; deleting asks first and moves the profile's folder to `_old-files`. **Content** registers the ISO (or searches a folder for the ISOs), imports DLC (2009–2011), opens the 2011 native tools (Mod Maker, music, entrance movies) and gathers everything about each game's port: installed version, update, what's new in the latest version with its release date, and the report-a-problem button. **About** shows versions, credits, licenses, the interface language (Portuguese or English), the Collection's own update (version, check now, what's new in the latest version with its release date) and **Relatar um problema do launcher** (Report a launcher problem), which opens the Collection's GitHub Issues page. Every button shows a tip with its purpose on mouse-over. COGBox's Achievements, Social and Fabricator are not part of the Collection: they are services of the Gears of War games.

**Covers and backgrounds.** The ZIP has no covers or backgrounds, and nothing is downloaded by itself. After adding a game's ISO, choose it in the carousel and click **BAIXAR CAPAS** (GET BOX ART in the English interface): the launcher downloads that game's cover and background, first from the restored artwork published in this project's `artes` GitHub release; failing that, the LaunchBox Games Database and the community x360db database. You can drop your own picture on the window to replace the selected game's cover.

**2007, 2009 and 2010 translation (optional).** **Settings > Content > Install translation** builds the Brazilian Portuguese text of the chosen game on your PC from your own ISO and puts it in the port's mods folder (about 450 MB for 2007, 220 MB for 2009 and 360 MB for 2010). The package has no game files, only the Portuguese text, the drawing of the labels' words and the building instructions (`traducao/ptbr-<year>.wpt`); the labels' background comes from your ISO. **Portuguese replaces Italian:** with the translation installed, Italian is no longer in the language list and its place becomes "Português (tradução)". English and the other languages are unchanged, and **Remove translation** brings Italian back. If 2009 was already in Portuguese in 0.1.3, use **Remove translation** and **Install translation** once to get the 0.1.4 fixes. 2008 and 2011 have no translation yet.

**Found a word in Italian or English?** With the game set to Portuguese, that is a translation bug: report it in **Settings > Content > Report a translation error** or at https://github.com/tioitachinho/wwe-svr-collection/issues, saying which game and screen it was on, with a picture if you can. No need to report proper names (wrestlers, moves, events, titles, match types), logos and official names, which stay in the original on purpose, or the voices, which stay in English. Report it here, not to the port's author: the translation belongs to this project.

**Known limits of the translation.** In 2007, if you leave the game idle on the title screen, the automatic demo closes the game when the language is Italian or Portuguese; this already happens with the disc's own Italian, without the translation, and does not happen in matches. With a PlayStation controller, some match prompts that have the button drawn in the picture itself show the Xbox buttons, because the port only replaces the disc's original pictures.

**Music.** The **MÚSICA** button (or the M key) turns the menu music on and off, as in COGBox. The music is read from your own copy of the game: the 2007, 2008, 2009 and 2010 soundtrack tracks come from the ISO, decoded by the FFmpeg shipped with the package, and the 19 2011 menu songs come from the 2011 installation, through the vgmstream the port itself ships. Without a registered ISO, nothing plays.

## Updates

- **Ports:** the Collection tells you when an author publishes a new port version. The red **UPDATE ... PORT** button at the top of the library, or **Atualizar port** in **Configurações > Conteúdo** (Settings > Content), downloads it from the author's GitHub, checks the file and replaces only the port's programs, rolling back automatically if anything fails.
- **Collection:** when a new version is out, the red **ATUALIZAR PARA** (Update to) button shows at the top of the library: one click downloads, checks and installs it, and the Collection closes and opens again by itself. In **Configurações > Sobre** (Settings > About) you can also pick the ZIP of a new version to update, or undo the last update. The same works from the Collection folder with `powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Collection.ps1 -Package <zip> -Sha256 <hash>` (and `-Rollback` to undo). Updates keep the ISO, the 2011 extraction, saves, DLC, mods, music, each port's settings (`svr<year>.toml`), ports you already updated, `covers/`, `Collection.ini` and `WWECollection.ini`, and keep a copy of everything replaced in `update-backups/`.
- Close the Collection and the games before updating.

## Included ports

| Game | Port | License | Source code (exact commit) |
| --- | --- | --- | --- |
| 2007 | SVR2007-NATIVE v3.2, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2007-RECOMP @ `4d6ab222614666856c2958b0b7bda3c61ad5de04` |
| 2008 | SVR2008-NATIVE v3.2, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2008-RECOMP @ `aeb3ebd00fd5320c22e43ceddbf9623c997fa59d` |
| 2009 | SVR2009-NATIVE v4.2, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2009-RECOMP @ `ed23ae7171a990a613983a9aa3c6850d78e077c5` |
| 2010 | SVR2010-NATIVE v3.3, by nefariousjosiah | GPL-3.0 | github.com/nefariousjosiah/WWE-SVR2010-RECOMP @ `e9e8bc622f21cf0232bdbc8b65458a71bea022fc` |
| 2011 | SvR2011-PC v2.2.9, by KaikoClanworth1 and contributors | MIT, with LGPL-2.1 and other third-party components | github.com/KaikoClanworth1/wwe-svr2011-pc @ `f57cdce4f555dae93e02ddb89546913ecd63e36a` |

Each `ports/<year>` folder carries its release's own licenses and notices and a `SOURCE.txt` with the source-code offer. Source-code requests: https://github.com/tioitachinho/wwe-svr-collection/issues. The 2011 Android build, Bundled Mods and NVIDIA DLSS files (`nvngx_dlss.dll` and its licence) are left out of the package, so the 2011 `release_files.txt` comes without their lines and the native launcher doesn't try to download them. If you have a compatible NVIDIA card and want DLSS in 2011, put your own `nvngx_dlss.dll` in `ports/2011`: the port only offers DLSS when the file is there.

## Compatibility and validation

The package is Windows x64, built with the Windows SDK. The creator's test PC is an AMD Ryzen 7 2700, NVIDIA GeForce GTX 1060 6 GB and 8 GB of RAM; this is not an official requirement.

This version's tests are summarised in `CHANGELOG.md`. They do not cover full gameplay. Back up your saves before using features that write data. The package's SHA-256 manifest is `SHA256SUMS.csv`.

## AI-assisted development

The project was led by a person with no prior programming training or knowledge. ChatGPT helped with planning and writing instructions; OpenAI Codex made code changes; Claude (Anthropic) reviewed the project state and documentation and made the code and packaging changes from version 0.1.0 onwards. The creator set the goals, evaluated the results and approved the changes. This does not claim that the creator personally wrote all the code or reviewed every line.

## Credits and licenses

See `CREDITS.md`, `LICENSE`, `LEGAL.md` and `THIRD_PARTY_NOTICES.md`. The design is WWE Collection's own and the interface code is based on COGBox by Shagg, under MIT. The Collection is not affiliated with, sponsored or endorsed by WWE, THQ, Yuke's or Microsoft.
