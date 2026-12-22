# Changelog

## 0.1.1 (test build, not published)

- Profiles: a DELETE button beside each profile (player plate > PROFILES), adapted from COGBox's "Delete this profile": it asks first (a second, red DELETE) and erases nothing; the profile's folder moves to the Collection's `_old-files` folder. Deleting the active profile switches back to the installation data.
- SvR 2011: the Collection's settings panel opened during the game now hides the Windows taskbar (the overlay window is marked full screen for the shell).
- SvR 2011: Share + Start (Back + Start) on a controller opens the Collection's settings panel, as in the other games (no Esc is sent to the 2011 port, which has no menu on that combo).
- SvR 2011 in-game panel (r2; 2008-2010 stay as in 0.1.0 since r3): the frozen picture behind the panel is taken before the launcher's window comes back and copies only the game's own window, so the taskbar and other programs no longer appear in it.
- Profiles (r2): names accept capital letters. Typing an existing profile's name with different capitals renames it and keeps its saves.
- Player name (r3): the on-screen keyboard shown while a controller is connected was removed.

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
