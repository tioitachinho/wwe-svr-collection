# Changelog

## 0.1.0 Early Access, full-ui-r6 candidate — 2026-11-30

- No NVIDIA DLSS files in the package: `ports/2011` leaves out `nvngx_dlss.dll` and `NVIDIA DLSS licence.txt`. SvR 2011 starts without them; users with a compatible card can add their own `nvngx_dlss.dll` to `ports/2011`.
- The 2011 `release_files.txt` lists only the shipped files, so the native SvR 2011 launcher no longer reports the left-out DLSS, Bundled Mods and Android files as missing and doesn't download them by itself.

## 0.1.0 Early Access, full-ui-r5 candidate — 2026-11-30

- `Update-Collection.ps1` and `Update-Ports.ps1` now run from the installation folder without `-Installation` (the default folder came empty under Windows PowerShell 5.1 and the update stopped before starting); the READMEs show the full command.
- Every visible label is now Brazilian Portuguese in the code itself, so the interface stays in Portuguese even without `lang/`.
- Profiles and saves, Content and About pages redone in COGBox's About style: status lamps, rows of small buttons, check boxes (fullscreen, ask before closing), folders, problems and licenses sections.
- Tests of this candidate (automated, isolated copies, ISOs only read): ZIP hashes against the manifest; first start on a clean folder finds the four bundled ports and asks for the ISO; the 2011 one-time install from its ISO; each of the four games opened from PLAY, closed, and the library came back (no gameplay); SAVE writes the port's TOML keeping its other lines; `Update-Collection.ps1` updates and rolls back keeping ISO, 2011 extraction, saves, port settings, covers and INIs, and refuses a package that targets save folders.

## 0.1.0 Early Access, full-ui-r3 candidate — 2026-11-30

- Bundles the four game ports in `ports/2008` … `ports/2011`, unmodified from their official Windows releases (2008 v2.2.1, 2009 v3.0, 2010 v2.2.1, 2011 v2.2.6), with their licenses, notices and a `SOURCE.txt` source offer each. The 2011 Android build and Bundled Mods are left out. The user only provides each game's ISO; 2011 is installed once from its ISO by the port's own installer.
- First start finds the bundled ports without any "associate port" step and asks only for the ISO.
- Settings pages rebuilt on COGBox's layout (two columns with groups, summary bar, SALVAR) with only the options each port reads, written to the port's `svr<year>.toml`.
- Interface fully in Brazilian Portuguese; `lang/` now ships with the package. COGBox GitHub links replaced by local files.
- Library shows SOLTE SUA CÓPIA AQUI when the ISO is missing, and the version and credits in the corner.
- `Update-Collection.ps1` also updates the port programs in `ports/` and installs the new `SHA256SUMS.csv`, keeping ISO, the 2011 extraction, saves, port settings, covers and the launcher's INI files.

## 0.1.0 Early Access — 2026-11-30

- First public-candidate build of the full `WWECollection.exe` graphical interface with the `Collection.exe` backend.
- Adds the four SvR years to the carousel and exposes configuration, profile/save, content, port management, and diagnostic screens as supported by each port.
- Ships no game ports, media, extracted game content, covers, or backgrounds.
- Early Access validation covers build and interface workflows; game compatibility varies by user-provided port and media.