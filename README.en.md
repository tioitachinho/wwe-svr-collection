# WWE SmackDown vs. Raw Collection 0.1.0 Early Access

The Collection provides a graphical interface to organize and launch the Windows ports of WWE SmackDown vs. Raw 2008, 2009, 2010, and 2011. The main application is `WWECollection.exe`; `Collection.exe` ships beside it as the configuration and launch backend.

This package does not include ports, disc images, XEX/XEXP files, original game files, DLC, saves, or extracted game data. Obtain the ports and provide your own game media and files under the instructions and licenses of each source project.

## Install and first run

1. Extract the whole ZIP to a writable folder outside `Program Files` and cloud-synced folders.
2. Start `WWECollection.exe`. Keep the companion `Collection.exe` beside it.
3. Choose a year on the carousel and open **Settings**.
4. Under **About**, associate the Windows x64 port folder obtained from its source project. For 2008–2010, also select your local compatible media. For 2011, use the folder prepared by the port project from your own files.
5. Select **Play** when the title is reported as ready. Detection can vary with the port revision and the files you provide.

Do not run the application from inside the ZIP. Its folder must be writable for settings, logs, and profile data. Three Visual C++ runtime DLLs are included beside the executables under Microsoft's redistribution terms listed in `THIRD_PARTY_NOTICES.md`.

## Interface and features

The complete graphical interface provides a four-game carousel, mouse/keyboard/controller navigation, fullscreen mode, and pages for display, graphics, controls, gameplay, audio, profiles and saves, content, and port management/diagnostics. Commands are passed to the backend and to the ports you install.

Available options depend on the game and port revision. For example, the 2008 port reports that it does not support DLC import; other titles may expose different functions. The Collection cannot provide a feature its associated port does not implement. An in-game menu is forwarded only when the port installation contains a compatible integration; the Collection UI does not inject its own overlay into the game.

No game covers or backgrounds are included in this ZIP. Without local images, the carousel draws typographic cards. When covers are missing, the launcher requests box art from the community x360db database (via GitHub) when it opens, and again when you press **GET BOX ART**. Backgrounds are not downloaded in this version; those images are not redistributed in this package, and their terms have not been reviewed by the Collection. You may also provide your own local images.

The **About** page includes session diagnostics, media/port management, and port-update actions that use a plan supplied by the user. Native 2011 tools are opened only when already present in the local installation. Those tools are not required to launch the game.

## Compatibility and validation

This is a Windows x64 package built with the Windows SDK targeting Windows 10.0.19045. The creator reported an AMD Ryzen 7 2700 (8 cores/16 threads), NVIDIA GeForce GTX 1060 6 GB, and 8 GB RAM as the project's test computer. These describe the test system; they are not official minimum or recommended requirements.

This review validated the frontend and backend builds, four-year carousel, eight pages, profiles, mouse, keyboard, virtual-controller input, and fullscreen toggling. In isolated copies of all four ports, the interface started each game executable; after each game window was closed, the session returned to the launcher. No in-game interaction was performed, so this verifies startup and return, not gameplay. Game compatibility depends on the port revision and media supplied by the user. This review did not validate gameplay, save writing/import, DLC, mods, port updates, or auxiliary tools that modify files. Back up your data before using write operations exposed by the ports. The package SHA-256 manifest is `SHA256SUMS.csv`. See `CHANGELOG.md` and `LEGAL.md` for limitations and notices.

## AI-assisted development

The project was led by a person with no prior programming education or knowledge. ChatGPT helped with planning and drafting instructions; OpenAI Codex carried out code changes; Claude (Anthropic) helped review the project state, documentation, and release preparation. The creator set the goals, evaluated results, and approved incorporated changes. This does not claim that the creator personally wrote all code or reviewed every line individually.

## Credits and licenses

See `CREDITS.md`, `LICENSE`, `LEGAL.md`, and `THIRD_PARTY_NOTICES.md`. The interface adapts MIT-licensed COGBox code together with components under their own licenses. The Collection is not affiliated with, sponsored by, or endorsed by WWE, THQ, Yuke's, or Microsoft.