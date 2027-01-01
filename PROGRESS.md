## 0.1.5 com os ports novos (pacote final) — 01/01/2027

- [x] Pedido do usuário: verificar a 0.1.5 de novo, com todos os ports atualizados, e fazer as conferências de antes da publicação.
- [x] Ports: 2007 v3.3, 2008 v3.3, 2009 v4.3, 2010 v3.4 e 2011 v2.3.0. No launcher mudam as versões padrão e a aba Conteúdo do 2008, que agora abre a pasta de mods.
- [x] `out/publicacao-0.1.5-ports-novos/wwe-svr-collection-0.1.5.zip`. Resultados em TESTS.md.
- [ ] Publicar: só com a ordem do usuário. Se for em outro dia, trocar a data no título do CHANGELOG e montar de novo.
- Possibilidade, não pedida: tradução do 2008, que passou a aceitar mods.

## 0.1.5 (pacote final) — 30/12/2026

- [x] Pedido do usuário: a caixa da aba Sobre mostra juntas as novidades das 3 últimas versões, geradas do CHANGELOG, com a instalada marcada; as notas da release também. A montagem para se faltar texto ou data em uma das três.
- [x] `out/publicacao-0.1.5/wwe-svr-collection-0.1.5.zip` montado e conferido (TESTS.md).
- [ ] Publicar: só com a ordem do usuário. Se for em outro dia, trocar a data no título do CHANGELOG e montar de novo.

## 0.1.5 r3 (sair do jogo pelo F1 e launcher escondido) — 30/12/2026

- [x] Pedido do usuário: botão SAIR DO JOGO no F1 que volta ao launcher, e o launcher fora da tela com o jogo aberto. O launcher não pode encerrar (é ele que ouve o F1): a janela fica escondida e volta quando o jogo fecha.
- [x] Abrir o launcher de novo com o jogo aberto mostra o painel do F1 do que já está rodando (um por pasta; `second_instance`, em `main.cpp`).
- [x] `out/wwe-svr-collection-0.1.5-r3.zip`, extraído em `out/teste-0.1.5-r3/Collection`. Resultados em TESTS.md.
- [x] Usuário testou a r3: "os 3 itens funcionam" (sair do jogo em luta com o controle, launcher que some e volta, abrir de novo com o jogo aberto).

## 0.1.5 r2 (antivírus) — 30/12/2026

- [x] `Collection.exe` recompilado com nome, versão, autor e ícone (`launcher/collection.rc.in`; o número vem de `app.h`). Ver TESTS.md.
- [x] O usuário decidiu não trocar o ZIP da 0.1.4: a correção sai na 0.1.5.
- [x] Usuário testou `out/teste-0.1.5-r2/Collection`: "os 4 itens estao ok" (5 jogos sem aviso do antivírus, L1/R1, troca de jogo, F1 em luta). As opções foram comparadas com a 0.1.4 por análise do código: nenhuma removida.

## 0.1.5 r1 (visual próprio e L1/R1 na tela) — 30/12/2026

- [x] Estilo da prévia v3 com desfoque leve, SMACKDOWN em azul e RAW em vermelho, na biblioteca, nas configurações, nos avisos, nos perfis e no painel do F1. Só o desenho e os ícones mudam.
- [x] L1/R1 (LB/RB no Xbox) ao lado de JOGAR e CONFIGURAÇÕES e nas pontas das abas; somem sem controle.
- [x] Crédito do canto: "Visual próprio da WWE Collection · código baseado no COGBox de Shagg (MIT)", pedido pelo usuário.
- [x] `out/wwe-svr-collection-0.1.5-r1.zip`, extraído em `out/teste-0.1.5-r1/Collection`. Resultados em TESTS.md.
- [ ] Aprovação do usuário. Ramo local `v0.1.5-visual`; sem push, nada publicado.

## 0.1.4 corrigida: ZIP da release trocado — 30/12/2026, 19:20

O usuário ouviu a música do 2007 na 0.1.4.1 r1, pediu a versão mostrada como 0.1.4 e escolheu trocar o ZIP da release `v0.1.4`.

- [x] `out/publicacao-0.1.4-corrigida/wwe-svr-collection-0.1.4.zip` (267.176.462 bytes, `5798B2A6BD3FF9FE2F7B3990C276E7ED8E57174207BD8A57E9B94EF60F6DABF9`); o download público tem o mesmo SHA-256. O antigo (3 downloads) está em `out/publicacao-0.1.4`. A tag não mudou.
- [x] Quem já tinha a 0.1.4 não recebe aviso (o launcher compara só o número); está nas notas da release.
- [x] Código da correção no `main` (`950e461`), autorizado pelo usuário.

## 0.1.4.1 r1 (música do 2007 na biblioteca) — 30/12/2026

Relato do usuário: o 2007 não toca música como os outros. Causa: ele guarda as músicas num banco XACT (`music/DVD_Music.xwb`), e a 0.1.4 saiu sem leitor para esse formato.

- [x] `wwe_music::xwb_decode` lê da ISO as ondas 228 a 239 (as 12 músicas inteiras da trilha), com o mesmo decodificador dos outros. Código próprio: o COGBox não lê bancos XACT.
- [x] `out/wwe-svr-collection-0.1.4.1-r1.zip` (267.176.897 bytes, `B96DD512A9679A9FAD03D1327A7AC8FCDC1154FF190C35F816377EA65E9BE6C8`), extraído em `out/teste-0.1.4.1-r1/Collection`.
- [ ] Usuário ouvir e aprovar. Nada publicado.

## 0.1.4 PUBLICADA — 30/12/2026

- [x] Aprovada pelo usuário. `main` em `ba3986d`; release `v0.1.4` (https://github.com/tioitachinho/wwe-svr-collection/releases/tag/v0.1.4). ZIP baixado do endereço público com o mesmo SHA-256 (`14F0EBC2…9227`).
- [x] A 0.1.3 encontra a 0.1.4 e mostra ATUALIZAR PARA 0.1.4. A consulta fica guardada por até 6 horas; "Procurar agora", na aba Sobre, consulta na hora.
- [ ] Próxima: 0.1.5 (rework gráfico). Refazer sobre o `main`.

## 0.1.4 — pacote final montado, NÃO publicado — 30/12/2026

- [x] `out/publicacao-0.1.4/wwe-svr-collection-0.1.4.zip` (267.173.625 bytes, `14F0EBC29CE35927333D201F054DEA02EB29C24D2888A11462CAE32F54B89227`) e `NOTAS-DA-RELEASE.md` na mesma pasta. Igual ao r6 aprovado; só o `CHANGELOG.md` ganhou a data.
- [ ] Publicar: só com ordem do usuário. Se for outro dia, trocar a data no CHANGELOG e montar de novo (muda o SHA-256).

## 0.1.4 r6 (novidades mais claras) — 30/12/2026

Pedido do usuário: deixar claro, na caixa do que mudou, que a tradução do 2007 e do 2010 foi criada.

- [x] Novidades divididas por assunto, com títulos em maiúsculas, em português e inglês; a montagem aceita títulos e confere itens e títulos nas duas línguas.
- [x] `out/wwe-svr-collection-0.1.4-r6.zip` (267.173.630 bytes, `103666EB28F4C67966DE03108B6D4E2416A289B424210A03B21C63D22DA094CE`), extraído em `out/teste-0.1.4-r6/Collection`. Só textos mudam em relação ao r5.
- [ ] Aprovação do usuário para publicar. Sem push.

## 0.1.4 r5 (informações da versão conferidas na montagem) — 30/12/2026

Reclamação do usuário: a cada versão, as informações ficavam desatualizadas e era ele quem percebia.

- [x] Novidades e notas da release saem do CHANGELOG; versões dos ports, de `packaging/ports.ps1`; número da versão, de `app.h`. A montagem para se algo não bate (ver BUILD.md). Código próprio: o COGBox não tem essa conferência.
- [x] `out/wwe-svr-collection-0.1.4-r5.zip` (267.173.199 bytes, `35D98A0173193E7D3E92ABE153E844D0A3A04EDC89EDCA1DBF59B0F064DDA033`), extraído em `out/teste-0.1.4-r5/Collection`. Só o `CHANGELOG.md` muda em relação ao r4.
- [ ] Aprovação do usuário para publicar. Sem push. O pacote final exige a data no título da entrada do CHANGELOG.

## 0.1.4 r4 (teste local, verificação geral da versão) — 30/12/2026

Pedido do usuário: conferir se o launcher traz as informações da 0.1.4 e verificar todo o resto.

- [x] Corrigido: o `NOVIDADES.txt` não tinha a seção da 0.1.4 (a aba Sobre mostrava o texto da 0.1.3 como se fosse da 0.1.4). Leia-me em português e inglês: F5 dos mods e o aviso de reinstalar a tradução do 2009.
- [x] Rascunho das notas em `out/publicacao-0.1.4/NOTAS-DA-RELEASE.md`; falta o SHA-256 do pacote final.
- [x] `out/wwe-svr-collection-0.1.4-r4.zip` (267.172.120 bytes, `563A059AFCE5EFA69F2712B94A1A1D287EFD50CA5A5C797875E66695A9F7A5F5`), extraído em `out/teste-0.1.4-r4/Collection`. Programas e traduções iguais aos do r3.
- [ ] Aprovação do usuário para publicar. Sem push.

## 0.1.4 r3 (teste local, avisos do 2009 e termos essenciais) — 30/12/2026

Pedido do usuário: traduzir os avisos de luta também no 2009; só nomes próprios e coisas não essenciais ficam no original.

- [x] 2009: DESISTÊNCIA, PIN, TOQUE NA CORDA, TEMPO ESGOTADO, CONTAGEM FORA, PRIMEIRO SANGUE, GOLPE DE ASSINATURA, LEVANTE-SE!, Arrombar, Mexa, Troca especial e Troque!. O aviso da música saía "MSICA" (a fonte não tem o ú minúsculo): virou "Tema de entrada".
- [x] 2010: TROCA ESPECIAL, TROQUE!, PRIMEIRO SANGUE, MEDIDOR DE HYPE e nomes de países. 2007: "Finalizador" em dois avisos.
- [x] Textos: categorias de peso nos três; instruções de troca de parceiro; vestiário no 2007 e no 2010; "córner" no 2009.
- [x] `out/wwe-svr-collection-0.1.4-r3.zip` (267.171.503 bytes, `D83460011F70FEDFE755E0F1FD4A5F0530BAF1F8FB46239BB83C7C2234ED9D7A`), extraído em `out/teste-0.1.4-r3/Collection`. Programas iguais aos do r2.
- [ ] Teste do usuário. Não publicada, sem push.
- [x] Decisão do usuário (30/12): deixar como estão as imagens que o jogo em inglês também usa ("TONIGHT", "STILL TO COME", "None"/"No", "SECURITY", adesivos do Highlight Reel).

## 0.1.4 r2 (teste local, revisão da tradução do 2007 e do 2010) — 30/12/2026

Pedido do usuário: revisar os dois jogos e traduzir o que tivesse faltado, com a lógica do 2009.

- [x] Conferidos 6.467 textos (2007) e 55.315 (2010) e as imagens com texto. Faltavam no 2010: 2 textos, 206 falas das histórias de exemplo, 283 linhas do contrato online (tradução não oficial), cerca de 176 textos das telas de carregamento e as imagens das cenas; nos dois, letreiros de luta (PINFALL, COUNT OUT, TIME OUT, ROPE BREAK...); no 2007, 2 fotos de dicas e a palavra "Corner".
- [x] BAIXAR CAPAS do 2007 usa a capa e o fundo do usuário na release "artes". Sem mudança de código: `art_download_one` já procura lá primeiro para qualquer jogo.
- [x] `out/wwe-svr-collection-0.1.4-r2.zip` (267.020.203 bytes, `B84C5EE8FED98985227829BA3FD236754CDD4083A55590397B510FC076A4CCC4`), extraído em `out/teste-0.1.4-r2/Collection`. Programas iguais aos do r1; mudam só os dois `.wpt` e o CHANGELOG.
- [ ] Teste do usuário. Não publicada, sem push.
- [ ] Se o usuário quiser: igualar no 2009 os letreiros PINFALL, GIVE UP, COUNT OUT, TIME OUT e ROPE BREAK, ainda em inglês na 0.1.3.

## 0.1.4 r1 (teste local, SvR 2007 e tradução do 2007 e do 2010) — 30/12/2026

Pedido do usuário: traduzir o 2010 e incluir o 2007 no launcher; o rework gráfico fica para a 0.1.5.

- [x] 2007 (port v3.2) no launcher como os outros. No pacote ele vai em `port-2007/`, porque o atualizador da 0.1.3 recusa pastas novas dentro de `ports/`; a coleção muda para `ports/2007` ao abrir (`port_2007_place`).
- [x] 2010 e 2007 em português no lugar do italiano, com as regras do 2009: `traducao/ptbr-2010.wpt` e `traducao/ptbr-2007.wpt`, montados da ISO do jogador, com Instalar e Remover na aba Conteúdo.
- [x] `out/wwe-svr-collection-0.1.4-r1.zip` (266.356.040 bytes, `233054945F2EF3BCAEBCA4B3CB93412CDE6E92830DC8EAE6BB0BA2FAC5533EE9`), extraído em `out/teste-0.1.4-r1/Collection`. Branch local `v0.1.4-2007-2010`.
- [ ] Teste do usuário. Não publicada, sem push.

## 0.1.3 (pacote de publicação, refeito do r5) — 30/12/2026

- [x] `out/wwe-svr-collection-0.1.3.zip` (221.669.443 bytes, `F04744D4CB903E3565A33BD5FEE95FF5C8F3337234E96BE072B7D04F7BE51C7C`). O anterior, com o fundo original dos letreiros, está em `out/0.1.3-anterior/20261230-r4-fundo-original` e não deve ser publicado.
- [x] Notas em `out/publicacao-0.1.3/NOTAS-DA-RELEASE.md`, com os ports 2008 3.2, 2009 4.2, 2010 3.3 e 2011 2.2.9.
- [x] Publicada em 30/12/2026 com a ordem do usuário: https://github.com/tioitachinho/wwe-svr-collection/releases/tag/v0.1.3 (código `666fbe4` no `main`).

## 0.1.3 r5 (teste local) — 30/12/2026

- [x] Usuário escolheu tirar o fundo original dos letreiros: o pacote leva só o texto desenhado e instruções; o fundo é montado da ISO na instalação (`render`/`add_images` em `frontend/src/ptbr_patch.cpp`). Código próprio: o COGBox não tem montagem de texturas DXT5.
- [x] Ports atualizados a pedido do usuário: 2009 4.2 e 2010 3.3 (2008 3.2 e 2011 2.2.9 já eram os mais novos). A aba Conteúdo do 2010 agora abre a pasta de mods.
- [x] `out/wwe-svr-collection-0.1.3-r5.zip` (221.669.443 bytes, `639CA5D13963E37459284265FFEDABE0515803DE47EF2F99F2A00DE91184094B`), extraído em `out/teste-0.1.3-r5/Collection`. Sem commit.
- [x] Teste do usuário (30/12): "esta funcionando".
- [ ] Backup de saves: incluir `userdata-mods` do 2010 (`launcher/archive.cpp`), se o usuário quiser.

## 0.1.3 (pacote de publicação) — 30/12/2026

- [x] `out/wwe-svr-collection-0.1.3.zip` (221.368.513 bytes, `F14E521FD221C258A8AFF7E0B6C07D2D1920FE9A3A6A5435692D4AD891ACB345`). Notas em `out/publicacao-0.1.3/NOTAS-DA-RELEASE.md`.
- [ ] Publicar: aguarda a ordem do usuário. Sem commit, push, tag ou release.

## 0.1.3 r4 (teste local, avisos da tradução) — 30/12/2026

- [x] READMEs, NOVIDADES, CHANGELOG, aba Conteúdo e dica do idioma: o português substitui o italiano; palavra em italiano ou inglês deve ser relatada (menos nomes próprios e logos). Botão "Relatar erro da tradução".
- [x] `out/wwe-svr-collection-0.1.3-r4.zip` (221.368.517 bytes, `5E06449642C53248F226F936B9F06B9748A05FF37C28D2E116184E0DF8F27250`). Sem commit, não publicada.

## 0.1.3 r3 (teste local, tradução do 2009) — 29/12/2026

- [x] Usuário aprovou a tradução do 2009. Ela entra como opção na aba Conteúdo (Instalar/Remover tradução), montada da ISO do jogador; o pacote leva só `traducao/ptbr-2009.wpt`.
- [x] 2011: aviso falso de "port atualizado" corrigido.
- [x] Pedido de suporte à tradução no 2008/2010 publicado: https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP/issues/18
- [x] `out/wwe-svr-collection-0.1.3-r3.zip` (221.366.843 bytes, `D8817FC86BBCE6C0A02695F0907D992D2B6AACFFBC0198208E554F143C41EF99`). Branch local `v0.1.3-botao-port`, sem commit.
- [ ] Teste do usuário. Não publicada. O pedido ao criador do 2011 é enviado pelo usuário.

## 0.1.3 r2 (teste local, botão vermelho dos ports) — 28/12/2026

Usuário: o botão vermelho da página inicial não aparecia para os ports (só olhava a versão da coleção).

- [x] ATUALIZAR PORT <ano> PARA <versão> no alto da biblioteca (jogo da frente primeiro), com a mesma instalação da aba Conteúdo; JOGAR espera a troca do port terminar.
- [x] `out/wwe-svr-collection-0.1.3-r2.zip` (220.535.114 bytes, `A0580E9D9FA397480DAB8F4C60BB69E8F67989D5A6F8B2F7036143052740B4E8`). Branch local `v0.1.3-botao-port` (`out/wt-botao-port`), sem commit.
- [ ] Teste do usuário: atualização real do 2009 (4.2) e do 2010 (3.2) pelo botão. Não publicada.

## 0.1.3 (teste local, só o ícone nos jogos) — 28/12/2026

- [x] Ícone (símbolo da WWE) na janela e na barra de tarefas do 2008, 2009 e 2010, posto pelo launcher a cada segundo (da `v0.1.3-correcoes`, agora com o ícone do próprio `WWECollection.exe`). Sem a tradução.
- [x] `out/wwe-svr-collection-0.1.3.zip` (220.532.668 bytes, `E457E5E8EDD2A0558F02583270E96AC78FEED3659F0CA20BD4D7BCC83F757B23`). Substitui o `Collection-Windows-x64-v0_1_3-teste-r2.zip`.
- [ ] Teste do usuário nos três jogos. Não publicada.
- Tradução (análise de 28/12): 2009 pela pasta `mods`; 2008 e 2010 por pasta extraída da ISO; no 2011 o port desliga o online se o `string.pac` mudar. Espera decisão do usuário.
- Ports novos fora deste pacote: 2009 v4.2 e 2010 v3.2 (27/12/2026).

## 0.1.2 (teste local, sobre a 0.1.1 publicada) — 27/12/2026

- [x] Mudanças da 0.1.2 de 04/12 (`3f950a8`) aplicadas sobre o `main` publicado (`aab3235`): capas só pelo BAIXAR CAPAS, símbolo da WWE, nome no estilo SvR, `LEGAL.md`. Correções e ports da 0.1.1 mantidos.
- [x] `out/wwe-svr-collection-0.1.2.zip` (220.532.906 bytes, `14A13944034C4E71BCAA52E0C13FDC4CCFE6FCE1FA93DBDC8F0C40D4A092D000`). Substitui o `Collection-Windows-x64-v0_1_2-teste.zip` de 04/12.
- [x] Ícone do `WWECollection.exe` (arquivo, janela, barra de tarefas) com o símbolo da WWE, a pedido do usuário. O launcher não tem ícone na bandeja.
- [x] Preparada para publicação: sem dados pessoais no código, nos commits e no ZIP; textos revisados; texto da release em `out/publicacao-0.1.2/`.
- [x] Publicada em 27/12/2026 por ordem do usuário: `main` em c687973 e release `v0.1.2`; download público com o mesmo SHA-256 e botão ATUALIZAR PARA 0.1.2 visto na 0.1.1.
- [ ] Jogos abertos nesta versão: sem registro de teste.

## 0.1.1 final (publicada) — 22/12/2026

- [x] r3 aprovado pelo usuário em jogo.
- [x] Ports: 2008 v3.2, 2009 v4.1, 2010 v3.1, 2011 v2.2.9 (ZIPs em `out/ports-0.1.1/`).
- [x] Textos em 0.1.1; `out/wwe-svr-collection-0.1.1.zip` (220.487.717 bytes, `48B7B9F145E7D743F3C0359A28AF0AA15F5853874531CD02A309C1BBED02798C`); texto da release em `out/publicacao-0.1.1/`.
- [x] Teste do usuário com os ports novos (22/12/2026): tudo certo.
- [x] Publicada em 22/12/2026 por ordem do usuário: `main` em d0747ae e release `v0.1.1`; download público com o mesmo SHA-256 e botão ATUALIZAR PARA 0.1.1 visto na 0.1.0.

## 0.1.1 r3 (teste local, ajustes) — 22/12/2026

- [x] Mudanças do painel em jogo (imagem e tela cheia do Windows) só no 2011; 2008-2010 com o caminho da 0.1.0.
- [x] Nome do jogador sem o teclado na tela.
- [ ] Confirmação do usuário em jogo. Não publicado.

## 0.1.1 r2 (teste local, correções) — 22/12/2026

- [x] Painel em jogo: imagem tirada antes de restaurar o launcher e só da janela do jogo (sem a barra de tarefas).
- [x] Nome de perfil com maiúsculas; a mesma pasta é renomeada quando só muda a caixa das letras.
- [ ] Confirmação do usuário em jogo. Não publicado.

## 0.1.1 (teste local) — 04/12/2026

- [x] Excluir perfil, com confirmação e sem apagar nada (pasta vai para `_old-files`).
- [x] 2011: barra de tarefas escondida com o painel aberto no jogo; Back+Start abre o painel.
- [x] Pacote de teste `out/Collection-Windows-x64-v0_1_1-teste.zip` (`6D1B78CC…7CC9`). Não publicado.

## 0.1.0 Early Access — etapa concluída — 30/11/2026

O usuário testou o r7 e relatou que está funcionando. O r7 (`0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`) é o candidato aprovado da 0.1.0. O código está no repositório privado `tioitachinho/wwe-svr-collection`. A publicação (release e repositório público) aguarda ordem do usuário.

## 0.1.0 Early Access — candidato final r7 — 30/11/2026

O r7 tem o contato público da oferta de código-fonte (`https://github.com/tioitachinho/wwe-svr-collection/issues`) e os mesmos binários e ports do r6, que já foram testados. SHA-256 `0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`. A publicação segue em HANDOFF.md.

## 0.1.0 Early Access — candidato r6 sem DLSS — 30/11/2026

A pedido do usuário, o pacote saiu sem os binários NVIDIA DLSS do 2011. A lista `release_files.txt` do 2011 agora traz só o que é distribuído, e o launcher nativo deixa de tentar baixar arquivos que faltam. Novo candidato `out/Collection-Windows-x64-v0_1_0-full-ui-r6.zip` (SHA-256 `5371B6F8073DED510B3E1A3BD941733BFC653B7001A6564BAE80B4EEAAEA8F45`), com a mesma interface aprovada no r5. Testado com instalação limpa, abertura dos quatro jogos e atualização r5 → r6 com rollback.

## 0.1.0 Early Access — r5 aprovado visualmente — 30/11/2026

Em 30/11/2026, às 15:51, o usuário aprovou a interface do candidato r5 pelas capturas comparativas (`out/refine-0.1.0/capturas/comparativos-r5`). O candidato da 0.1.0 é `out/Collection-Windows-x64-v0_1_0-full-ui-r5.zip` (SHA-256 `DB59B7401DA6177DFB7FC9C20BA69B6406F4EFE2B9C33F7CE9045DBD604CA505`). O r4 está superado. A publicação ainda depende das pendências listadas em HANDOFF.md.

## Refino 0.1.0 — candidato full-ui-r5 — 30/11/2026

O r3 não foi aprovado. A segunda rodada deixou todos os textos em pt-BR no próprio código, refez Perfis e saves, Conteúdo e Sobre no estilo do COGBox e corrigiu o atualizador, que não achava a própria pasta quando rodado sem `-Installation`. Novo candidato `out/Collection-Windows-x64-v0_1_0-full-ui-r5.zip` (SHA-256 `DB59B7401DA6177DFB7FC9C20BA69B6406F4EFE2B9C33F7CE9045DBD604CA505`), testado com atualização real a partir do r3 e abertura dos quatro jogos. Aguardando aprovação visual.

## Refino 0.1.0 — candidato full-ui-r3 — 30/11/2026

Plano completo aprovado pelo usuário e executado até o ponto de parada. Os ports oficiais agora vêm no pacote (`ports/2008..2011`, 744.662.916 bytes descompactados no total do pacote, 259.030.408 compactados), com avisos e oferta de fonte. O launcher acha os ports embutidos e pede só a ISO. As páginas de configuração seguem o COGBox e expõem só opções reais dos ports. A interface está em pt-BR com `lang/` no pacote. O atualizador cobre `ports/` preservando dados. Builds, testes e capturas ficaram em `out/refine-0.1.0/`. ZIP `out/Collection-Windows-x64-v0_1_0-full-ui-r3.zip` (SHA-256 `9B36CEB8B9936B2AB0D90C7E637D9E0487A056B0717B4E0D1D1BC85A4A637073`). Aguardando aprovação visual. Detalhes em HANDOFF.md, BUILD.md e TESTS.md.

## Pacote completo r2 e repositório local — 30/11/2026


`packaging/package.ps1` ganhou o modo `-FullUi`, e `packaging/Update-Collection.ps1` foi reescrito para o pacote completo, com backup e rollback de todos os arquivos do manifesto. O novo ZIP é `out/Collection-Windows-x64-v0_1_0-full-ui-r2.zip` (SHA-256 `45AE04C3960A34CD50476013C0A10F88C34F25A53A0AF133BA596CE90F7C81CC`). Ele inclui o atualizador e os textos atualizados. Os binários são os mesmos já validados. O ZIP full-ui anterior e os ZIPs da edição reduzida ficaram intactos. Os testes estão em TESTS.md. Foi criado um repositório git local na raiz (branch `main`), com o fonte do frontend em `frontend/`. Nada foi publicado.

> **Nota de 30/11/2026:** as duas entradas logo abaixo descrevem a edição reduzida (`Collection.exe` sozinho) e foram substituídas. O pacote válido da 0.1.0 é `out/Collection-Windows-x64-v0_1_0-full-ui.zip`, com `WWECollection.exe`. Veja a seção "Correção de rota: preparação da Collection completa".

## Revisão de aceitação do Early Access — 30/11/2026

A revisão confirmou que o ZIP inicial era funcional como launcher reduzido, mas não equivalia à interface gráfica da Etapa 4.1. READMEs PT-BR/EN agora descrevem os recursos Win32 e essa diferença. Os avisos COGBox/MIT e miniz/MIT/Unlicense foram conferidos e completados. A interface final foi testada com as quatro instalações em uma cópia isolada; nenhum port, mídia, save ou perfil original foi alterado. O ZIP corrigido é `out/Collection-Windows-x64-v0_1_0-final-review-r2.zip`; o candidato original e o checkpoint permaneceram intactos. A revisão e seus limites estão em TESTS.md.
## Preparação de publicação 0.1.0 — 30/11/2026

Foi preparado o candidato `out/Collection-Windows-x64-v0_1_0-early-access.zip`, separado do marco privado da ETAPA 4.1. A composição pública mínima usa `Collection.exe` do launcher Win32 e exclui os ports e seus componentes, mídia, artes e dados privados. Foram adicionados READMEs público PT-BR/EN, créditos, licença e avisos dos componentes efetivamente vinculados. O estado de validação consta em TESTS.md. O arquivo permanece no workspace e não foi publicado externamente.
# Progresso

## ETAPA 4.1 concluída — 30/11/2026

O usuário aprovou a interface após substituir quatro fundos e quatro capas. Os oito arquivos foram consolidados com hashes e proteção contra sobrescrita. A validação final confirmou a associação visual, as transições, a reabertura, tela cheia e janela, as oito abas e o perfil. O marco privado `out/stage4.1/marco-estavel-etapa-4.1.zip` foi restaurado e verificado. O manifesto, a proteção e as referências de build estão em BUILD.md. A ETAPA 4.2 aguarda autorização.


## Histórico da revisão definitiva da ETAPA 4.1

A retomada auditou os fundos do COGBox em `ANALYSIS.md` e comprovou pela fixture 4/4 que as artes finais podem ser instaladas por substituição de arquivos. O comparativo está em `out/stage4.1/capturas-definitiva/comparativo-cogbox-wwe.png`. Os resultados Vulkan de 2008–2010 foram confirmados sem repetir os jogos. O candidato permanece em `preview-definitiva`. As quatro artes e a aprovação visual e técnica continuam pendentes.


Conclusões e estados de build em `HANDOFF.md`. O novo candidato está em `out/stage4.1/preview-definitiva`. O compositor e a placa de perfil foram reaproveitados do COGBox. Há capturas para os quatro títulos, as oito abas e três estados do perfil. O ensaio isolado confirmou persistência do nome e avatar sem alterar a seleção de perfil. Os Vulkan 2009/2010 foram reconstruídos em árvores privadas e validados com abertura de menu e saída 0. Os hashes das cópias de preview coincidem com os resultados. A aprovação foi registrada no encerramento acima.

## Histórico da revisão anterior da ETAPA 4.1

- [x] Reorganizar as páginas em Exibição, Gráficos, Controles, Jogabilidade, Áudio, Perfis e Saves, Conteúdo e Sobre.
- [x] Criar quatro fundos originais em código, ligados ao título e à transição do carrossel. Exibir o perfil ativo da coleção no cabeçalho.
- [x] Gerar capturas por jogo e categoria. Registrar o inventário preparatório, incluindo música, em `out/stage4.1/PARIDADE-4.2.md`.
- [x] Religar o menu comum no Vulkan 2008 e confirmar captura e saída 0.
- [x] Recuperar ou reconstruir isoladamente os insumos Vulkan 2009/2010, relinkar o menu e verificar ambos os candidatos. Concluído na revisão definitiva acima.
- [x] Aprovação visual da revisão definitiva recebida em 30/11/2026.

A montagem revisada fica em `out/stage4.1/preview-revisao`. O marco estável da ETAPA 3 conferiu por SHA-256. C: registrou 23.017.439.232 bytes livres após preparar a revisão. A ETAPA 4.2 segue sem autorização.

## ETAPA 4.1 — Interface e organização visual

- [x] Registrar as seis subetapas e o critério de máxima equivalência no roteiro.
- [x] Isolar o candidato em `out/stage4.1` e confirmar o SHA-256 do ZIP estável da ETAPA 3.
- [x] Reorganizar as funções da coleção em nove abas com componentes COGBox, colunas adaptáveis, navegação e textos em português.
- [x] Revisar o desenho compartilhado dos menus em jogo e relinkar quatro executáveis privados, reaproveitando os objetos de entrada e encerramento.
- [x] Iniciar o inventário de recursos e dependências, separar os avisos da coleção e registrar a auditoria dos módulos herdados.
- [x] Conferir capturas, navegação, tela cheia persistida, verificação de mídia 4/4 e encerramento por título. A distinção de builds e fixtures está em TESTS.md.

A montagem privada de revisão está em out/stage4.1/preview. Após preparar a montagem, C: tinha 23.970.140.160 bytes livres. O SHA-256 do marco da ETAPA 3 coincidiu e os cinco clones permanecem limpos. A ETAPA 4.2 aguarda autorização separada.

## ETAPA 3 encerrada em 29/11/2026

- [x] Incorporar o aceite físico informado pelo usuário. Preservar os logs de reconexão e identificar os binários por caminho e tamanho quando registrados.
- [x] Confirmar nos D3D12 corrigidos de 2008–2010 renderização, saída 0 e retorno ao carrossel por automação. Reaproveitar a sessão física aprovada do 2011.
- [x] Fixar o marco privado em `out/stage3/marco-estavel-etapa-3.zip` e verificar cada entrada contra o manifesto SHA-256. A r6, o ZIP e o launcher estável da ETAPA 2 conferiram com os hashes anteriores. Os cinco upstreams continuam limpos nos commits fixados.

A ETAPA 4 aguarda planejamento e autorização separados.

## Histórico da validação física da ETAPA 3

O jogo e o carrossel foram fechados, e os coletores receberam sinal de parada. O 2008 corrigido registrou saída 0 com o DualShock conectado durante o fechamento. Falta repetir somente a sequência integrada de reconectar e fechar nessa build, seguida pelo 2009 e pelo 2010 corrigidos.

**Suspensa a pedido do usuário por limite de utilização.** A reconexão do DualShock 4 passou em jogo nos quatro títulos. O 2011 também saiu com código 0 e está aprovado. Os D3D12 anteriores de 2008–2010 falharam ao fechar. As correções privadas já estão instaladas e o primeiro reteste começou no 2008, sessão `20261129-120955-5380-46188125`. A retomada começa pela leitura desse log e do `result.txt`. A ordem e os comandos estão no BUILD.md.

- [x] Registrar a remoção e a reassociação do DualShock 4 em luta no 2008, 2009 e 2010. O usuário confirmou retorno da entrada nos três títulos.
- [x] Confirmar reconexão e encerramento no 2011. O log reassociou o DualShock 4 ao jogador 1 e a sessão saiu com código 0.
- [ ] Validar o encerramento com os três D3D12 corrigidos. As composições anteriores responderam à reconexão, mas encerraram com `0xc0000005`. A correção privada sincroniza o callback de entrada com a desmontagem do ImGui.
- [ ] Fixar os hashes da composição aprovada e registrar o marco estável.

## Retomada da ETAPA 3 em 29/11/2026

- [ ] Reconexão física nos quatro jogos pelo launcher candidato. Sondagem inicial XInput: 1167 nos quatro slots. O 2010 detectou um controle PS4 por SDL durante a rodada fria, depois registrou a remoção. Aguardando operação física para observar retorno de entrada no mesmo jogador.
- [x] Medir os platôs após pelo menos dois reinícios por título.
  - [x] WWE 2008, 2010 e 2011. Dois reinícios na mesma sessão com retorno à luta e saída 0. Resultados e tamanho das janelas em TESTS.md.
  - [x] WWE 2009. Dois reinícios confirmados e saída 0. Um degrau de 64,7 MiB ocorreu durante luta.
  - [x] Investigar o degrau do 2009 em quatro reinícios. Na Backlash, as últimas três janelas ficaram em 1.382,7 MiB e as seis regiões de 64 MiB conservaram as bases.
- [x] Completar o A/B de cache do 2010 na mesma arena. As duas rodadas em D: terminaram com código 0 e confirmaram Cena × Orton na SummerSlam. O cache de 169 pipelines reduziu compilações na thread de render de 149 para 1. O ensaio frio também completou dois reinícios na mesma sessão e mediu memória privada de 1.484,0 → 1.485,3 → 1.487,5 MiB. A comparação de CPU e quadros tem variação de gameplay e de dispositivo de entrada.
- [x] Fechar a avaliação das otimizações nos cenários medidos. A abertura e integração aprovadas, a igualdade de bytes do readback e o reuso de cache continuam registradas em TESTS.md. As correções desta retomada atingiram o roteamento e o isolamento dos ensaios.
  - [x] Medir a inicialização do launcher em seis pares alternados. Terceiro quadro em 625,5 → 627,5 ms em mediana, dentro da variação observada.
- [ ] Aprovar o marco privado da ETAPA 3 após reconexão física. A montagem candidata abriu com as ISOs em leitura. Os 45 binários conferiram pelo manifesto `out/stage3/candidate-binaries-20261129.csv`, e os avisos e créditos acompanham a montagem.

Na abertura da retomada, C: tinha 30.087.516.160 bytes livres e D: 18.643.234.816 bytes livres. As comparações históricas com a mídia 2009 e 2010 em C: continuam disponíveis como referência.

Após os ensaios instrumentados, C: tinha 28.130.402.304 bytes livres (26,20 GiB) e D: 18.643.234.816 bytes livres (17,36 GiB). Os tamanhos e timestamps de gravação das ISOs 2009 e 2010 em D: conferiram com o manifesto de armazenamento. A r6, o ZIP e o launcher da ETAPA 2 conferiram por SHA-256, e os cinco upstreams permanecem limpos nos commits fixados.

O inventário do candidato reconfirmou SHA-256 idêntico entre os três ports legados para DXC/DXIL e os quatro arquivos VC++. Cada port continua resolvendo seu conjunto local. A estimativa da auditoria de menos de 1 GB permanece registrada para a ETAPA 4.

## Manutenção de armazenamento anterior à retomada

A manutenção de armazenamento foi concluída. As sete montagens e os scripts agora apontam diretamente para as ISOs 2009 e 2010 em D:. Os hashes foram reconfirmados, 14 verificações de mídia passaram e os boots em D: já haviam sido aprovados em cópias privadas. Foram removidas apenas as duas ISOs de C: nesta rodada, liberando 14,60 GiB. O total bruto com os 13 caches zerados e as 324 cópias WWE 2011 da rodada anterior é 22,37 GiB. O marco estável, seus binários, saves, builds e caches úteis permanecem preservados. [Manifestos e evidências](STORAGE_AUDIT.md#consolidação-direta-das-isos-2009-e-2010-concluída).

O projeto ocupa **28.206.411.776 bytes (26,27 GiB)** em clusters NTFS, contando cada objeto uma vez. O tamanho lógico por caminho é 35.192.115.455 bytes (32,78 GiB). Espaço livre medido em C: **32.159.391.744 bytes (29,95 GiB)** e em D: **18.643.234.816 bytes (17,36 GiB)**.

Os resultados anteriores estão em TESTS.md e em `out/stage3/stress-summary.json`. Para novas comparações de entrada e leitura, usar os dois lados do A/B no mesmo volume. Os tempos históricos de 2009 e 2010 ainda registram a mídia em C:.

## Fila e resultados da ETAPA 3

### Fila no ponto de interrupção de 28/11

1. Confirmar a desconexão e a reconexão físicas nos quatro jogos e o slot recuperado. Iniciar pela raiz com `powershell.exe -NoProfile -ExecutionPolicy Bypass -File ./out/stage3/open-stage3-candidate.ps1 -Readback2008`. A fixture virtual do launcher já passou. Os quatro slots XInput estavam desconectados na última sondagem.
2. Completar os ciclos na mesma sessão e comparar platôs nas mesmas cenas. No 2008, investigar o platô mais alto após reiniciar. No 2009, desativar o modal de dicas de gameplay para observar a luta continuamente. No 2010, o retorno à arena já foi comprovado uma vez. No 2011, percorrer as transições com um jogador no slot 1 para poder pausar. A tentativa com dois CPUs chegou ao fim e ao replay em `out/stage3/2011-match-20261128-220429`, com código 0, sem segundo carregamento. Siga os comandos em `out/stage3/VALIDACAO.md`.
3. Completar as comparações pareadas ainda abertas, em particular a mesma arena do 2010. Na ausência de um ganho demonstrado em outro cenário, manter a configuração original. A comparação por título já está em `TESTS.md` e os dados dos quatro ensaios prolongados estão em `out/stage3/stress-summary.json`.

Na retomada, nenhum compilador ou jogo da rodada anterior estava ativo. C: registrou 6.419.554.304 bytes livres antes das novas operações. A base da ETAPA 2 e os caches reutilizáveis permanecem preservados. Ao final desta rodada, C: estava com 5.530.329.088 bytes livres (5,15 GiB). Nenhum jogo, compilador ou ensaio ficou em execução. Os builds intermediários, os objetos e os caches foram mantidos sob `out/`.


- [x] Verificar a retomada. Nenhum jogo ou compilador ficou ativo. O lote inicial concluiu três inicializações. O 2008 falhou por falta da ISO no caminho registrado e passou isoladamente com a ISO original em leitura.
- [x] Preservar a referência extraída da ETAPA 2 em `out/stage3/baseline` e registrar as métricas em `measure-baseline-20261128-163541` e `measure-baseline-20261128-163746`.
- [x] Medir a atualização de capas ao recuperar o foco e preparar candidato isolado. Mediana de 18,707 ms para 0,661 ms em 80 chamadas com o mesmo acervo, p95 de 21,755 ms para 1,003 ms. O candidato também aguarda o encerramento do processo com um handle sinalizável.
- [x] Comparar o retorno da biblioteca por título com fixture. Medir cache D3D12 frio e quente no boot e na arena do 2011. A compilação de PSO nos primeiros 20 s após a seleção passou de 953 para 141 ms no ensaio pareado.
- [x] Reduzir a alocação de `sdk2009-build` e `sdk2010-build` em 405.903.608 bytes com compactação NTFS reversível. Os 4.416 arquivos conservaram SHA-256 e timestamps. Mais 303.003.604 bytes foram liberados em 1.218 arquivos nas pastas de diagnóstico de 2009 e 2010. O total é 708.907.212 bytes em 5.634 arquivos, com verificação integral de conteúdo e timestamps.
- [x] Validar abertura e retorno dos quatro jogos reais no launcher candidato.
- [x] Compilar e vincular somente o objeto de readback D3D12 do 2008, verificar 1.944 casos sintéticos e validar o motor candidato em arena, no reinício da partida e no retorno à biblioteca.
- [ ] Concluir a comparação de partidas equivalentes. O cache do 2009 reduziu as compilações na thread de render de 128 para 0. Os quatro jogos chegaram à arena em ensaios roteirizados. Concluídas as rodadas de cache. O 2008 registrou 9 → 2 compilações na thread de render e o 2010 registrou 13 → 3 com arenas diferentes. A sequência estendida terminou nos quatro títulos com código 0. Consulte `out/stage3/stress-<ano>.log` e `stress-summary.json`. A reconexão física continua aberta.
- [ ] Confirmar desconexão e reconexão física. A fixture virtual do launcher passou. A sondagem não encontrou controle nos quatro slots XInput.
- [ ] Consolidar comparações por título e localizar gargalos restantes antes de encerrar.

A ETAPA 4 permanece aguardando autorização.

## ETAPA 2 encerrada

- [x] O usuário aprovou os controles físicos, os menus COGBox dos quatro jogos, os saves restaurados e o retorno à biblioteca na montagem experimental.
- [x] A busca automática e o botão **BAIXAR CAPAS** usam o Title ID do catálogo e o x360db. Os testes sintéticos conferiram as quatro correspondências por SHA-256, o uso offline e a preservação da capa diante de uma resposta inválida.
- [x] O usuário confirmou o download automático real das capas e aprovou todos os testes manuais da ETAPA 2.
- O DLSS do WWE 2011 é uma pendência opcional de compatibilidade para uma GPU RTX com o SDK correspondente. A GTX 1060 do usuário não suporta o recurso.

A montagem aprovada foi preservada no local. O snapshot privado `out/stage2-cogbox/marco-estavel-etapa-2.zip` preserva binários e runtimes com manifesto de SHA-256. A r6 continua como marco da ETAPA 1. Os refinamentos de layout e da organização das configurações ficam na ETAPA 4.

## Registro do build nativo do WWE 2011

- [x] Conferir o Plume local no commit `d72379344dacd3dbf9f810f92ddc87e6de1845b1` e os quatro submódulos contra os gitlinks do mesmo commit.
- [x] Preparar uma árvore de build privada com o patch upstream. Reutilizar o SDK ReXGlue instalado, o cache CMake, o codegen e os objetos do guest.
- [x] Validar a abertura do menu COGBox pela rota My WWE → Options → Graphics no renderer nativo D3D12. Ativar o binário e o runtime na montagem experimental após guardar os arquivos oficiais. O menu abriu as configurações nativas, persistiu a alteração de VSync no TOML privado e retornou ao jogo. A checagem de mídia e o fluxo de abertura pelo launcher retornaram 0. O teste leu o save restaurado do 2011.
- [x] O usuário confirmou a leitura dos saves restaurados, o controle físico e o download de capas na montagem final.
- Compatibilidade opcional em hardware RTX. O build nativo permite omitir o SDK NVIDIA 310.9.16, ausente na máquina. A origem oficial foi localizada e a conexão pelo proxy do ambiente falhou. O executável original fica preservado.

O link do executável nativo terminou com sucesso. O log de build está em `out/stage2-cogbox/build-port2011-native.log`. A validação manual e o encerramento da ETAPA 2 estão registrados em TESTS.md e no início deste documento. 

Após encerrar os testes e compactar em NTFS os diretórios privados de compilação e verificação do 2011 e o backup de binários oficiais, C: ficou com 21.493.616.640 bytes livres (20,02 GiB). A variação líquida medida foi de 318.439.424 bytes. A conferência preservou SHA-256 e timestamps dos binários amostrados. A compactação não excluiu arquivos nem percorreu junções.

## Limpeza concluída e retomada da ETAPA 2

A segunda limpeza descartou os 330 arquivos autorizados após validar as oito junções do 2011. Ambos os ports privados iniciaram com renderer nativo e encerraram com código 0 antes do descarte. Os 324 arquivos compartilhados mantiveram seus SHA-256 e recusaram abertura para gravação nos dois caminhos após receber o atributo somente leitura. Os dois PACs que o port modifica ao iniciar permanecem locais. O laboratório de atualização foi preservado integralmente. A r6 manteve seu SHA-256.

Os logs e os atributos anteriores estão em `out/storage-2011-verification-7a931604cc2445878b94d47c4b47016d`. A limpeza deixou 21.995.159.552 bytes livres em C: (20,49 GiB). O espaço foi observado novamente acima de 20 GiB com os ensaios encerrados. A etapa foi retomada a partir da integração do 2011.

O 2011 diagnóstico vinculou após isolar os recursos indisponíveis no modo emulado `SVR2011_D3D_TRACE`. A compilação reutilizou os objetos do guest e o SDK instalado. A compilação nativa permanece pendente do Plume `d72379344dacd3dbf9f810f92ddc87e6de1845b1`. A nova tentativa de acesso está em `out/stage2-cogbox/plume-resume-access.log` e terminou com falha de conexão ao proxy. O build emulado permanece separado da montagem manual.

Ponto de retomada: o teste diagnóstico do menu 2011 confirmou por captura a transição para as configurações nativas do port, usando teclas roteirizadas e saída 0. Consulte `TESTS.md`. Com o Plume fixado disponível, use os fontes privados, o SDK e o codegen já preparados para vincular a variante nativa, validar a entrada por **My WWE → Options → Graphics** e só então atualizar a montagem manual.

## Limpeza de armazenamento — aguardando autorização adicional

Os 249 arquivos do primeiro manifesto foram excluídos após autorização. A conferência encontrou zero remanescentes e aproximadamente 15,93 GiB livres em C:. A r6 manteve o SHA-256 registrado.

A segunda proposta, `out/storage-audit-additional-proposal.tsv`, lista 324 arquivos de mídia idênticos na cópia histórica do 2011 e seis caches de testes integralmente zerados. A projeção é de aproximadamente 21,71 GiB livres após as duas operações. As pastas de mídia compartilháveis têm inventários e hashes idênticos. As mídias que o port altera ao iniciar permanecem locais. A receita de montagem já aponta para a instalação privada validada por ISO. As montagens existentes passaram em `--check 2011`.

O laboratório está em `rolled-back`. Os 38 arquivos do snapshot anterior têm os mesmos hashes dos arquivos instalados no laboratório. Quatro executáveis no snapshot posterior diferem do estado anterior e são úteis para reproduzir o ensaio. A proposta atual preserva o laboratório inteiro. A ETAPA 2 permanece suspensa.

## Suspensão da ETAPA 2 — auditoria de armazenamento

O desenvolvimento foi suspenso a pedido do usuário. A auditoria encontrou a última compilação diagnóstica do 2011 encerrada com erro de link no caminho `SVR2011_D3D_TRACE`, com símbolos ausentes de `svr2011::native` e hooks do port. Os objetos e caches permanecem disponíveis. O build nativo ainda depende do Plume fixado. Nenhuma compilação ficou ativa durante o inventário.

A montagem `out/stage2-cogbox/manual-20261128-102040` passou em `--check` 4/4. As variantes nativas de 2009/2010 estão registradas e receberam a declaração v2 da coleção. O menu de 2009 foi capturado no build emulado D3D12 e o de 2010 no nativo D3D12. CTest passou 3/3 e a fixture `validation-26f85e60ab26431598b4558f0d2528cf` confirmou o reinício sintético por título em 2008–2010. O reinício em jogo e a leitura visual dos saves continuam pendentes.

O workspace ocupa aproximadamente 49,65 GiB alocados e C: tem 14,64 GiB livres no fechamento do inventário. A proposta conservadora lista 249 arquivos e aproximadamente 1,30 GiB recuperáveis em `out/storage-audit-cleanup-proposal.tsv`. O inventário em `out/storage-audit-inventory.tsv` não percorre junções. Os hashes comparativos estão em `out/storage-audit-checksums.json`. A r6 manteve o SHA-256 documentado e os cinco clones estão limpos. A ETAPA 2 e qualquer exclusão aguardam a conclusão da limpeza autorizada.

## Retomada de 2026-11-28 — ETAPA 2

A ETAPA 1 está oficialmente encerrada. O usuário relatou funcionamento aparente da montagem anterior. As evidências de funcionalidades individuais estão em `TESTS.md`.

- [x] Recuperar caches, codegens de 2009 e 2010 e as variantes 2008. Havia cerca de 7,3 GiB livres antes dos builds. A correção de `HAVE_LIBM` permitiu instalar os dois SDKs e iniciar os diagnósticos.
- [x] Implementar download automático por título com fontes HTTPS configuradas, cache local, preferência pela capa importada e fallback. Aplicar o símbolo do ringue no carrossel e no ícone do executável Windows.
- [x] Preparar `out/stage2-cogbox/manual-20261128-102040` com o perfil `restaurado` e checagem de mídia 4/4. A montagem usa o menu COGBox de 2008 nas duas variantes e os ports anteriores para 2009–2011.
- [x] Vincular os builds diagnósticos 2009/2010 com seus SDKs. O 2009 exigiu corrigir o caminho do cabeçalho usado pelo ajuste nativo de legendas no build emulado.
- [x] Capturar shaders privados por título com os builds diagnósticos. Foram 497 no 2009 e 434 no 2010. As sessões de captura terminaram com código 0.
- [x] Vincular e iniciar as duplas nativas de 2009/2010. Vulkan e D3D12 saíram com 0 e sem misses de shaders na janela observada. As quatro variantes estão cadastradas na montagem manual, que passou em `--check` 4/4.
- [ ] Vincular e executar o menu do 2011. O codegen privado terminou com 403 arquivos. O adaptador usa a página gráfica nativa como entrada e preserva o acesso às opções do port. O proxy bloqueou a obtenção do commit fixado de Plume.
- [x] Validar o encaminhamento e a instalação real do 2011. O launcher retomou a extração em `out/stage2-cogbox/real-2011-install-preflight`, saiu com código 0 e registrou o destino instalado. O XEX coincide com a ISO de origem.
- [x] Capturar retorno ao carrossel 4/4 a partir de **Jogar** com clique ImGui simulado e fechamento da janela. O ensaio usa o 2008 experimental Vulkan e os executáveis originais de 2009–2011.
- [ ] Validar download HTTPS, navegação física, atalho de tela cheia e leitura visual dos saves restaurados. A fixture de download autorizada não formou cache, e a verificação HTTPS independente retornou erro de credenciais TLS.

### Ponto de retomada desta rodada

1. Os builds Vulkan e D3D12 de 2009/2010 estão em `port<ano>-native-vulkan` e `port<ano>-native-d3d12`. Reaproveite os caches `port<ano>-diagnostic` e os shaders já convertidos. Consulte `validate-port<ano>-native-<api>.log` para as provas de inicialização.
2. A montagem manual usa `ports/2009-cogbox` e `ports/2010-cogbox`, com `collection-menu-v2` em cada diretório. As cópias anteriores continuam disponíveis. A fixture confirmou reinício e persistência em 2008–2010. Falta exercitar esses comandos na interface nativa com os dispositivos do usuário.
3. O SDK do 2011 está instalado em `sdk2011`. O teste auxiliar sem Plume usa `build-port2011-diagnostic.cmd` e `build-port2011-diagnostic.log`. O build Windows completo continua condicionado ao Plume indicado em `BUILD.md`.
4. Abra a montagem manual com o perfil `restaurado` para a validação física e a conferência dos saves 2008–2010. Os quatro slots XInput retornaram 1167 nesta rodada. Preserve o roteiro e as capturas em `out/stage2-cogbox`.

## Integração Windows x64

- Cinco clones disponíveis em `upstream/`. Os commits e a auditoria técnica estão em `ANALYSIS.md`.
- Launcher central em C++ compilado em Windows x64. Reaproveita utilitários do COGBox e seu leitor de mídia Xbox 360, inclui navegação XInput, configuração por título, logs de sessão e supervisão de processos descendentes. O 2011 conserva o instalador e o layout nativos.
- As quatro instalações fornecidas foram abertas para leitura. A montagem de trabalho em `out/Collection-local` usa cópias para preservar as instalações originais durante o uso e os testes. O ZIP público continua distribuindo somente o launcher.
- Releases oficiais consultadas via API do GitHub para comparação. 2008 v2.2.1, 2009 v3.0, 2010 v2.2.1 e 2011 v2.2.6. O pacote público contém o launcher e seus avisos. A montagem dos ports acontece localmente.
- Pacote do launcher gerado em `out/Collection-Windows-x64.zip`. Os testes automatizados de sessão, associação de instalações, mídia e empacotamento passaram. Nenhum binário dos quatro ports foi baixado ou compilado.
- Versões locais identificadas como 2008 v2.2.1, 2009 v3.0, 2010 v2.2.1 e 2011 v2.2.6. Os binários e plugins foram mantidos por título.
- Cópia de trabalho disponível em `out/Collection-local`. O inventário local confirma os hashes de 39 arquivos PE. O launcher atualizado grava os argumentos, o log nativo do jogo e o código de saída na pasta da sessão. O ZIP público atualizado fica em `out/Collection-Windows-x64-session-logs.zip`.
- Os quatro ports chegaram à tela de título e encerraram com código 0 sob supervisão. O retorno visual do launcher foi confirmado com o 2008. A matriz em `TESTS.md` indica a cobertura alcançada e o que ainda depende de exercício em jogo.

## Retomada da validação funcional

- Corrigido o destino do atalho DLC do SvR 2011 na coleção. O port original permanece intacto.
- A receita `packaging/stage-installed.ps1` reconstrói uma montagem privada sem sobrescrever a cópia existente. Aprovação com quatro árvores sintéticas e verificação das mídias.
- Sinal de áudio WASAPI medido nos quatro processos. O 2010 também tem evidência de treino 3D, entrada de movimento, menu principal e reabertura do save.
- A cobertura de DLC externo depende de amostras válidas para 2009, 2010 e 2011. A de mods reais no 2009 depende de um mod compatível. No 2011 estão comprovadas a integridade dos 47 pacotes fornecidos e a carga de três arenas habilitadas.
- Build do launcher e testes automatizados passaram após o ajuste do DLC. Pacote público da retomada em `out/Collection-Windows-x64-r3.zip`.
- O retorno visual do launcher foi confirmado nos quatro jogos. A rodada anterior do 2010 chegou ao submenu Normal Match e o treino respondeu ao teclado.
- O 2009 iniciou pelo segundo binário com Vulkan e detectou a pasta de mod sintética. Após a rodada, a seleção anterior de backend foi restaurada e a fixture foi retirada da pasta de mods.
- Confirmada a leitura de configuração gráfica nos quatro ports. Os originais continuaram somente leitura e os 39 binários e DLLs mantiveram os hashes do inventário. Os clones ficaram limpos.

## Consolidação funcional

- O usuário confirmou partidas completas, controles físicos, salvamento e carregamento e inicialização pela coleção nos quatro títulos. No SvR 2011, confirmou também o DualShock 4 via Bluetooth com SDL. As evidências anteriores de automação foram mantidas em `TESTS.md`.
- O launcher grava título selecionado, associação, mídia, backend por título e data da última sessão no INI. Gravações simultâneas recarregam o arquivo sob trava antes da substituição.
- Os menus dos botões existentes oferecem backup de saves, exportação local da última sessão encerrada e adição de DLC STFS para 2009, 2010 e 2011. A instalação final do DLC continua a cargo de cada port.
- A comparação de escopo com o COGBox está em `ANALYSIS.md`. Amostras externas de DLC e mod permanecem condicionais. A reformulação visual aguarda autorização.
- Build Release x64, CTest 3/3 e testes de empacotamento e operações locais aprovados. O pacote público da sessão é `out/Collection-Windows-x64-r4.zip`.
- A montagem privada usa o launcher r4. O executável anterior ficou em `out/Collection-local/Collection-r3.exe`. O INI manteve o mesmo SHA-256 e a verificação de mídia do launcher atualizado passou nos quatro ports.

## Consolidação r5

- Perfis do launcher têm dados isolados por título, importação de árvores nativas e restauração transacional de ZIP. O perfil pode compartilhar binds de teclado explícitos do ReXGlue.
- Diagnóstico ganhou dados do sistema, duração e coleta do relatório nativo do 2011 após saída anormal. A exportação do minidump é explícita.
- Games on Demand usa a extração do COGBox para um diretório novo, com verificação de título e revisão.
- O atualizador offline verifica o ZIP, troca o launcher com rollback e pode encaminhar a release do 2011 ao updater nativo. Os limites da atualização agregada, da identidade online e do remapeamento entre ports estão na seção 11 de `ANALYSIS.md`.
- Build Release x64 e CTest 3/3 aprovados. O ZIP público é `out/Collection-Windows-x64-r5.zip`. A atualização offline instalou o launcher na montagem privada, guardou a r4 em `Collection.previous.exe` e preservou o INI e os 39 binários dos ports.

## Etapa 1 — r6

- Atualizador offline dos quatro ports com diário, preflight, rollback e recuperação. Exercitado com fixtures e com os quatro ZIPs oficiais, em montagens isoladas. O launcher registra fase e identificação da sessão no diagnóstico.
- Em cópia privada, 2009, 2010 e 2011 concluíram ida e volta de saves reais por ZIP com hashes iguais. O 2011 abriu o save restaurado segundo o log nativo e apontou para caminhos distintos nos perfis. A confirmação de carregamento em jogo de 2008–2010 continua pendente.
- Layout físico por slot no 2011 ficou efetivo no port real. Identidade de dispositivo, reconexão e suporte equivalente nos outros três continuam pendentes.
- Piloto de menu restrito ao 2008, com protocolo comprovado por fixture. Build nativo bloqueado pela ausência dos arquivos gerados e do SDK fixado, cujo acesso falhou no proxy. Nenhum port de produção foi alterado.
- A distribuição r6 é `out/Collection-Windows-x64-r6.zip`. A r5 permanece na montagem `out/Collection-local`. A Etapa 1 continua aberta e a Etapa 2 aguarda conclusão e autorização.

### Retomada do piloto 2008

- SDK, commit e dependências do piloto identificados. XEX extraído da ISO privada para a cópia experimental, pronto como entrada do codegen.
- A autorização ampliada para acesso ao SDK foi rejeitada pela política automática. SDK com submódulos, LLVM e arquivos de codegen seguem pendentes. Consultar a seção 13.1 de `ANALYSIS.md`.
- Conferidos também os cabeçalhos dos saves restaurados de 2009, 2010 e 2011. A r6 continua sendo a versão estável publicada enquanto o piloto aguarda build e validação.

### Dependências e piloto 2008

- A execução autorizada obteve o SDK e os submódulos, Plume e reblue-XenosRecomp nos commits fixados. O ambiente de build usa Clang 22.1.8 por exigência da STL instalada.
- SDK, codegen e build experimental concluídos. A prova do menu no executável real alterou o backend para D3D12, encerrou normalmente e persistiu a seleção no launcher r6 da pasta de validação.
- A prova usa o renderer emulado de diagnóstico e entrada roteirizada no menu. O renderer nativo de distribuição e a interação com controle físico ficam fora desta prova. A r6 pública e as etapas do roteiro permanecem preservadas.

### Renderer nativo do piloto 2008

- Captura privada de 449 shaders convertida para cache DXIL e SPIR-V. Builds Release Vulkan e D3D12 compilados em diretórios distintos, reaproveitando o SDK e o codegen.
- Menu integrado aprovado no executável real das duas variantes, com entrada roteirizada e persistência pelo launcher r6. Ambas permaneceram abertas durante 15 segundos após a mudança e encerraram com código zero. Os logs registraram zero misses no cache de shaders durante as provas.
- Ponto de retomada em `BUILD.md`. Restam verificação com entrada física, cobertura de partidas do cache e comparação de desempenho em condições equivalentes com a r6. Os builds e os dados gerados ficam na cópia privada. Nenhum outro port ou etapa visual foi iniciado.

### Retomada técnica de 2026-11-27

- Builds nativos existentes do 2008 conferidos por SHA-256: Vulkan C857EA5334BF81AEC129AA091E74715680FA5C37D811709F6147FD232371544B; D3D12 91EE42D5A556070011BC66A7C5E8527DB724DC896EED0B9A7A266E80747C7257. O build incremental foi interrompido durante a verificação de globs do CMake/Ninja, antes de recompilar; nenhum executável foi substituído.
- Menu integrado do piloto observado por 60 s em cada API. Vulkan e D3D12 iniciaram, encaminharam a mudança de configuração ao launcher r6, mantiveram zero misses de shaders e terminaram com código 0. O log ficou em 60 presents/s após a janela inicial.
- Comparação isolada com a build r6 do 2008, mesmo hardware e D3D12, também registrou 60 presents/s depois da inicialização. A medição é somente do menu e não caracteriza desempenho em partida nem tempo de quadro.
- 2009 e 2010 foram iniciados com os dados restaurados do perfil lógico roundtrip, nos caminhos profiles/roundtrip-player/{2009,2010}/userdata. Ambos terminaram com código 0 e os saves mantiveram seus hashes. Isso confirma encaminhamento e preservação; a leitura visual do progresso salvo ainda não ficou demonstrada.
- 2009 e 2010 já têm SettingsMenuDialog no código fixado e o teste histórico abriu os menus por F1. O 2011 conserva as opções no menu nativo do jogo e no launcher. Não foi duplicada uma camada overlay no 2011.
- Não havia controle XInput conectado durante a sessão (slots 0–3 retornaram ERROR_DEVICE_NOT_CONNECTED). A validação física do piloto, a partida completa com o cache nativo e o carregamento visual dos saves 2009/2010 permanecem pendentes. O censo de shaders do 2008 continua em 449; o ensaio automatizado ficou na seleção inicial de armazenamento e não cobriu partidas.
- A r6 permanece estável e sem alteração: SHA-256 do pacote out/Collection-Windows-x64-r6.zip = 6A06BC18B6FD6126DBB9E67511CD601437A63C1F6D94F0E9EF44177511892BA0. Os cinco clones upstream continuam limpos. Nenhuma instalação original foi usada para gravação.
- A Etapa 1 segue aberta. Não foi publicada r7 nem alterado o código dos outros ports: 2009/2010 já têm menu integrado e 2011 conserva o menu nativo. A Etapa 2 continua condicionada à conclusão da Etapa 1 e autorização expressa. As quatro etapas oficiais de ROADMAP.md foram preservadas.

### Verificação estendida do D3D12 — 2026-11-27

- A build nativa experimental D3D12 foi observada por 150 s: saída 0, sem DEVICE_REMOVED e sem shader cache misses. O r6 foi comparado após o mesmo evento de driver por mais 150 s: também saída 0 e sem DEVICE_REMOVED.
- A taxa de presents no menu variou de 49.2 a 59.9 no piloto (média 56.9; 14 intervalos) e 54.2 a 60.0 na r6 (média 58.11; 14 intervalos). Diferença de cerca de 2%; a amostra curta, a variação do menu e a ausência de tempos de quadro não permitem atribuir a diferença ao port.
- O evento DEVICE_REMOVED ocorreu apenas no build diagnóstico de censo, que tem SVR_NATIVE_RENDERER=OFF. O Windows registrou nvlddmkm evento 153 ao mesmo tempo e o processo saiu com 3221226505. O log marcou is_responsible=false. Esse teste não produziu shaders adicionais nem comprovou uma partida; o renderer nativo não apresentou a mesma falha nos 150 s seguintes.

### Observação estendida Vulkan — 2026-11-27

O menu experimental Vulkan permaneceu aberto por 150 s, terminou com código 0, sem DEVICE_REMOVED e sem shader cache misses. Foram 14 intervalos: média 57.4 presents/s, mínimo 44.4 e máximo 60.0. A r6 Vulkan também permaneceu 150 s, saída 0 e sem remoção de dispositivo; média 58.73, mínimo 56.2 e máximo 60.0. A diferença média é cerca de 2.3%, com um intervalo atípico de 44.4 no piloto. Como no D3D12, a evidência é somente de menu e não inclui frametimes; acompanhar em cena idêntica de gameplay antes de atribuir regressão.

### Ponto seguro de retomada — 2026-11-27 (fechamento da sessão)

- O teste adicional de 2009 executou 45 s na cópia privada `profiles/roundtrip-test-player/2009/userdata`, com 20 entradas roteirizadas e saída 0. O log confirma a entrada e a inicialização do renderizador, mas não comprova visualmente nem por telemetria nativa que o progresso restaurado foi carregado. O hash do save original/restaurado permanece a evidência válida de integridade; não classificar a leitura do save como validada.
- A tentativa anterior de censo do 2008 prosseguiu até a tela de carregamento, sem evidência de partida completa. O renderer nativo Vulkan e D3D12 segue compilado e a estabilidade por 150 s em menu foi confirmada; desempenho em gameplay e cache completo de partida não foram medidos.
- Nenhum controle XInput estava conectado (slots 0–3: erro 1167). A validação física no build experimental 2008 não pode ser concluída neste ambiente sem dispositivo conectado. As confirmações manuais anteriores dos quatro ports estáveis continuam válidas, mas não substituem o piloto recompilado.
- r6 permanece a última distribuição estável: `out/Collection-Windows-x64-r6.zip`, SHA-256 `6A06BC18B6FD6126DBB9E67511CD601437A63C1F6D94F0E9EF44177511892BA0`. Os cinco clones upstream seguem limpos. Nenhum binário publicado, instalação original ou checkout upstream foi alterado.
- Não publicar r7 nem declarar concluída a Etapa 1: faltam teste físico do menu 2008, gameplay comparável/estabilidade do renderer nativo em partida e evidência de leitura em jogo dos saves restaurados 2008–2010. Próxima sessão deve retomar a partir das builds nativas já compiladas e dos dados isolados em `out/stage1-menu-2008` e `out/stage1-profile-validation`, sem refazer observações de menu já registradas.

### Preparação para validação manual — piloto WWE 2008 (Vulkan)

- Preparada, sem iniciar o jogo e sem recompilar, a instalação isolada `out/stage1-manual-2008`. Use `WWE 2008 Experimental (Vulkan).lnk`, alvo `Collection.exe` com `--launch-experimental-menu 2008`, para o launcher criar a sessão de integração. O binário do port é `ports/2008/svr2008.exe`, renderer Vulkan nativo já compilado.
- `Collection.ini` associa somente o port experimental e a mídia privada de 2008. Perfil novo e vazio: `profiles/manual-pilot/2008/userdata`; logs: `logs/2008`. A r6 baseline continua na árvore separada `out/stage1-menu-2008/r6-baseline` para comparação; não altere a distribuição estável.
- Roteiro de controles físicos, menu, partida completa, comparação indicativa de desempenho com r6 e save/reabertura: `out/stage1-manual-2008/TESTE-MANUAL.md`. O menu precisa ser iniciado pelo atalho/comando da sessão para entregar mudanças ao launcher. Nenhuma dessas validações manuais foi executada nesta preparação; aguardando relato do usuário.
- A instalação contém cópias locais dos artefatos do piloto, runtime e avisos/licenças; a ISO é referenciada na cópia privada existente, sem duplicar 7,8 GB. Nenhuma mídia original ou instalação de origem foi alterada. O pacote r6 não foi modificado.

### Validação manual do piloto 2008 Vulkan

O usuário informou que o roteiro da instalação experimental isolada passou integralmente, incluindo controle físico, menu, partida completa, desempenho observado e gravação com reabertura. Não foram fornecidos números de FPS nem detalhes de dispositivo. A confirmação de gravação e reabertura neste perfil não comprova importação/restauração por ZIP. O piloto permanece como referência, sem expansão aos outros ports.
Revisão de escopo e transferências propostas em ANALYSIS.md, seção 14.

## Etapa 2 — primeira adaptação em cópia isolada

A Etapa 1 foi encerrada com a r6 como base funcional estável. A cópia de desenvolvimento em `out/stage2-cogbox` foi extraída do commit COGBox `43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`, com as licenças e os fontes de suporte exigidos pelo build original. O catálogo em `Gears2-Native/cogbox/src/games.cpp` usa os quatro títulos WWE em ordem, Title IDs e nomes de executáveis da coleção. A cópia ainda contém rotas e textos do COGBox que precisam ser adaptados antes de qualquer uso. Nenhuma compilação ou validação da nova interface foi executada.

Próxima integração: ligar seleção e sessão do carrossel ao backend da r6, substituir as rotas ativas de instalação, perfil, configuração e atualização específicas de Gears, e portar capas e textos. Validar a interface SDL3/ImGui antes de habilitar o menu próprio em jogo. O piloto 2008 permanece como referência para o contrato de sessão.

## Etapa 2 — carrossel e primeira integração de sessão

Na cópia isolada, o carrossel e a navegação continuam no fonte original do COGBox. A consulta de disponibilidade lê o Collection.ini vizinho e exige o executável e a mídia cadastrada. Jogar delega a sessão ao Collection.exe r6 da mesma pasta, com o ano selecionado. O COGBox recolhe o status e restaura sua janela ao sair. A interface usa pt-BR por padrão e capas de fallback tipográficas dos quatro SvR. O download de capas Gears saiu do carrossel e a checagem automática de releases COGBox foi desabilitada no startup.

Build Windows pelo CMake local em out/stage2-cogbox/Gears2-Native/cogbox/CMakeLists.txt, com SDL3_SDK apontando para out/stage1-menu-2008/sdk. Log em out/stage2-cogbox/build-release.log. As rotas de configuração, instalação, DLC, perfis, saves e atualização ainda exigem adaptação. A cópia é de desenvolvimento e não é uma montagem de uso.

O cadastro de mídia por arrastar e soltar passou a usar o validador da r6 para o título selecionado. O download manual do carrossel continua disponível pelo fluxo original de x360db, agora com os Title IDs WWE e sem o fallback de imagens Gears. Ambos aguardam validação em execução.


O primeiro link falhou com LNK1136 em fabricator_ui.obj depois de uma sobreposição de compilações. A consulta CIM usada para serializar as duas execuções recebeu acesso negado. O build concorrente foi interrompido e a recuperação foi iniciada com cmake --build out/stage2-cogbox/build --config Release --clean-first --parallel 4. Consulte out/stage2-cogbox/build-recovery.log antes de iniciar outro build. Backup de saves e exportação de diagnóstico também foram ligados ao backend r6 pela página de configurações. As rotas aguardam validação.


O rebuild limpo concluiu o link de out/stage2-cogbox/build/Release/WWECollection.exe e colocou Collection.exe e o diretório lang ao lado dele. A aprovação do build não substitui a validação do launcher nem da integração dos quatro jogos.


A integração inicial já inclui cadastro de mídia por título, lançamento e retorno, backup de saves e exportação de diagnóstico. O renderer SDL do pacote do piloto bloqueou a validação da interface. Foi iniciado um build separado do SDL a partir do fonte local com renderização habilitada. Próximo ponto de retomada: conferir build-sdl-render.log e obter uma captura do carrossel antes de validar as rotas r6. As páginas específicas de Gears ainda precisam ser substituídas.


### Abertura do carrossel com SDL3 corrigido

O build Release com SDL_RENDER habilitado vinculou o launcher. A execução oculta do modo de captura original do COGBox gravou out/stage2-cogbox/build/Release/library-sdl-render.bmp após 60 quadros e encerrou com código 0. Isso valida a abertura e desenho da interface, sem validar controles, jogos ou ações de gerenciamento.

Após a captura, foram adicionados botões para associar uma cópia privada do port, cadastrar ISO e importar DLC STFS para 2009–2011 pelo backend r6. As configurações podem ser abertas mesmo quando falta o port. O build incremental dessa alteração está em out/stage2-cogbox/build-management.log. Os menus próprios em jogo, a gestão de perfis e a restauração ainda estão pendentes.


A inspeção da captura mostrou que o filtro original do COGBox escondia jogos ainda não cadastrados e deixava a biblioteca vazia. O fonte passou a listar os quatro títulos mesmo quando faltam port ou mídia, permitindo abrir a página de cadastro. O cabeçalho do carrossel passou a usar WWE SVR COLLECTION e a engrenagem foi removida do cabeçalho. Essas mudanças aguardam nova captura.


O incremental de gerenciamento concluiu o link. Uma revisão posterior adicionou seleção de perfil e restauração de backup ZIP pela r6 e iniciou outro build incremental seguido de captura do catálogo WWE. Consulte out/stage2-cogbox/build-catalog-profiles.log. Os fluxos de perfil, restauração e DLC ainda precisam de exercício em cópia privada.


O Release incremental concluiu. As capturas com 2008 e 2010 centralizados comprovam os quatro títulos no carrossel. A ligação de API gráfica e importação de controles foi compilada. Sessões sintéticas chegaram ao backend em 2008–2010; a fixture de 2011 ainda precisa satisfazer a checagem de mídia. Continuam pendentes os exercícios de gerenciamento em execução, o atualizador na interface, a adaptação das páginas restantes e o menu integrado em jogo.


### Fila de execução da Etapa 2

- [x] Compilar SDL3 com renderização e confirmar abertura do carrossel com os quatro títulos.
- [ ] Validar gerenciamento em cópia isolada: mídia, DLC, perfis, saves, gráficos, controles e diagnóstico.
- [ ] Integrar atualização, recuperação e rollback ao launcher adaptado.
- [ ] Substituir rotas e textos de Gears ainda acessíveis e validar capas, teclado, mouse, controle, tela cheia e arrastar e soltar.
- [ ] Validar o lançamento, retorno e os saves restaurados por título, incluindo o fluxo próprio de instalação do 2011.
- [ ] Adaptar e validar o menu próprio do COGBox em jogo após a integração do launcher.
- [ ] Conferir os critérios de saída do ROADMAP antes de encerrar a etapa.

### Atualização e instalação do 2011 pela interface

A aba de gerenciamento passou a encaminhar instalação de ISO do 2011 ao backend r6. O painel de atualização oferece plano JSON, recuperação e rollback, com confirmação para a reversão. O pós-build coloca o Update-Ports.ps1 original da r6 junto do executável. A ação aponta para a montagem privada vizinha e usa a política normal de execução do PowerShell. A chamada direta de recuperação na fixture isolada foi recusada porque a execução de scripts está desabilitada, antes de criar o diário. Isso não bloqueia as outras validações da interface.


O painel de gerenciamento preserva a página e o rodapé do COGBox e usa os comandos da coleção. Os controles específicos de Gears saíram das abas acessíveis por essa página. O Release compilou e o modo de captura abriu a página de gerenciamento do 2011. Para o atualizador, a recuperação direta da fixture passou com código 0 ao fornecer a pasta explicitamente e usar RemoteSigned somente no processo filho. A interface foi ajustada para essa invocação. O build correspondente está em build-updater-policy.log. Permanecem pendentes o fluxo interativo de atualização, a instalação real do 2011 e os demais itens da fila.


### Retomada da Etapa 2

A Etapa 1 está encerrada. A r6 continua estável e a adaptação usa `out/stage2-cogbox`.

- [x] Carrossel SDL3 e Dear ImGui com a identidade da coleção, localização pt-BR e quatro capas de fallback.
- [x] Backend privado integrado à CLI da interface. A fixture cobre cadastro, quatro sessões, instalação sintética do 2011, restauração de saves, diagnóstico e reinício do 2008 por capacidade.
- [x] Identificação de mídia pelo Title ID ao soltar, importação local de capa e recuperação de atualização pelo botão com entrada simulada. O atualizador da coleção também passou em ensaio isolado de aplicação, rollback e recuperação do lote 4/4.
- [ ] Validar o download com uma URL autorizada, navegação com controle físico, F11 em desktop interativo e os diálogos de arquivo de aplicação e rollback.
- [ ] Confirmar em jogo o carregamento dos saves restaurados do 2008, 2009 e 2010 e o retorno visual ao carrossel. A preparação privada parte dos backups existentes.
- [ ] Validar em jogo o menu COGBox do 2008 com as duas variantes, incluindo a opção de reinício e o acesso ao menu nativo. 2009 e 2010 ainda usam seus menus do port. A adaptação para esses títulos depende dos SDKs específicos e dos builds dos ports. O 2011 mantém suas páginas nativas e o launcher original, agora acessível no gerenciamento.
- [ ] Validar com uma ISO própria compatível a instalação do 2011. A instalação extraída disponível serviu para preparar a montagem manual. O ensaio automatizado usou ISO e instalador sintéticos.

O carrossel usa a leitura de mídia do COGBox com o validador da coleção. O download de capas aceita uma URL HTTPS direta fornecida no carrossel, sem catálogo remoto predefinido. A cópia dos componentes mantém a licença MIT e os avisos. O pacote r6 e os cinco clones permaneceram preservados. Consultar as evidências em `TESTS.md`.


### Ponto exato de retomada da Etapa 2

- Frontend e backend Release vinculados em `out/stage2-cogbox/build/Release` e `out/stage2-cogbox/backend/Release`. A última rodada completa das fixtures fica em `validation-d9d41f8fd3674a0db9a07e121e88e612`, dentro da Etapa 2. Cobre DLC sintético 2009–2011, instalação sintética do 2011, recuperação pelo botão, soltura com identificação automática e abertura em tela cheia a partir do INI.
- As duas variantes 2008 com o menu COGBox já vincularam. A montagem manual `out/stage2-cogbox/manual-20261127-215711` contém os dois executáveis e o perfil `restaurado` preparado com os backups de 2008–2011. Três ISOs privadas são referenciadas para leitura. O port 2011 aponta para a montagem privada de perfil da Etapa 1. A montagem passou em `--check` para os quatro títulos. Siga `TESTE-MANUAL.md` dessa pasta para comprovar carregamento real, navegação física, retorno ao carrossel e reinício do 2008. O ensaio Win32 sem foco terminou sem injetar entrada.
- O adaptador do menu passou a ser compartilhado em `port2008-src/cogbox-menu/collection_menu.inc`. `port2009-cogbox-menu.patch` e `port2010-cogbox-menu.patch` passaram em `git apply --check` e foram aplicados em `port2009-src` e `port2010-src`. As entradas de codegen foram extraídas somente nas cópias privadas. O codegen terminou nos dois títulos, com 229 arquivos para 2009 e 347 para 2010. Clang passou na checagem de sintaxe dos dois hosts com os cabeçalhos de cada SDK. Falta vincular e executar os ports.
- Os SDKs específicos foram preparados em `sdk2009-src` e `sdk2010-src`, com o pin e o patch de cada port. O primeiro build do 2009 parou em `memory.cpp` por falta de SSSE3. A retomada aplica o mesmo `-march=x86-64-v2` do preset do SDK original ao código do SDK, reaproveitando os objetos de bibliotecas terceiras, e já passou pelo erro inicial. Os caches estão em `sdk2009-build` e `sdk2010-build`. Nenhum binário de 2009 ou 2010 com a adaptação foi colocado na montagem manual.
- **Próxima tarefa.** Leia `build-sdk2009-resume.log` e `build-sdk2010.log`. Aguarde os builds que estejam ativos e reaproveite os caches com `build-sdk2009.cmd` e `build-sdk2010.cmd` se a sessão os tiver interrompido. Assim que cada SDK terminar o install, execute `build-port-diagnostic.cmd 2009` ou `2010` a partir de `out/stage2-cogbox` para verificar a compilação do port com o menu e o renderer emulado. Os dois codegens já estão prontos. As variantes nativas exigem o cache de shaders do próprio título. Cadastre o marcador v2 só depois de validar a dupla compatível do título. O espaço livre observado neste ponto foi cerca de 3,3 GiB.
- Validações que exigem intervenção ou desktop interativo permanecem abertas. Controle físico e F11, download de uma URL de capa autorizada, instalação real do 2011 com ISO própria e leitura visual dos saves de 2008–2010. A Etapa 2 segue aberta.


## Correção de rota: preparação da Collection completa — 30/11/2026

A tentativa de pacote reduzido usou `Collection.exe` porque o modo `-LauncherOnly` do script selecionava explicitamente esse executável. A Collection completa já existia no checkpoint e na árvore da Etapa 4.1. A preparação atual recompilou `WWECollection.exe` em uma cópia isolada a partir das fontes da interface e do COGBox fixado, junto com o backend `Collection.exe`. Os READMEs públicos foram corrigidos para refletir a interface completa. O ZIP r2 e o candidato anterior foram preservados.

A validação funcional da Collection completa também passou pelo caminho de iniciar a partir do carrossel e retornar ao launcher nos quatro títulos, usando cópias isoladas dos ports e sem progresso de jogo. A revisão não afirma gameplay completo. O conteúdo bilíngue do release descreve esse limite e informa o fallback tipográfico sem artes distribuídas.

A revisão de privacidade do binário encontrou strings `__FILE__` absolutas oriundas do SDL. O frontend foi recompilado usando uma cópia isolada do SDL 3.5.0 com sete normalizações `#line` para basenames de diagnóstico; a varredura do binário já não encontra caminhos do perfil, do workspace ou das pastas de testes. Essa cópia não alterou o SDL upstream. A validação de UI e integração dos quatro jogos foi repetida com o binário final compilado.

Pacote completo preparado: `out/Collection-Windows-x64-v0_1_0-full-ui.zip` (25 arquivos de payload + manifesto, 7.114.843 bytes de payload). SHA-256 do ZIP: `D95920D8762E778558F902B7010A8CB73977490E5208CAB681172B71E6EE4EE5`. A integridade foi confirmada a partir dos arquivos dentro do ZIP, e o executável principal foi iniciado após extração. O ZIP r2 e o marco da Etapa 4.1 não foram substituídos; nada foi publicado externamente.
