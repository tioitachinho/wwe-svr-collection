# Third-party notices for the files in this package

The following components are linked into `WWECollection.exe` or `Collection.exe`, or embedded in the UI. Their full notices are in `licenses/`.

| Component | Version/origin evidence | License / package treatment |
|---|---|---|
| COGBox UI/backend code | COGBox 0.6.9, commit `43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`; Collection-specific source adapts the game catalog and UI | MIT; `licenses/COGBox-MIT.txt` |
| collection_media XDVDFS reader | Collection adaptation of the COGBox XDVDFS reader at commit `43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`; 2011 fingerprint extension is Collection-specific | MIT notice preserved at `licenses/collection-media-COGBox-MIT.txt` |
| SDL3 | Local SDL3 source reports 3.5.0; linked as a static library | zlib; `licenses/SDL3-zlib.txt` |
| Dear ImGui | COGBox vendored source; statically linked with SDL3 renderer bindings | MIT; `licenses/Dear-ImGui-MIT.txt` |
| miniz | COGBox vendored source in `WWECollection.exe`; project backend also uses its copy | MIT and public-domain dedication text; `licenses/miniz-MIT.txt`, `licenses/miniz-Unlicense.txt` |
| LZMA SDK decoder | COGBox vendored 7z decoder source; no 7-Zip application is included | Public domain; `licenses/LZMA-SDK-public-domain.txt` |
| stb_image | COGBox vendored v2.30 header, implementation compiled into the UI for local cover images | MIT/public-domain notice; `licenses/stb-MIT.txt` |
| Anton, Barlow, Barlow Condensed | Font data embedded in the UI from generated font headers | SIL Open Font License 1.1; corresponding `licenses/*-OFL.txt` files |
| modcore | COGBox-linked source from the separate modcore component | MIT; `licenses/modcore-MIT.txt` |
| Microsoft Visual C++ runtime | Unmodified `msvcp140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`, from Visual Studio 18 Build Tools 14.52.37025 x64 redistributable folder | App-local redistribution is subject to the licensed Visual Studio terms; see the official [Visual Studio 2026 redistribution list](https://learn.microsoft.com/en-us/visualstudio/releases/2026/redistribution) and [Microsoft C++ redistribution guidance](https://learn.microsoft.com/en-us/cpp/windows/redistributing-visual-cpp-files). |

`Collection.exe` and `WWECollection.exe` are built from the Collection workspace sources. `Collection.exe` is statically linked to miniz and the local media reader. `WWECollection.exe` statically links SDL3, Dear ImGui, miniz, the LZMA decoder, stb_image, the font data, the local media reader, and COGBox modules.

The isolated SDL3 build copy has filename-only `#line` directives in six GPU/render/window source files to prevent machine-specific paths appearing in diagnostic strings. This only changes source-location labels in diagnostics; the upstream SDL tree was not modified. The applicable upstream license remains unchanged.

FFmpeg was disabled in the UI build (`COGBOX_NO_FFMPEG`). This package does not contain FFmpeg, Tracy, libmspack, DXC/DXIL binaries, NVIDIA DLSS/Streamline/Reflex binaries, ports, or game assets. The optional UI action for selecting a user's own DLSS file does not include that file. Windows system libraries are supplied by Windows.