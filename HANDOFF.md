## Rodada 2 (30/11/2026, noite) — pedidos após o teste do next-r1

- [x] **Música (opção b, aprovada).** Botão MÚSICA na biblioteca, como o do COGBox (tecla M, R3). As faixas vêm de `musicas\<ano>\` (MP3, WAV, M4A/AAC, WMA, FLAC), decodificadas pelo Media Foundation (`frontend/src/music.cpp`, `wwe_load_track`/`mf_decode`); o resto do motor de música do COGBox (leitor, fade, pausa durante o jogo) ficou igual. Sem faixas, o botão abre a pasta `musicas` e cria as subpastas. Teste: WAV sintético mono 22,05 kHz em `out/next-0.2/art-test/musicas/2008` decodificado para 44,1 kHz estéreo (dump de 3 s, `out/next-0.2/music-dump/2008.wav`). Não ouvido por pessoa.
- [x] **Overlay da Collection dentro do jogo (aprovado: 2008, depois 2009/2010; 2011 achar um jeito).** Feito: o WWECollection define `WWE_COLLECTION_OVERLAY=1` ao jogar; o `Collection.exe` (novo, `out/next-0.2/launcher-build/Release`) passa então `--bind_svr_settings=None` aos ports 2008–2010 (o F1 do port vira tecla nenhuma). `overlay_poll` (`frontend/src/play.cpp`) vê o F1 com o jogo na frente e abre a página de configurações do jogo como um painel sem borda, por cima e no meio da janela do jogo (pedido do usuário: só a tela de configurações, não o launcher), com VOLTAR AO JOGO (F1/Esc) e REINICIAR O JOGO (salva, manda WM_CLOSE ao jogo e abre de novo). Teste real do 2008 (versão com janela inteira do launcher): F1 abriu por cima, o menu do port não abriu, o segundo F1 voltou ao jogo (`out/next-0.2/capturas/overlay-2-aberto.png`). Teste real do 2008 com o painel sem borda (com o "pode" do usuário, 30/11 21:40): um F1 curto abriu o painel por cima do jogo, e REINICIAR O JOGO fechou e reabriu o jogo (PID 6328 → 16600). Capturas `out/next-0.2/capturas/svr2008-overlay-3-voltou.png`, `svr2008-r-1-overlay.png`, `svr2008-r-2-reiniciado.png`. Barra de tarefas resolvida: a janela do overlay cobre a do jogo inteira e desenha atrás do painel a imagem do jogo naquele instante, escurecida (`overlay_capture`, GDI). Teste real 2008, 2009 e 2010 (com o "pode" do usuário, 30/11 21:45): F1 curto abre o painel sem barra de tarefas, REINICIAR O JOGO reabre o jogo (2009 PID 5056 → 3840, 2010 13268 → 10492). Capturas `out/next-0.2/capturas/svr200{8,9}-r-*.png`, `svr2010-r-*.png`. 2011 (com o "pode" do usuário, 30/11 21:54): o Collection.exe passa `--bind_online_menu=F3` (o F1 do port era o menu Online) e `--fullscreen_exclusive=false`; com o TOML em tela cheia exclusiva, o F1 abriu o painel por cima da arena e o REINICIAR reabriu o jogo (PID 11640 → 17872). O overlay usa o monitor inteiro do jogo (antes usava a janela da frente, que podia ser um aviso do port). Para esse teste, a pasta privada `out/next-0.2/preview/ports/2011` recebeu cópias de `pac`, `sound`, `movies`, `nxeart`, `native_shaders` e `plist360*.arc` da instalação do usuário em D: (somente leitura; cerca de 5,5 GB). O roteiro de teste agora para sem apertar nada se o launcher ou o jogo não estiverem na frente. Pacote de teste `out/Collection-Windows-x64-v0_1_0-next-r2.zip` (30/11 22:07), 227.894.783 bytes, SHA-256 `CA1077B595DD9132B766EFE9C0D61A9FA71F2F2B8E5B63F9F468FC30444193B5`, 388 entradas. Comando do next-r1 com `-FrontendSha256 6EB6A54A…6FF2 -BackendSha256 9CA41DA4…267D -Name Collection-Windows-x64-v0_1_0-next-r2`; staging `out/next-0.2/release-staging`. O r7 conferiu intacto. **Retomada:** aguardar o teste do usuário no next-r2. **Atenção:** o roteiro `out/next-0.2/test-overlay.ps1` aperta teclas de verdade; ele mandou Enter/F1 para o Chrome do usuário quando rodou com ele usando o PC. Só rodar com o "pode" dele.

- [ ] **F12 do 2011 ("Report a problem").** O usuário decidiu (30/11, 22:35) que essa tela também será desativada, mas não agora: ficou registrada na ETAPA 4.2 do ROADMAP. Caminho provável: `--bind_report_problem=None` no Collection.exe quando o overlay está ativo (conferir se a tela também abre pelo menu do jogo). **Aguardar novas instruções do usuário.**

## Ajustes após o teste do next-r5 (01/12/2026)

- [x] **Versão na tela reflete o instalado.** Port: `port_installed` (page.cpp) compara o SHA-256 do `svr<ano>.exe` com o gravado pelo botão (`[Ports] <ano>.sha256`) e com o `SHA256SUMS.csv` da instalação; depois de "Reverter" volta a mostrar 2.2.1 e oferece a 3.0 de novo (capturas `out/next-0.2/capturas/versao-*.png`). Coleção: `COLLECTION_VERSION` = `0.2.0-teste` nos pacotes de teste (o número final é decisão do usuário) e a aba Sobre mostra a data da compilação.
- [x] **Caixa "O que mudou".** Ports: as notas da release do autor (campo `body` do GitHub, seção da versão, em inglês) no campo de atualização. Coleção: `NOVIDADES.txt` (novo, pt-BR, vai no pacote), primeira seção, na aba Sobre.
- Música do COGBox explicada ao usuário (lê a onda XMA do pacote UE3 do menu na cópia do jogador; nada é importado). Ofereci pesquisar ler a música dos WWE direto da ISO.
- Pacote de teste `out/Collection-Windows-x64-v0_2_0-teste-r6.zip`.

## ETAPA 4.3 (30/11/2026, noite) — começou após a 4.2

- [x] **Ports atualizados pelo jogador ficam numa atualização da coleção.** `Update-Collection.ps1` preserva `ports/<ano>/*.exe|dll` quando `WWECollection.ini [Ports] <ano>` existe.
- [x] **Migração e recuperação testadas** (`out/next-0.2/test-migracao.ps1`; TESTS.md, "ETAPA 4.3").
- [x] **Procurar as ISOs numa pasta** (aba Conteúdo; `scan_media_folder` em `page.cpp`).
- [x] **Coleção movida de lugar** (`relocate_in_collection` em `games.cpp`, regrava `Media`/`PortFolder` do Collection.ini).
- [x] **Atualizar a coleção pela interface** (aba Sobre: "Atualizar com um pacote baixado..." e "Desfazer a última atualização"; `packaging/Apply-CollectionUpdate.ps1`).
- Pacote de teste `out/Collection-Windows-x64-v0_1_0-next-r5.zip`, 227.926.239 bytes, SHA-256 `C45E7E3312D05DE66CA8329C40B6452CA097E5B505D388C1A7EB7E73992561AC`, 390 entradas.
- [ ] **Falta na 4.3:** a consulta automática de versão nova da própria coleção no GitHub (`tioitachinho/wwe-svr-collection` é privado; só funciona depois de público) e o teste em Windows limpo (é da 4.5).

## ETAPA 4.2 autorizada (30/11/2026, 22:40) — a 4.3 só depois de concluir a 4.2

- [x] **Atualizador dos ports (especificação nova do usuário).** `frontend/src/page.cpp` (`port_check_start`, `port_install_start`, `port_updates_poll`, `port_check_section`): na abertura, consulta `releases/latest` dos quatro ports e avisa na biblioteca; na aba Jogabilidade, "Atualizar port para a X" baixa o ZIP oficial (URL e SHA-256 `digest` do GitHub) para `.port-update/downloads` e roda `packaging/Install-PortRelease.ps1` (novo; monta o plano do `Update-Ports.ps1` com os programas da raiz do ZIP e o executa; o TOML do jogador fica). 2011: `SvR2011 Updater.exe --update <ports1>`. A versão instalada fica em `WWECollection.ini [Ports]`. Testes reais em cópia (`out/next-0.2/port-update-test` pelo script; `out/next-0.2/overlay-test` pela interface com clique roteirizado): 2008 2.2.1 → 3.0, `svr2008.exe` `681B1AF3…` → `95C7BAD4…` (igual ao do ZIP), TOML preservado, aviso "port atualizado". Capturas `out/next-0.2/capturas/portupd-*.png`. Não testado: o 2011 (já está na versão mais recente, 2.2.6). Riscos: as versões novas dos ports podem ter mudado o nome do atalho `bind_svr_settings` (o fonte em `upstream/` é anterior); conferir o F1 depois de atualizar. A aba Sobre ainda mostra a versão fixa do `kPortCredit`.
- [x] **2011: opções que só existiam dentro do jogo.** 17 linhas novas em `svr2011()` (GRAPHICS / ADV. GRAPHICS / CPU de `port/src/graphics_page.cpp`, mesmas chaves e padrões dos `REXCVAR_DEFINE`): velocidade total, taxa das entradas, sombras (2 chaves), plateia, detalhe dos efeitos, lona, telas largas, profundidade de campo, desfoque de movimento, filtro suave, replays, limites do CAW, dano/pin/momentum da CPU, ping e porta no roteador. Grupos novos CPU e ONLINE na aba Jogabilidade. Ficaram no jogo: PRESET, chance e taxa de reversão da CPU (escalas próprias), estilo da tela VS (lista dos mods), controles de toque e o canto da sobreposição. Teste: 42 opções.
- [x] **2008–2010: linhas novas das versões 3.0/4.0 dos ports.** `svr_skip_intros` (Introduções), `svr_button_prompts` (Ícones de botões), `mnk_mouse` e `mnk_sensitivity`; versões antigas ignoram. Teclas do F4 com nomes em pt-BR (`wwe_key_shown`; o valor gravado segue o do SDK).
- [x] **Restante da 4.2.** Tabela de paridade por título em TESTS.md (áudio por dispositivo/volume, conquistas/social: limites registrados; DLC/mods: encaminhamento existente). A aba Sobre mostra a versão instalada do port. Pacote de teste `out/Collection-Windows-x64-v0_1_0-next-r3.zip`, 227.918.008 bytes, SHA-256 `FAD969962E2E3B1917E93B5A71895CFE5744F29BB5FBF4AD662A07F0911B80B5`, 389 entradas (inclui `Install-PortRelease.ps1`). A 4.2 está concluída, exceto o F12 do 2011, adiado pelo usuário. **Próximo: ETAPA 4.3.**

# HANDOFF — 0.2 em andamento: configurações completas e capas (30/11/2026)

O usuário aprovou implementar os itens 1 e 2 abaixo (e o F1 dos ports 2008–2010) até onde o limite permitir. Nada foi publicado nem enviado; o r7 continua intacto e aprovado.

- [x] **Passo 1 — 25 opções do 2011 na tela de configurações.** `frontend/src/wwe_settings.cpp` (`svr2011()`) traz as abas Settings e Play do launcher nativo, com as mesmas chaves e valores de `settings_load`/`settings_save`. Opções de várias chaves (modo, tamanho da janela, resolução de renderização, escalonamento, antisserrilhamento, sobreposição) gravam todas, via `Option::extra` e valores `a|b|c`. Nome em pt-BR literal; o nome original em inglês aparece na dica (`wwe::tip`), também nas linhas do 2008–2010. O DLSS ficou fora (o pacote não leva o `nvngx_dlss.dll`). Build em `out/next-0.2/build` (configuração igual à de `out/refine-0.1.0/build-repo`). Teste `frontend/tests/wwe_settings_test.cpp` (compilado por `out/next-0.2/test/build-test.cmd`): 21/21 casos. Capturas das 20 abas de configurações em `out/next-0.2/capturas`, a partir da cópia `out/next-0.2/preview` com `ports/2011/svr2011.toml` sintético.
- [x] **Passo 2a — teclas do F4 (2008–2010).** Aba Controles, seção "TECLAS DO TECLADO (F4)": os 24 cvars `keybind_*` do SDK rexglue (`input/mnk/mnk_input_driver.cpp`, padrões iguais nos SDKs 2008–2011), com a captura de tecla do `keys_section` do COGBox (clique e aperte; clique direito acrescenta a segunda; a tecla sai da ação que a tinha). Gravadas no SALVAR, no topo do TOML, como o `SaveConfig` do SDK. Depois de gravar, `Collection.exe --sync-controls <ano>` copia as teclas para o perfil ativo (as do perfil vão na linha de comando e valem sobre o TOML). Teste: 27/27 casos. Captura `out/next-0.2/capturas/2008-controles.png`.
- [x] **Passo 2b — "Check now" (2008–2010).** Aba Jogabilidade, seção "ATUALIZAÇÃO DO PORT", botão "Procurar agora": consulta `api.github.com/repos/nefariousjosiah/WWE-SVR<ano>-RECOMP/releases/latest` (como `Updater::Check`, sem rascunhos e pre-releases) e compara com a versão que a coleção traz (`kPortVersion`, igual ao `kPortCredit`). Só informa e abre a página da versão; não instala, porque o `Update-Ports.ps1` da coleção gerencia esses arquivos por hash. Teste real com clique: captura `out/next-0.2/capturas/2008-atualizacao-do-port.png`.
- **Descoberto em 30/11/2026:** os ports têm versões novas desde 28/11: 2008 v3.0 (a coleção traz 2.2.1), 2009 v4.0 (traz 3.0) e 2010 v3.0 (traz 2.2.1). Elas trazem uma página Controls nova no F1, com "Keyboard & mouse setup" e "Skip to title screen". Atualizar os ports do pacote é trabalho à parte, ainda não feito; conferir se os nomes das chaves do TOML mudaram antes.
- [x] **Passo 3 — BAIXAR CAPAS baixa capa e fundo.** `frontend/src/front.cpp` (`art_download_one`) segue o `art_download_start` do COGBox: capa e fundo do x360db e, por cima, URLs fixas do LaunchBox (`kArtHd`): capas NA de 2008, 2009 e 2011 e o papel de parede oficial THQ do 2011. O 2010 fica só com o x360db (a capa NA do LaunchBox é PNG reconstruído e os fundos são montagens de fãs). Arquivo somente leitura nunca é sobrescrito (as artes aprovadas), e o `<ano>-background.png` continua valendo sobre o `-background.jpg` baixado. A abertura também baixa o fundo que falta. Teste real em `out/next-0.2/art-test` (pasta sem `covers`): as 8 imagens baixaram; capturas `out/next-0.2/capturas/capas-baixadas-2008.png` e `-2011.png`.
- [x] **Candidato de teste.** `out/Collection-Windows-x64-v0_1_0-next-r1.zip`, 227.905.995 bytes, SHA-256 `8E8431FA0EF2CFF9E07259D3FB562D9962CC08E47661BD6843FC0C03E031AC75`, 388 entradas, manifesto externo ao lado. Comando do r7 com `-ReleaseStaging .\out
ext-0.2
elease-staging -FrontendSha256 760D250EF94788BE70DF3424FFE5C7103E4A7798E215E8A05A6D764D72035647 -Name Collection-Windows-x64-v0_1_0-next-r1`. Só o `WWECollection.exe` mudou; ports, textos e `Collection.exe` são os do r7. O r7 conferiu intacto (`0C6260A5…`). Não é para publicar: aguarda o teste do usuário.

**Retomada:** aguardar o teste do usuário no `next-r1`. Depois, decidir com ele: atualizar os ports para as versões novas, o CHANGELOG/README da próxima versão e quando voltar ao tópico de preparação do GitHub para publicar. Para recompilar: `cmake --build out/next-0.2/build --config Release --parallel`, copiar `WWECollection.exe` para `out/next-0.2/preview` e rodar `out/next-0.2/capture.ps1`.

# HANDOFF — 0.1.0 Early Access aprovada, publicação pendente (30/11/2026)

## Próximo pedido do usuário — análise feita, implementação NÃO iniciada (30/11/2026, 15:06)

A publicação da 0.1.0 (r7) continua pendente. Antes dela, o usuário pediu duas mudanças, que aguardam a aprovação dele:

1. **Capas e fundos por link fixo, como no COGBox.** No COGBox (`upstream/COGBox/Gears2-Native/cogbox/src/front.cpp`, linhas 99–170), o botão baixa do x360db a capa **e o fundo** e, para alguns títulos, imagens escolhidas a dedo por URL fixa no CDN do LaunchBox (`images.launchbox-app.com`). Na Collection (`frontend/src/front.cpp`, `art_download_one`), o botão baixa só a capa do x360db e não baixa fundos. Proposta: reaproveitar o código do COGBox, ou seja, capa e fundo do x360db mais uma tabela de URLs fixas por ano. Ponto em aberto: hospedar as 8 artes aprovadas no GitHub do usuário seria redistribuir arte protegida. O ideal é usar URLs públicas já existentes (LaunchBox ou x360db), como o Shagg fez.
2. **Configurações unificadas na tela do launcher.** 2008–2010: as opções do menu F1 (`upstream/WWE-SVR20xx-RECOMP/src/settings_menu.h`) já estão todas em `frontend/src/wwe_settings.cpp`, gravadas no `svr<ano>.toml`, com nomes traduzidos. Faltam o atualizador do port ("Check now") e as teclas (F4). 2011: o launcher nativo (`port/launcher/svr2011_launcher.c`) tem 20 abas. A aba Settings tem Display/Mode/Window size/Render resolution/VSync/Arena light/Overlay/Anti-aliasing/Graphics API/Light beams/Textures/Controller API/Audio/Mute/CPU priority/Vibration/Language/Everything unlocked/Infinite finishers/Camera e Play tem Skip intros/Skip practice ring/Faster loading. Hoje a Collection mostra só Fullscreen, VSync, Controller API e Audio. Proposta: levar toda a aba Settings e as opções de Play para a tela da Collection, lendo e gravando as mesmas chaves que o launcher nativo grava. As demais abas (Mods, Música, Roster, Texture packs, Movies, Online, Reports etc.) continuam no launcher nativo.
   - Decisão do usuário (30/11/2026, 15:07): usar a tradução literal dos nomes do menu do port, com o nome original em inglês na dica que aparece ao passar o mouse.

**Retomada:** obter o "pode seguir" do usuário para os itens 1 e 2. A escolha dos nomes já está registrada. Depois, na ordem: mapear as chaves TOML que `svr2011_launcher.c` grava (perto de "Settings saved to"), estender `wwe_settings.cpp`, portar o download de fundos do COGBox, gerar um candidato novo sem sobrescrever o r7 e mostrar capturas.


- **Candidato aprovado da 0.1.0.** `out/Collection-Windows-x64-v0_1_0-full-ui-r7.zip`, SHA-256 `0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`, com o manifesto externo ao lado. O usuário testou o pacote em 30/11/2026, relatou que "está funcionando" e encerrou esta etapa.
- **Repositório.** O código foi enviado para o repositório **privado** `tioitachinho/wwe-svr-collection` (branch `main`, commit `a28895d`, e-mail noreply da conta). O login do `gh` está ativo neste PC.
- **Publicação pendente.** A release v0.1.0 e o repositório público aguardam ordem do usuário. Nada foi publicado. Esta atualização de documentação é só um commit local; ela não foi enviada.

# HANDOFF — candidato final r7 (30/11/2026)

- **Candidato da 0.1.0.** `out/Collection-Windows-x64-v0_1_0-full-ui-r7.zip`, 227.880.773 bytes, SHA-256 `0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`, 388 entradas, com o manifesto externo ao lado. Mesmos executáveis e ports do r6, que fica superado; mudaram só os textos com o contato.
- **Contato da oferta de código-fonte.** `https://github.com/tioitachinho/wwe-svr-collection/issues` (repositório `tioitachinho/wwe-svr-collection`, conta GitHub criada pelo usuário em 30/11/2026). O contato aparece nos READMEs PT/EN, no `THIRD_PARTY_NOTICES.md` e nos quatro `SOURCE.txt`, sem marcador restante. A página de Issues só fica acessível ao público quando o repositório for público.
- **Próximo passo.** Login do `gh`, repositório privado, remoto `origin`, e-mail noreply nos commits, conferência do que está commitado. O push e a release dependem do "pode enviar" do usuário.

# HANDOFF — preparação da publicação (30/11/2026)

- **Feito localmente, sem gerar ZIP.** Os READMEs PT/EN citam os botões reais da aba Conteúdo ("Escolher a ISO...", e "Instalar a ISO..." no 2011); os demais nomes citados (Jogar, SALVAR, BAIXAR CAPAS, Instalar, Perfis e saves, Conteúdo, Sobre) conferem com a interface do r6.
- **Frontend independente de `out/`.** Os 12 arquivos do COGBox que o frontend compila (5 fontes e 7 cabeçalhos) estão em `frontend/third_party/cogbox-upstream/`, copiados do commit `43b3a4bb`, com a `LICENSE` MIT do COGBox e um `README.txt`. O conteúdo é idêntico ao de `out/stage2-cogbox`, exceto pelo fim de linha. O `CMakeLists.txt` usa essa pasta por padrão. Um build limpo em `out/refine-0.1.0/build-repo`, sem `COGBOX_UPSTREAM_ROOT`, compilou sem erros. O SDL3 continua sendo uma fonte externa (`-DSDL3_SOURCE`).
- **Oferta de código-fonte pronta para o contato.** O marcador `<<CONTATO-OFERTA-FONTE>>` está em `THIRD_PARTY_NOTICES.md`, nos READMEs PT/EN e no `SOURCE.txt` gerado pelo `package.ps1`. O `package.ps1 -FullUi` agora aceita `-SourceContact <https://...>` (página de Issues do repositório GitHub do TioItachinho ou o canal do YouTube, conforme o usuário informar) e recusa empacotar se algum texto ainda tiver o marcador. Isso foi testado: a recusa não deixou nenhum arquivo em `out/`.
- **Próximo passo.** Quando o endereço existir: gerar o r7 com o comando do r6 mais `-SourceContact`, conferir o ZIP e o manifesto, e só então tratar do repositório remoto e da release, com autorização do usuário. O r6 continua sendo o candidato até lá.

# HANDOFF — 0.1.0 Early Access: candidato r6, sem DLSS (30/11/2026)

- **Decisão do usuário (30/11/2026).** Tirar do pacote os binários NVIDIA DLSS (o PC dele não usa DLSS). Manter o código recompilado dos ports, que os próprios projetos já distribuem nas releases.
- **Candidato da 0.1.0.** `out/Collection-Windows-x64-v0_1_0-full-ui-r6.zip`, 227.880.543 bytes, SHA-256 `5371B6F8073DED510B3E1A3BD941733BFC653B7001A6564BAE80B4EEAAEA8F45`, 388 entradas (387 arquivos + `SHA256SUMS.csv`), com o manifesto externo ao lado. `WWECollection.exe` (`83C4218C…4219`) e `Collection.exe` são os mesmos do r5, portanto a interface aprovada no r5 não mudou. O r5 fica superado.
- **O que mudou.** No `ports/2011` saíram `nvngx_dlss.dll` e `NVIDIA DLSS licence.txt`; o pacote não tem nenhum binário NVIDIA. O `release_files.txt` do 2011 perdeu as 50 linhas dos arquivos que o pacote não leva (DLSS, Bundled Mods e Android), para o launcher nativo não acusá-los como faltando nem baixá-los sozinho. Isso já acontecia no r3–r5 com os Bundled Mods. É a única alteração num arquivo de port, registrada no `SOURCE.txt` do 2011. 2008–2010 ficaram byte a byte iguais ao r5.
- **Instalações existentes.** A atualização mantém um `nvngx_dlss.dll` que já esteja em `ports/2011`: o atualizador não apaga nada fora do manifesto. O port continua oferecendo DLSS a quem já o tinha. Quem quiser DLSS pode colocar o próprio arquivo em `ports/2011` (README).
- **Pendências antes de publicar.** (1) Canal de contato público para a oferta de código-fonte GPL. (2) Conta GitHub do criador, para criar depois o repositório remoto privado. A revisão do DLSS saiu da lista: os binários foram removidos. O código recompilado dos ports foi aceito pelo usuário.

# HANDOFF — 0.1.0 Early Access: candidato r5 aprovado visualmente (30/11/2026, 15:51)

- **Aprovação.** O usuário aprovou a interface do r5 em 30/11/2026, às 15:51, pelas capturas em `out/refine-0.1.0/capturas/comparativos-r5`. É uma aprovação visual por capturas, sem gameplay.
- **Candidato da 0.1.0.** `out/Collection-Windows-x64-v0_1_0-full-ui-r5.zip`, SHA-256 `DB59B7401DA6177DFB7FC9C20BA69B6406F4EFE2B9C33F7CE9045DBD604CA505`, com o manifesto externo `out/Collection-Windows-x64-v0_1_0-full-ui-r5.manifest.csv`.
- **Superados.** O r4 (`3885BABE…2669`) tem o atualizador com defeito e não deve ser publicado. O r3 fica só como histórico.
- **Pendências antes de publicar.**
  1. Canal de contato público para a oferta de código-fonte GPL dos ports 2008–2010 (`ports/<ano>/SOURCE.txt`).
  2. Revisão dos termos de redistribuição do `nvngx_dlss.dll` do 2011 e do código recompilado do jogo dentro dos executáveis dos ports.
  3. Conta GitHub do criador. O repositório remoto privado será criado depois; até lá não há remoto nem publicação.
- Nada foi publicado. Esta atualização só altera a documentação.

# HANDOFF — refino 0.1.0, candidato full-ui-r5 (30/11/2026)

- **r3 não aprovado pelo usuário** ("alguns botões em inglês, interface não extremamente fiel ao COGBox"). Segunda rodada feita; o candidato agora é `out/Collection-Windows-x64-v0_1_0-full-ui-r5.zip`, 259.034.943 bytes, SHA-256 `DB59B7401DA6177DFB7FC9C20BA69B6406F4EFE2B9C33F7CE9045DBD604CA505`, 390 entradas. `WWECollection.exe` `83C4218C…4219`; `Collection.exe` e ports iguais ao r3. Parado de novo para aprovação visual.
- **Mudanças desde o r3.** Todos os rótulos, dicas e avisos alcançáveis ficaram em pt-BR no próprio código, sem depender de `lang/`. Perfis e saves, Conteúdo e Sobre refeitos no estilo da aba Sobre do COGBox (lâmpadas, botões pequenos em linha, caixas de seleção, Pastas/Problemas/Configurações/Licenças). A tela cheia do launcher saiu de Exibição e foi para Sobre, como no COGBox. CHANGELOG com o resumo dos testes.
- **Defeito corrigido.** `Update-Collection.ps1` e `Update-Ports.ps1` rodados da pasta da instalação sem `-Installation` paravam antes de começar: com `[CmdletBinding()]`, o padrão `$PSScriptRoot` chega vazio no Windows PowerShell 5.1 (reproduzido). Agora usam a pasta do próprio script. Instalações r2/r3 têm o script antigo: atualize passando `-Installation <pasta>`. Os READMEs mostram o comando completo com `-ExecutionPolicy Bypass`.
- **r4** (`3885BABE…2669`) foi gerado antes de achar o defeito e ficou superado; não publicar. O r3 também fica só como histórico.
- **Capturas.** `out/refine-0.1.0/capturas/comparativos-r5/` (12 comparativos) e telas sem `lang/` (`semlang-*`).
- **Pendências para decidir:** as mesmas do r3, exceto a 2 (CHANGELOG), já resolvida.

# HANDOFF — refino 0.1.0, candidato full-ui-r3 (30/11/2026)

- **Parado para aprovação visual.** Candidato `out/Collection-Windows-x64-v0_1_0-full-ui-r3.zip`, 259.030.408 bytes, SHA-256 `9B36CEB8B9936B2AB0D90C7E637D9E0487A056B0717B4E0D1D1BC85A4A637073`, 390 entradas (389 arquivos no manifesto + `SHA256SUMS.csv`), manifesto externo `out/Collection-Windows-x64-v0_1_0-full-ui-r3.manifest.csv`. `WWECollection.exe` novo (`01282274…0B1E`); `Collection.exe` é o mesmo do r2 (`250F2AEB…864F`).
- **Frente A.** Os quatro ports entram em `ports/2008..2011`, sem alteração, a partir dos ZIPs oficiais (hashes fixados no `package.ps1`). Android e Bundled Mods do 2011 ficam fora. Cada pasta ganha `SOURCE.txt` (oferta de fonte com commit exato); o 2011 ganha `LICENSE-SvR2011-port.txt`. A primeira execução acha os ports sem "Associar port" e pede só a ISO; o 2011 usa a extração única existente (`--install 2011`). `Update-Collection.ps1` atualiza os programas dos ports e preserva ISO, extração do 2011, saves, TOML e cache dos ports, covers e INIs.
- **Frente B.** Páginas de configuração no layout do COGBox (duas colunas com grupos, resumo, SALVAR, painel escuro sólido, abas de largura igual) com as opções reais de cada port gravadas em `svr<ano>.toml`. `lang/` vai no pacote; textos visíveis em pt-BR; links do GitHub do COGBox trocados por arquivos locais. Biblioteca com SOLTE SUA CÓPIA AQUI, versão e crédito no canto.
- **Capturas.** `out/refine-0.1.0/capturas/comparativos/` (12 comparativos COGBox × Collection) e as capturas individuais em `out/refine-0.1.0/capturas/`.
- **Commits locais.** `529ab6b` (frontend) e `fceeeb5` (empacotador, atualizador e textos), mais o desta documentação. Nada foi publicado nem enviado.
- **Pendências para decidir.** (1) O ZIP r2 não está em `out/` (só o manifesto); o teste do atualizador partiu do full-ui anterior. (2) O `CHANGELOG.md` dentro do r3 não traz o resumo dos testes que os READMEs mencionam; corrigir num próximo ZIP com outro nome. (3) A redistribuição de `nvngx_dlss.dll` (2011) e o código recompilado do jogo dentro dos executáveis dos ports dependem dos termos de cada projeto; o pacote só repassa as releases oficiais sem alterá-las. (4) A oferta de fonte cita o responsável, mas ainda não há canal de contato público. (5) A mídia do 2011 é gravada no `Collection.ini` como caminho absoluto; mover a pasta da coleção exige recadastrar.

# HANDOFF — 0.1.0 Early Access, pacote r2 (30/11/2026)

- **Pacote a publicar.** `out/Collection-Windows-x64-v0_1_0-full-ui-r2.zip`, SHA-256 `45AE04C3960A34CD50476013C0A10F88C34F25A53A0AF133BA596CE90F7C81CC`, com manifesto externo `out/Collection-Windows-x64-v0_1_0-full-ui-r2.manifest.csv`. Os binários são os mesmos do pacote anterior. As mudanças estão nos textos atualizados e no novo `Update-Collection.ps1`. O ZIP full-ui anterior (`D95920D8…4EE5`) continua preservado.
- **Feito.** Modo `-FullUi` no empacotador e atualizador com backup e rollback. Os testes de ZIP, fumaça e atualizador estão registrados em TESTS.md. Foi criado o repositório git local `main`, sem remoto, com `frontend/` copiado do fonte validado.
- **Fora do git, por conter caminhos locais.** `AGENTS.md`, `ANALYSIS.md`, `STORAGE_AUDIT.md` e `packaging/Resolve-CollectionIso.ps1`. Em BUILD.md e TESTS.md, os caminhos pessoais viraram `<raiz do projeto>` e `<pasta dos ports>`.
- **Retomada.** Falta publicar, o que depende do criador. Para o GitHub, crie a conta e o repositório privado e só então configure o remoto. Pendências técnicas: o atualizador ainda não substitui o `SHA256SUMS.csv` da instalação, e os cinco fontes Gears2/Gears3-Native usados pelo `frontend/` ficam em `out/stage2-cogbox`, fora do repositório. A ETAPA 4.2 continua aguardando autorização.

# HANDOFF — ETAPA 4.1 concluída

## Publicação 0.1.0 Early Access — em preparação (30/11/2026)

Decisão do usuário em 30/11/2026: publicar a 0.1.0 Early Access antes da versão 1.0, porque a Collection já funciona bem. Atualizações virão depois. Isso não muda o estado das etapas: a ETAPA 4.2 continua aguardando autorização.

- Pacote válido: `out/Collection-Windows-x64-v0_1_0-full-ui.zip`, SHA-256 `D95920D8762E778558F902B7010A8CB73977490E5208CAB681172B71E6EE4EE5`. `WWECollection.exe` é a interface principal (SHA-256 `1965DFCDA33C2C536BF0720977D32E097AD9C401EEB456151838D8A8EAD98B73`) e `Collection.exe` é o backend. Hashes conferidos de novo em 30/11/2026, sem executar nada.
- Os ZIPs `early-access`, `early-access-acceptance`, `early-access-final-review` e `final-review-r2` são a edição reduzida, só com `Collection.exe`. Ficam preservados, mas não devem ser publicados.
- Licença: a Collection usa MIT, Copyright (c) 2026 TioItachinho, nome público do criador. O aviso MIT do COGBox (Shagg) fica em `licenses/COGBox-MIT.txt`.
- Capas: o botão GET BOX ART e a abertura do launcher baixam do x360db apenas as capas que faltam. O download dos fundos, como no COGBox, fica para uma atualização futura.
- Pendências antes de publicar: empacotador e atualizador que conheçam o `WWECollection.exe`, novo ZIP testado e repositório git local. O repositório privado no GitHub fica para quando o criador tiver conta. Nada foi publicado.


Aprovação visual definitiva recebida em 30/11/2026 após a substituição das quatro capas e dos quatro fundos. ETAPA 4.2 aguarda autorização. ETAPAS 4.3–4.6 não iniciadas.

- [x] Fixar os oito recursos aprovados em `out/stage4.1/artes-aprovadas.sha256.csv`, sem alterar os bytes.
- [x] Verificar arte por título, transições, reabertura, tela cheia, janela, perfil e oito abas. Evidências em `out/stage4.1/validacao-fechamento`.
- [x] Confirmar 42 hashes de executáveis e DLLs. Reaproveitar as evidências D3D12, Vulkan, menu nativo, controles e estabilidade. Nenhuma compilação ou partida foi repetida.
- [x] Proteger as oito artes contra gravação de cache. O script de preparação verifica os hashes e recusa repovoar uma montagem aprovada incompleta. O restaurador reaplica somente leitura.
- [x] Criar e restaurar `out/stage4.1/marco-estavel-etapa-4.1.zip`. São 99 arquivos e 247.707.286 bytes compactados. SHA-256 `1DB7C2696FD782F829F74D9BE40B140D45FA9100E7785DFA009F99884D57ED11`.

O candidato aprovado permanece em `preview-definitiva`. A retomada modificou `open-preview.ps1`, adicionou `restore-marco-4.1.ps1`, consolidou os manifestos e o ZIP e atualizou a documentação oficial. A restauração foi testada em `validacao-fechamento/restaurado`. Mídias e dados de jogo permanecem locais. BUILD.md registra o comando de restauração. O último checkpoint registrou 18.049.138.688 bytes livres em C:. Os hashes dos marcos anteriores conferiram e os cinco clones seguiram limpos.

## Histórico da revisão

- [x] Registrar a diretriz em AGENTS.md e ROADMAP.md.
- [x] Restaurar `backdrop_draw` e a composição do carrossel original. Os fundos usam imagens locais `<ano>-background.png/jpg` quando disponíveis. A arte promocional da capa já armazenada é o fallback local, sem inclusão no pacote público.
- [x] Adaptar `player_plate`, a edição de nome, o teclado de controle e o desenho da grade de `player_icon.cpp`. Nome e avatar ficam no INI visual, vinculados ao ID que o backend já seleciona. A janela lista as árvores `profiles/*-player` e delega criação e seleção a `--profile`. Saves e identidade Online dos ports ficam no backend nativo.
- [x] Remover download de capas da aba Exibição e manter a ação na biblioteca. Capturar os quatro títulos, as oito abas e as três telas do perfil.
- [x] Verificar nome e avatar em fixture isolada, preservando o SHA-256 do INI de seleção e a árvore de saves.
- [x] Compilar e validar Vulkan 2009 e 2010. Foram reaproveitados 113 e 172 objetos guest, respectivamente, depois de verificar fontes e flags. Os objetos de entrada e encerramento foram reconstruídos com os fontes corrigidos da ETAPA 3. Os menus abriram, as capturas foram conferidas e ambos saíram com código 0. Os dois binários foram promovidos somente a `preview-definitiva`, com SHA-256 conferido.
- [x] Aprovação visual definitiva recebida em 30/11/2026.

As montagens anteriores ficam em `out/stage4.1/preview` e `out/stage4.1/preview-revisao`. O candidato entregue está em `out/stage4.1/preview-definitiva`. O SHA-256 do marco de referência `out/stage3/marco-estavel-etapa-3.zip` coincidiu com o registro. O limite de utilização não pôde ser consultado. O último checkpoint de C: registrou 19.601.829.888 bytes livres e nenhum jogo ou compilador ficou em execução.

## Retomada da ETAPA 4.1 — 29/11/2026

- [x] Confirmar o ponto de retomada, os artefatos e as validações. O 2009 Vulkan saiu com código 0 e o SHA-256 confere com o candidato, assim como o 2010. O resultado 0 do 2008 e sua captura já estão registrados. O ZIP da ETAPA 3 conferiu e os cinco clones estavam limpos.
- [x] Localizar o carregador e as URLs dos fundos originais no commit `43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`. O carregador aplica um JPEG completo por título, com recorte central e escurecimento em tempo real. As quatro artes WWE ainda não estão na montagem.
- [x] Confirmar a troca direta na fixture 4/4 em `out/stage4.1/validacao-fundos-fixture/results.csv` e criar `out/stage4.1/capturas-definitiva/comparativo-cogbox-wwe.png` com as capturas existentes.
- [x] Consolidar as quatro capas e quatro fundos aprovados e validar o candidato em 30/11/2026.

A retomada alterou AGENTS.md, ROADMAP.md, HANDOFF.md, ANALYSIS.md, PROGRESS.md, BUILD.md e TESTS.md. Criou a fixture sintética e o PNG comparativo em out/stage4.1. Fontes e binários recuperados em `out/stage4.1`. Nenhum build ou teste de jogo foi repetido. C: registrou 20.321.218.560 bytes livres na retomada e 20.275.761.152 bytes após gerar a fixture e o comparativo. Percentual de utilização indisponível.


## Arquivos e retomada

- `front.cpp`, `main.cpp`, `page.cpp`, `capture-definitiva.ps1` e `test-perfil-definitivo.ps1` ficam em `out/stage4.1`. Os PNG estão em `capturas-definitiva` e a evidência de persistência em `validacao-perfil-definitiva/result.txt`.
- A abertura usa `powershell.exe -NoProfile -ExecutionPolicy Bypass -File out/stage4.1/open-preview.ps1`.
- Os builds Vulkan usam `cmd.exe /d /c '"out\stage4.1\build-vulkan.cmd" 2009'` e o mesmo comando com `2010`. Antes de repetir, leia `menu-<ano>-vulkan/build-final.log` e verifique `build/svr<ano>.exe`. As saídas intermediárias são mantidas para retomada incremental.
- Evidência Vulkan. `out/stage4.1/vulkan-definitiva.csv` e `validacao-vulkan-<ano>/{menu.png,game.log,result.txt}`. O teste automatizado abriu o menu pelo gancho de captura. No 2009, foi reaproveitado o gancho opt-in do próprio menu, seguindo os caminhos de 2008/2010. O teste não mede hotplug físico.
- Próxima ação. Aguardar autorização para a ETAPA 4.2. Para recuperar a interface aprovada, siga o procedimento do marco em BUILD.md.

