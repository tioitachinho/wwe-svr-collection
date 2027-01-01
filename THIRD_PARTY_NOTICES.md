# Third-party notices for the files in this package

The following components are linked into `WWECollection.exe` or `Collection.exe`, or embedded in the UI. Their full notices are in `licenses/`. The bundled game ports are listed separately below.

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

`WWECollection.exe` loads two unmodified FFmpeg 9.0.2 DLLs, `avcodec-63.dll` and `avutil-61.dll` (LGPL-2.1+, built with only the xma1/xma2 decoders, without `--enable-gpl` or `--enable-nonfree`), the same files shipped by COGBox 0.6.9, to decode the menu music from the user's own ISO. They are separate, replaceable DLLs; license and source details are in `licenses/FFmpeg-LGPL-2.1.txt` and `licenses/FFmpeg-NOTICE.txt` (source: https://ffmpeg.org/releases/ffmpeg-9.0.2.tar.xz). For SvR 2011 music the Collection runs the `vgmstream-cli.exe` that the 2011 port itself ships (`ports/2011/Mod Maker Tools/vgmstream`, ISC); the Collection adds no copy of it. The UI binaries contain no Tracy, libmspack, DXC/DXIL or NVIDIA code. The optional UI action for selecting a user's own DLSS file does not include that file. Windows system libraries are supplied by Windows. The `lang/` translation files come from COGBox (MIT); `lang/pt-BR.txt` has Collection corrections at its end, and `lang/en.txt` is the Collection's English translation.

## Bundled game ports (`ports/`)

The `port-2007` folder (moved to `ports/2007` on the first start) and the `ports/2008` … `ports/2011` folders are the official Windows releases of five independent projects, copied byte for byte from their release ZIPs (the ZIP SHA-256 values are recorded in each `ports/<year>/SOURCE.txt` and in `BUILD.md`), except that `ports/2011` leaves out `nvngx_dlss.dll`, `NVIDIA DLSS licence.txt`, `Android/` and `Bundled Mods/`, and its `release_files.txt` lists only the files that are shipped. The Collection does not modify, recompile or link the port programs: it starts them as separate programs. Each folder keeps the license texts and notices shipped by its release; they are the authoritative notices for those files.

| Folder | Release | License of the port's own code | Corresponding source |
| --- | --- | --- | --- |
| `port-2007` (`ports/2007` after the first start) | SVR2007-NATIVE v3.3 (nefariousjosiah) | GPL-3.0, `licenses/this project (GPL-3.0).txt` in that folder | https://github.com/nefariousjosiah/WWE-SVR2007-RECOMP, commit `0d22fa0f250f7071866145a59ec21fef4c5d5abf` (tag v3.3) |
| `ports/2008` | SVR2008-NATIVE v3.3 (nefariousjosiah) | GPL-3.0, `ports/2008/licenses/this project (GPL-3.0).txt` | https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP, commit `2d9623c437526d3d59ed9ef1ee2ae65b0b9cabf9` |
| `ports/2009` | SVR2009-NATIVE v4.3 (nefariousjosiah) | GPL-3.0, `ports/2009/licenses/this project (GPL-3.0).txt` | https://github.com/nefariousjosiah/WWE-SVR2009-RECOMP, commit `7578a6806eb307ab56e6e104f6e171ea0b0ab2dc` (tag v4.3) |
| `ports/2010` | SVR2010-NATIVE v3.4 (nefariousjosiah) | GPL-3.0, `ports/2010/licenses/this project (GPL-3.0).txt` | https://github.com/nefariousjosiah/WWE-SVR2010-RECOMP, commit `c24baed07548c39c38679ba8eaa6638fba569719` |
| `ports/2011` | SvR2011-PC v2.3.0 (KaikoClanworth1 and contributors) | MIT, `ports/2011/LICENSE-SvR2011-port.txt` (copied from the repository at the release commit) | https://github.com/KaikoClanworth1/wwe-svr2011-pc, commit `7d8b6ec30da688d3ab4fe134cee611ce75d89811` |

**GPL-3.0 source offer (2007–2010).** The complete corresponding source of each GPL port is published at the repository and exact commit above. The Collection redistributes those binaries unmodified; if a listed source location stops being available, the Collection will provide a copy of the same source, for no more than the cost of physically performing the transfer, to anyone who received this package, for three years from the publication of this version, on request at https://github.com/tioitachinho/wwe-svr-collection/issues. See `ports/<year>/SOURCE.txt`.

**Components inside the ports**, as listed by their own notices:

- 2007–2010 (`ports/<year>/licenses/`; 2007 in `port-2007/licenses/` until the first start): ReXGlue SDK and portions of Xenia (BSD-3-Clause), re:Blue renderer (BSD-3-Clause), plume and XenosRecomp (MIT), FFmpeg fork (libavcodec/libavutil, LGPL-2.1+) and libmspack (LGPL-2.1) built into `rexruntime.dll`, SDL3 (zlib), Dear ImGui, fmt, spdlog, toml++, nlohmann/json, SIMDe, o1heap, aes_128, disruptorplus, Vulkan Memory Allocator and RenderDoc API header (MIT), xxHash (BSD-2-Clause), zstd (BSD), utf8-cpp (BSL-1.0), glslang, SPIR-V and Vulkan headers, stb (MIT/public domain), miniz (public domain), Press Start 2P (OFL-1.1) and Roboto (Apache-2.0) fonts, the Microsoft DirectX Shader Compiler (`dxcompiler.dll`, University of Illinois/NCSA; `dxil.dll`, Microsoft's terms) and the Microsoft Visual C++ runtime DLLs.
- 2011 (`ports/2011/Third-party notices.txt`): `rexffmpeg.dll` (FFmpeg fork, LGPL-2.1+, source https://github.com/wmarti/FFmpeg commit `0604b464c7cb4ebc94940cf1f324a3b26b87717c`) and `rexmspack.dll` (libmspack, LGPL-2.1, source https://github.com/kyz/libmspack commit `305907723a4e7ab2018e58040059ffb5e77db837`), both replaceable DLLs as described in that file; Bink decoding code ported from FFmpeg (LGPL-2.1+); AMD FidelityFX FSR 1/2 (MIT); ReXGlue SDK and Xenia (BSD-3-Clause), SDL3, plume, Dear ImGui, zstd, SIMDe and the other libraries listed there.

Not included from the 2011 release: NVIDIA DLSS (`nvngx_dlss.dll` and `NVIDIA DLSS licence.txt`; the package contains no NVIDIA binaries), the Android build (`Android/`) and the optional `Bundled Mods/` content. The port's notices still describe DLSS because the port supports it when the user supplies `nvngx_dlss.dll`. No game media, extracted game files, saves, DLC or mods are included for any year.
