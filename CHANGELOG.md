# Changelog

## 0.1.3 Early Access — 2026-12-30

- SvR 2008, 2009 and 2010: while a game started from the Collection runs, its window and taskbar button show the WWE symbol (the ports' executables have no icon). The Collection sets it on the window from outside; the ports' files are not changed. SvR 2011 keeps its own icon.
- The red button at the top of the library now also covers the ports: UPDATE <year> PORT TO <version> shows when a port's author publishes a new release (the front game's first) and runs the same installation as the Content tab. PLAY waits while that game's port is being updated.
- SvR 2009, optional Portuguese (Brazil) translation: Settings > Content > INSTALL TRANSLATION builds the translated files on the player's PC from their own ISO (12 `.pac` files, checked by SHA-256 before and after) into the port's `mods/Colecao-PTBR` folder. It replaces Italian (which leaves the language list while the translation is installed), so English is unchanged; REMOVE TRANSLATION deletes only those files and restores the previous language. The package ships only `traducao/ptbr-2009.wpt` (Portuguese text, the text layers of the redrawn labels, drawn by this project, and operations), no game files; the labels are composed over the images read from the player's ISO. Proper names, logos and voices stay as in the original; any other word left in Italian or English should be reported at https://github.com/tioitachinho/wwe-svr-collection/issues.
- Bundled ports updated to the latest official releases: SVR2009-NATIVE v4.2 (wide ringside camera option) and SVR2010-NATIVE v3.3 (mod support; the Content tab now opens its mods folder). 2008 v3.2 and 2011 v2.2.9 were already the latest.
- SvR 2011: when the port's own updater ends without replacing its programs, the Collection now says so instead of reporting and recording the new version.

## 0.1.2 Early Access — 2026-12-27

- Covers and backgrounds are no longer downloaded by themselves (not at startup either): after adding a game's ISO, BAIXAR CAPAS downloads the cover and background of the game chosen in the carousel, one game at a time, from the same sources and with the same code as before (COGBox's art download).
- The library's top-left corner shows the WWE symbol (Wikimedia Commons, PD-textlogo, trademark of WWE; see LEGAL.md) in place of the ring mark, and the name SMACKDOWN VS RAW drawn in the style of the games' logo (blue and red, slanted, outlined, VS in a badge).
- `WWECollection.exe` uses the same WWE symbol as its icon (file, window and taskbar), made by `frontend/tools/make_wwe_icon.ps1`.
- Tested on Windows x64: package integrity, cover download with and without an ISO, and the update from 0.1.1 with rollback. The ports, the backend and the code that starts the games are the same as in 0.1.1; the automated tests of this version did not open the games.

## 0.1.1 Early Access — 2026-12-22

- Profiles: a DELETE button beside each profile (player plate > PROFILES), adapted from COGBox's "Delete this profile": it asks first (a second, red DELETE) and erases nothing; the profile's folder moves to the Collection's `_old-files` folder. Deleting the active profile switches back to the installation data.
- SvR 2011: the Collection's settings panel opened during the game no longer shows the Windows taskbar: the frozen picture behind the panel is taken before the launcher's window comes back and copies only the game's window, and the panel is marked full screen for the shell. 2008–2010 are unchanged.
- SvR 2011: Share + Start (Back + Start) on a controller opens the Collection's settings panel, as in the other games (no Esc is sent to the 2011 port, which has no menu on that combo).
- Profiles: names accept capital letters. Typing an existing profile's name with different capitals renames it and keeps its saves.
- Player name: the on-screen keyboard shown while a controller is connected was removed.
- Bundled ports updated to their latest official Windows releases: 2008 v3.2, 2009 v4.1, 2010 v3.1 (much lower CPU use, per their author) and 2011 v2.2.9.
- Content tab: the release notes of these port versions show in Portuguese when the interface is in Portuguese (`lang/ports-pt-BR.txt`); versions without a translation keep the author's English text.
- About tab: "What's new" shows the installed version's notes when the published release is older.

## 0.1.0 Early Access — 2026-12-01

First public release.

- One COGBox-style interface (`WWECollection.exe`, with the `Collection.exe` backend) for the PC ports of WWE SmackDown vs. Raw 2008, 2009, 2010 and 2011. The user only provides each game's ISO; 2011 is installed once from its ISO by the port's own installer.
- The four ports are bundled in `ports/2008` … `ports/2011`, unmodified from their official Windows releases (2008 v3.0, 2009 v4.0, 2010 v3.0, 2011 v2.2.6), with their licenses, notices and a `SOURCE.txt` source offer each. The 2011 Android build, Bundled Mods and NVIDIA DLSS files are left out, and the 2011 `release_files.txt` lists only the shipped files.
- Settings pages (Display, Graphics, Controls, Gameplay, Audio) show only the options each port reads, including the 2011 native launcher's options and the F4 keys, written to the port's `svr<year>.toml`. Every button has its own tooltip; the settings panel is translucent outside the game, as in COGBox.
- In game, F1 opens the Collection's settings panel on top of the game in all four titles (Back + Start on a controller for 2008–2010). On 2011 the port's Online menu moves to F3 and the F12 "Report a problem" screen is turned off.
- Port updates from the Content tab: the Collection checks each port's latest GitHub release, warns about new versions, installs them with automatic rollback, and always shows the latest release notes with the release date. "Report a port problem" opens the port's GitHub Issues page.
- Collection updates: the red UPDATE TO button at the top of the library (as in COGBox) downloads, checks and installs a new Collection release; the About tab shows the same update area as the ports (version, check now, what's new with the release date), installs a downloaded package, undoes the last update, and has "Report a launcher problem". Updates keep the ISOs, the 2011 extraction, saves, profiles, settings, covers and music.
- Interface in Portuguese or English (About tab).
- MÚSICA plays the menu music read from the user's own copy of each game, as in COGBox (FFmpeg 9.0.2 XMA decoder DLLs from COGBox 0.6.9 for 2008–2010; the 2011 port's own vgmstream for 2011). Without a registered ISO nothing plays.
- Covers and backgrounds are downloaded at startup from the project's `artes` release, falling back to LaunchBox and x360db.
- Profiles and saves backups, DLC import (2009–2011), the 2011 native tools, search a folder for the ISOs, and paths fixed when the Collection folder moves.
- Tested on Windows x64 in isolated copies: each game opened from PLAY and closed back to the library, the 2011 install from its ISO, settings saved to the ports' TOML files, port and Collection updates with rollback. No full gameplay testing.
