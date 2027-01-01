# Credits

## WWE SmackDown vs. Raw Collection

Collection-specific integration and UI adaptation by the project creator, with the creator's objectives, evaluation, and approval. The Collection's own code is released under the MIT License, copyright (c) 2026 TioItachinho (see `LICENSE`). The project uses the MIT-licensed COGBox 0.6.9 codebase by Shagg and contributors, pinned at commit `43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`. The Collection UI code is adapted for WWE SmackDown vs. Raw 2007–2011. The adapted XDVDFS media reader is separately attributed to COGBox; see `licenses/collection-media-COGBox-MIT.txt`. The remaining COGBox-derived code notice is `licenses/COGBox-MIT.txt`. The `lang/` translations come from COGBox; `lang/pt-BR.txt` ends with Collection-specific corrections. The TOML reader/writer used by the settings pages follows `toml_kv` / `toml_set` of the SvR 2011 PC port launcher (MIT).

## Game ports (bundled)

The `ports/` folder and the `port-2007/` folder (which the Collection moves to `ports/2007` on its first start) contain the official Windows releases of five independent projects, copied without changes, except that `ports/2011` leaves out the NVIDIA DLSS files, Android build and Bundled Mods and lists only the shipped files in its `release_files.txt`. Each folder keeps its release's own licenses and notices and adds `SOURCE.txt` with the exact source commit.

- `port-2007` — [WWE-SVR2007-RECOMP](https://github.com/nefariousjosiah/WWE-SVR2007-RECOMP) v3.3 by nefariousjosiah, GPL-3.0.
- `ports/2008` — [WWE-SVR2008-RECOMP](https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP) v3.3 by nefariousjosiah, GPL-3.0.
- `ports/2009` — [WWE-SVR2009-RECOMP](https://github.com/nefariousjosiah/WWE-SVR2009-RECOMP) v4.3 by nefariousjosiah, GPL-3.0.
- `ports/2010` — [WWE-SVR2010-RECOMP](https://github.com/nefariousjosiah/WWE-SVR2010-RECOMP) v3.4 by nefariousjosiah, GPL-3.0.
- `ports/2011` — [wwe-svr2011-pc](https://github.com/KaikoClanworth1/wwe-svr2011-pc) v2.3.0 by KaikoClanworth1 and the SvR 2011 PC port contributors, MIT, with LGPL-2.1 and other third-party components listed in its `Third-party notices.txt`.

The ports in turn build on the ReXGlue SDK, re:Blue/Plume, XenosRecomp and the other components credited in their own `licenses/` folders and notices.

## Included libraries and assets

miniz (copyright 2016 Martin Raiber and the miniz authors named in its notices) is used under the MIT License and its public-domain dedication (Unlicense).

See `THIRD_PARTY_NOTICES.md` and the full license texts in `licenses/` and in each `ports/<year>` folder. Fonts embedded in the UI are Anton, Barlow, and Barlow Condensed under SIL OFL 1.1. The app-local Visual C++ runtime files are unmodified Microsoft redistributables.
