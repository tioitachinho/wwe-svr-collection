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

