# Local media handling

`collection_media` adapts the COGBox XDVDFS reader at commit
`43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`. The original MIT notice is in
`vendor/LICENSE`. The vendored reader drops the game-specific IDs and adds a
bounded read of the complete `default.xex` for the 2011 fingerprint.

| Port | XEX Title ID | XEX Media ID | Source |
| --- | --- | --- | --- |
| 2008 | 5451080B | 5E35F037 | `upstream/WWE-SVR2008-RECOMP/README.md` |
| 2009 | 54510826 | 7AFA4596 | `upstream/WWE-SVR2009-RECOMP/README.md` |
| 2010 | 54510844 | 518DE415 | `upstream/WWE-SVR2010-RECOMP/README.md` |
| 2011 | 5451085D | — | `upstream/wwe-svr2011-pc/port/launcher/verify.h` and `game_files_crc.inc` |

2011 checks the exact 15,020,032-byte executable and CRC-32 `D2719517`.
For 2008–2010, the published IDs identify the documented disc revision.
These metadata checks cannot establish whole-disc integrity or confirm that
an image will boot.

2008–2010 mount a file directly through the port's `--game_data_root`.
2011 expects a local install directory. Its original launcher's
`--install <image> <folder>` can also copy the program and bundled content.
The generic extraction helper writes to a new local directory and publishes
it only after its XEX passes the same validation applied to the source.
Any extracted contents belong to the user's local library.
