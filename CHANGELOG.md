# Changelog

## 0.1.5 Early Access — 2027-01-01

### Novidades

VISUAL NOVO
- O launcher ganhou um visual próprio, nas cores do SmackDown (azul) e do Raw (vermelho): biblioteca, configurações, avisos, perfis e o painel que abre com F1 durante o jogo.
- Na biblioteca, o jogo escolhido aparece grande, com o nome e os botões à esquerda, e os outros ficam em fileira ao lado. Clique em uma capa para escolher o jogo.
- O fundo de cada jogo fica levemente desfocado, para o texto ficar fácil de ler.
- As configurações continuam as mesmas, nos mesmos lugares.
- Na aba Sobre, as novidades das três últimas versões aparecem juntas, com a versão instalada marcada.

SAIR DO JOGO PELO F1
- O painel que abre com F1 durante o jogo tem o botão SAIR DO JOGO. Ele pergunta antes, fecha o jogo e volta para a biblioteca.
- Com um jogo aberto, o launcher some da tela e da barra de tarefas. Ele volta sozinho quando o jogo fecha.
- Abrir o launcher de novo com o jogo aberto mostra o painel do F1, em vez de abrir um segundo launcher.

BOTÕES DO CONTROLE NA TELA
- Com um controle conectado, os ícones L1 e R1 aparecem ao lado de JOGAR e CONFIGURAÇÕES e nas pontas das abas das configurações, onde eles funcionam.
- No controle de Xbox, aparecem como LB e RB. Sem controle, os ícones somem.
- As configurações também mostram, embaixo, os botões ou teclas para trocar de aba e voltar.

CRÉDITOS
- O texto no canto da biblioteca agora diz que o visual é próprio da WWE Collection e que o código é baseado no COGBox, de Shagg (MIT). A licença e os créditos do COGBox continuam na aba Sobre e na pasta licenses.
- O Collection.exe, que abre os jogos, agora mostra nome, versão, autor e ícone nas propriedades do arquivo.

PORTS ATUALIZADOS
- Os cinco jogos vêm com a versão mais nova dos ports: 2007 3.3, 2008 3.3, 2009 4.3, 2010 3.4 e 2011 2.3.0. Seus saves e configurações continuam.
- O 2008 agora aceita mods da versão de Xbox 360. Extraia cada mod numa pasta própria dentro da pasta mods do port (Configurações > Conteúdo > Abrir pasta de mods). No jogo, F5 liga e desliga cada um.
- O 2011 ganhou mais 96 tipos de luta offline, King of the Ring, I Quit, até 100 armas em Extreme Rules e muitas correções.
- Atenção no 2011: o próprio autor avisa que boa parte das novidades foi pouco testada, e que algumas lutas novas podem fechar o jogo. Faça um backup do seu save antes (Configurações > Perfis e saves).
- As salas de bastidores de Here Comes the Pain e Shut Your Mouth são um mod à parte do port do 2011 e não vêm na Collection.

### What's new

NEW LOOK
- The launcher has its own design, in the colours of SmackDown (blue) and Raw (red): library, settings, messages, profiles and the panel that opens with F1 during the game.
- In the library, the chosen game is shown large, with its name and buttons on the left, and the others sit in a row beside it. Click a cover to choose that game.
- Each game's background is slightly blurred, so the text is easy to read.
- The settings are the same, in the same places.
- In the About tab, the news of the last three versions is shown together, with the installed version marked.

EXIT THE GAME FROM F1
- The panel that opens with F1 during the game has an EXIT THE GAME button. It asks first, closes the game and goes back to the library.
- With a game open, the launcher disappears from the screen and the taskbar. It comes back by itself when the game closes.
- Opening the launcher again with the game open shows the F1 panel, instead of opening a second launcher.

CONTROLLER BUTTONS ON SCREEN
- With a controller connected, the L1 and R1 icons appear next to PLAY and SETTINGS and at the ends of the settings tabs, where they work.
- On an Xbox controller, they appear as LB and RB. Without a controller, the icons are hidden.
- The settings also show, at the bottom, the buttons or keys to change tabs and go back.

CREDITS
- The text in the corner of the library now says that the design is WWE Collection's own and that the code is based on COGBox, by Shagg (MIT). COGBox's license and credits are still in the About tab and in the licenses folder.
- Collection.exe, which starts the games, now shows its name, version, author and icon in the file properties.

UPDATED PORTS
- All five games come with the newest version of their ports: 2007 3.3, 2008 3.3, 2009 4.3, 2010 3.4 and 2011 2.3.0. Your saves and settings are kept.
- 2008 now supports mods made for the Xbox 360 version. Extract each mod into its own folder inside the port's mods folder (Settings > Content > Open the mods folder). In the game, F5 switches each one on or off.
- 2011 has 96 more offline match types, King of the Ring, I Quit, up to 100 weapons in Extreme Rules and many fixes.
- A warning about 2011: its author says that much of what is new was hardly tested, and that some of the new matches may close the game. Back up your save first (Settings > Profiles and saves).
- The backstage rooms from Here Comes the Pain and Shut Your Mouth are a separate mod of the 2011 port and are not included in the Collection.

### Details

- Ports: SVR2007-NATIVE v3.3, SVR2008-NATIVE v3.3, SVR2009-NATIVE v4.3, SVR2010-NATIVE v3.4 and SvR2011-PC v2.3.0, from their official releases (SHA-256 in `packaging/ports.ps1`).
- `frontend/src/theme_wwe.cpp` replaces COGBox's `theme.cpp` in the build (the original stays in the folder); the font, style and API code is COGBox's.
- The background is softened in memory when it is loaded; the image files are not changed.
- The library's shortcut bar (`legend_draw`) is now shared with the settings page.

## 0.1.4 Early Access — 2026-12-30

### Novidades

NOVO JOGO: SMACKDOWN VS. RAW 2007
- O SvR 2007 agora faz parte da coleção. Funciona igual aos outros jogos: adicione a ISO, configure, jogue, guarde seus saves e baixe a capa.
- Na biblioteca, o 2007 toca as 12 músicas da trilha do jogo, lidas da sua própria ISO.

NOVA TRADUÇÃO: 2007 E 2010 EM PORTUGUÊS
- Agora o 2007 e o 2010 também podem ser jogados em português, como o 2009.
- Para instalar: Configurações > Conteúdo > INSTALAR TRADUÇÃO.
- Traduzidos: menus, avisos de luta, legendas, dicas e telas de carregamento. As vozes continuam em inglês.
- A tradução é montada no seu PC a partir da sua própria ISO.

MELHORIAS NA TRADUÇÃO DO 2009
- Os avisos de luta também ficaram em português (PIN, DESISTÊNCIA, CONTAGEM FORA, TEMPO ESGOTADO, TOQUE NA CORDA e outros).
- Corrigido: o aviso da música no menu aparecia como "MSICA DE ENTRADA". Agora aparece "TEMA DE ENTRADA".
- Já tinha a tradução do 2009 instalada? Clique em REMOVER TRADUÇÃO e depois em INSTALAR TRADUÇÃO para receber as melhorias. Seus saves não são apagados.

COMO A TRADUÇÃO FUNCIONA
- O português aparece no lugar do italiano na lista de idiomas do jogo. O inglês continua igual.
- Para voltar ao original, clique em REMOVER TRADUÇÃO.
- Viu alguma palavra em inglês ou italiano com o jogo em português? Clique em RELATAR ERRO DA TRADUÇÃO (Configurações > Conteúdo) e mande uma imagem da tela. Nomes de lutadores, golpes, tipos de luta e logos ficam no original de propósito.

PROBLEMA CONHECIDO
- SvR 2007 em português ou italiano: se o jogo ficar parado na tela de título, ele fecha quando a demonstração começa. Aperte START antes. Isso também acontece com o jogo original em italiano.

### What's new

NEW GAME: SMACKDOWN VS. RAW 2007
- SvR 2007 is now part of the Collection. It works like the other games: add the ISO, set it up, play, keep your saves and download the cover.
- In the library, 2007 plays the 12 songs of the game's soundtrack, read from your own ISO.

NEW TRANSLATION: 2007 AND 2010 IN BRAZILIAN PORTUGUESE
- 2007 and 2010 can now be played in Portuguese too, like 2009.
- To install: Settings > Content > INSTALL TRANSLATION.
- Translated: menus, match messages, subtitles, tips and loading screens. Voices stay in English.
- The translation is built on your PC from your own ISO.

IMPROVEMENTS TO THE 2009 TRANSLATION
- The match messages are now in Portuguese too (pinfall, submission, count out, time out, rope break and others).
- Fixed: the music caption in the menu showed "MSICA DE ENTRADA". It now shows "TEMA DE ENTRADA".
- Already had the 2009 translation installed? Click REMOVE TRANSLATION and then INSTALL TRANSLATION to get the improvements. Your saves are not deleted.

HOW THE TRANSLATION WORKS
- Portuguese takes the place of Italian in the game's language list. English is unchanged.
- To go back to the original, click REMOVE TRANSLATION.
- Saw a word in English or Italian with the game in Portuguese? Click REPORT A TRANSLATION ERROR (Settings > Content) and send a picture of the screen. Names of wrestlers, moves, match types and logos stay in the original on purpose.

KNOWN PROBLEM
- SvR 2007 in Portuguese or Italian: if the game is left idle on the title screen, it closes when the demo starts. Press START before that. This also happens with the original game in Italian.

### Details

- Library music for SvR 2007: waves 228 to 239 of the disc's XACT wave bank (`music/DVD_Music.xwb`, big-endian, XMA1) are read in place from the user's ISO and decoded by the same FFmpeg DLLs as 2008-2010. No game audio ships in the package.
- SvR 2007 joins the Collection: its port (SVR2007-NATIVE v3.2, by nefariousjosiah, GPL-3.0) ships in the package and works like the others: ISO recognised by dropping it, settings pages, saves and profiles, box art on demand, WWE symbol on the game's window, port updates and its release notes. It ships in `port-2007/` and moves to `ports/2007` on the first start, because the updaters of 0.1.0–0.1.3 only accept the four earlier ports. The menu music has no 2007 tracks yet.
- Portuguese (Brazil) translation of SvR 2010 and SvR 2007, with the same rules as 2009: menus, messages, subtitles, and the pictures with text, built on the player's PC from their own ISO (`traducao/ptbr-2010.wpt` and `traducao/ptbr-2007.wpt` carry only Portuguese text, the drawn words and operations). It replaces Italian; English is unchanged; REMOVE TRANSLATION undoes it. Proper names, logos and voices stay as in the original; any other word left in Italian or English should be reported at https://github.com/tioitachinho/wwe-svr-collection/issues.
- Translation review: in 2010, the texts inside the loading screens, the three sample Story Designer stories, the online agreement (unofficial translation) and three Road to WrestleMania scene pictures; in both games, the match banners (pinfall, count out, rope break, time out...), and in 2007 the words inside two tutorial pictures.
- The last essential words still in English in the three games are now in Portuguese: in 2009, the banners PINFALL, GIVE UP, COUNT OUT, TIME OUT, ROPE BREAK and First Blood and the prompts Wiggle, Hot Tag, Tag!, Signature Move, Kip-Up! and Lock Pick; in 2010, Hot Tag, Tag!, First Blood and the Hype Meter; in 2007, "Finisher" in two prompts; in the texts, weight classes, tag instructions, locker room and, in 2010, countries. The entrance music caption of 2009 no longer loses its accented letter. If the 2009 translation of 0.1.3 is already installed, use REMOVE TRANSLATION and INSTALL TRANSLATION once to get them.
- Known limits: in 2007 the title screen's automatic demo closes the game in Italian and in Portuguese (it does with the disc's own Italian too); with a PlayStation controller, some translated match prompts keep the Xbox buttons drawn in them.

## 0.1.3 Early Access — 2026-12-30

### Novidades

- SvR 2008, 2009 e 2010: a janela do jogo e a barra de tarefas mostram o símbolo da WWE como ícone (abrindo o jogo pela coleção).
- Botão vermelho no alto da biblioteca também para os ports: quando o autor publica uma versão nova, ATUALIZAR PORT <ano> PARA <versão> baixa e instala com um clique.
- SvR 2009 em português (opcional): Configurações > Conteúdo > INSTALAR TRADUÇÃO. Menus, avisos, legendas e dicas em português, montados no seu PC a partir da sua ISO; as vozes continuam em inglês. O português substitui o italiano na lista de idiomas; o inglês continua igual, e a tradução pode ser removida.
- Achou alguma palavra em italiano ou inglês com o 2009 em português? Relate em Configurações > Conteúdo > Relatar erro da tradução (https://github.com/tioitachinho/wwe-svr-collection/issues), de preferência com uma imagem da tela. Nomes próprios, logos e nomes oficiais ficam no original de propósito, e as vozes continuam em inglês.
- Ports atualizados: 2009 4.2 (opção de câmera mais afastada fora do ringue, no F1) e 2010 3.3 (suporte a mods, com F5 no jogo). O 2008 3.2 e o 2011 2.2.9 já eram os mais novos.
- SvR 2011: se o atualizador do port terminar sem trocar nada, a coleção avisa, em vez de dizer que atualizou.

### What's new

- SvR 2008, 2009 and 2010: the game's window and the taskbar show the WWE symbol as the icon (when the game is started from the Collection).
- The red button at the top of the library now covers the ports too: when a port's author publishes a new version, UPDATE <year> PORT TO <version> downloads and installs it with one click.
- SvR 2009 in Brazilian Portuguese (optional): Settings > Content > INSTALL TRANSLATION. Menus, messages, subtitles and tips in Portuguese, built on your PC from your ISO; voices stay in English. Portuguese takes the place of Italian in the language list; English is unchanged, and the translation can be removed.
- Found a word in Italian or English with 2009 in Portuguese? Report it in Settings > Content > Report a translation error (https://github.com/tioitachinho/wwe-svr-collection/issues), with a picture of the screen if you can. Proper names, logos and official names stay in the original on purpose, and voices stay in English.
- Ports updated: 2009 4.2 (a wider camera option outside the ring, in F1) and 2010 3.3 (mod support, with F5 in the game). 2008 3.2 and 2011 2.2.9 were already the latest.
- SvR 2011: if the port's updater ends without changing anything, the Collection says so instead of saying that it updated.

### Details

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
