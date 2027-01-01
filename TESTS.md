## 0.1.5 com os ports novos (publicada) — 01/01/2027

- Depois de publicar: ZIP baixado pelo link público com o mesmo SHA-256, Defender sem detecção, notas iguais às geradas, e a interface da 0.1.4 publicada mostra ATUALIZAR PARA 0.1.5 (a instalação pelo botão não foi repetida). Sem dados pessoais do usuário nos commits, no código, nas notas e no ZIP.
- `out/publicacao-0.1.5-ports-novos/wwe-svr-collection-0.1.5.zip` (272.603.747 bytes, `8D7D9810DF5C04E699FB4BAFB7E71F755A8C6C40CB2EAFEA57761D2124EE8108`): 567 arquivos, 0 divergências. Ports 2007 v3.3, 2008 v3.3, 2009 v4.3, 2010 v3.4 e 2011 v2.3.0, byte a byte iguais às releases (no 2011, menos DLSS, Android e Bundled Mods, com `release_files.txt` ajustado).
- Nenhum argumento ou opção usado pelo launcher sumiu dos ports novos (nomes procurados nos executáveis). `Collection.exe` é o mesmo da 0.1.5 aprovada; o frontend foi recompilado.
- `ctest` 3/3, `test.ps1`, `test-port-update.ps1`, `test-profiles-update.ps1`, `test-release-info.ps1` (18 recusas) e `--check` dos cinco jogos passam. Backup do 2008 inclui `userdata-mods`.
- Atualização de uma cópia da 0.1.4 publicada pelo `Update-Collection.ps1` dela, com o 2011 v2.2.9 instalado: 561 arquivos aplicados, 6 preservados; nenhum save, perfil, mod ou configuração perdido ou mudado.
- Cinco jogos abertos pelo launcher nessa cópia, sem simular entrada, e fechados com código 0; só os tipos de erro que o log já tinha antes. Tradução carregada no 2007, 2009 e 2010 (arquivos do mod abertos, `user_language = 6`); mod de teste reconhecido no 2008.
- Defender: nada no ZIP, na pasta e nos programas. 11 links citados respondem. Sem saves, logs, ISOs, arte dos jogos nem dados pessoais.
- Usuário testou esse pacote em 01/01/2027: "no 2011 esta funcionando tudo". Pelos registros: 2011 v2.3.0 aberto por 14 minutos, 2007 v3.3 por cerca de 12 minutos e 2008 v3.3 por 20 segundos, todos fechados com código 0. O 2011 foi instalado a partir da ISO com a v2.3.0 (código 0) e a tradução do 2007 foi instalada. O 2009 e o 2010 não foram abertos nesse teste.
- **Não testado antes do usuário:** lutas nos ports novos; texto em português visto na tela nesta rodada; instalação do 2011 a partir da ISO com a v2.3.0; DLC; mod real no 2008; imagem do 2007 e do 2011 (outra janela estava na frente).

## 0.1.5 (pacote substituído, não publicado) — 30/12/2026

- `out/publicacao-0.1.5/wwe-svr-collection-0.1.5.zip` (267.223.817 bytes, `72107509054EF019C80C7FC55B25BEF5F68BA00F6AB2BDB02A351A132E6A98C6`): 451 arquivos, 0 divergências. Em relação ao r3 mudam `WWECollection.exe` (`D49AD9CC…C928BC`, só a caixa de novidades), `lang/en.txt`, CHANGELOG, NOVIDADES e o manifesto.
- Caixa da aba Sobre vista na tela no começo, nas passagens para a 0.1.4 e a 0.1.3 e no fim da rolagem. O texto lido das notas da release (como o launcher faz depois da publicação) é igual ao do arquivo local.
- `test-release-info.ps1`: 18 erros de propósito recusados (novos: versão anterior sem Novidades e sem data). `test.ps1`, `test-port-update.ps1`, `test-profiles-update.ps1` e ctest 3/3 passam; `--check` dos cinco jogos = 0.
- Defender (1.469.39.0): nada no ZIP nem nos dois programas. Sem arquivos dos jogos nem dados pessoais do usuário.

## 0.1.5 r3 (sair do jogo pelo F1 e launcher escondido) — 30/12/2026

- `out/wwe-svr-collection-0.1.5-r3.zip` (267.222.465 bytes, `4E84E9E7593BF95B77DE72E165AEAE60BBCBF1BC8B21160ACA642475A49D9261`): 451 arquivos, 0 divergências. Em relação ao r2 mudam só `WWECollection.exe` (`0E02D672…2501B5`), `lang/en.txt`, os leia-me, CHANGELOG, NOVIDADES e o manifesto. Ports e `Collection.exe` iguais.
- Jogos abertos pelo JOGAR, na pasta `out/teste-0.1.5-r3/Collection`, no menu ou na abertura (não em luta). Nos cinco: launcher invisível com o jogo aberto, F1 abre e fecha o painel, SAIR DO JOGO com a pergunta fecha o jogo em menos de 0,5 s e o launcher volta para a frente. Confirmação com Enter no 2007, 2008 e 2010, com clique no 2009 e 2011.
- Também: controle virtual do SDL (B, direita três vezes, A, A) no 2010; REINICIAR O JOGO no 2008; abrir o launcher de novo no 2009 (o segundo fecha sozinho e aparece o painel); fechar pela janela do jogo no 2010 e encerrar o processo no 2008, como num travamento (o launcher volta nos dois; medido na compilação anterior à correção abaixo, que não mexe nisso).
- Defeito achado e corrigido: aberta com o mouse, a pergunta não respondia ao Enter. Na primeira rodada nenhum jogo fechou por isso.
- Não testado: um controle de verdade, um jogo congelado sem fechar (há um aviso depois de 10 s) e dois monitores.
- Defender (1.469.39.0): nada no ZIP nem nos dois programas. `test.ps1`, `test-release-info.ps1`, `test-port-update.ps1`, `test-profiles-update.ps1` e ctest 3/3 passam. Sem dados pessoais do usuário; as 8 artes aprovadas conferem.

## 0.1.5 r2 (Collection.exe novo, por causa do antivírus) — 30/12/2026

- O Windows Defender (1.469.39.0) aponta o `Collection.exe` da 0.1.4 publicada e do 0.1.5 r1 (`e487d14a…c63f3`) como `Trojan:Win32/Wacatac.C!ml`. Recompilado do mesmo código e na mesma pasta, `.text`, `.data`, `.pdata` e `.reloc` são idênticos; só mudam a data, o tamanho dos recursos e o ícone com os dados de versão. Indício forte de falso positivo; só a Microsoft confirma.
- `out/wwe-svr-collection-0.1.5-r2.zip` (267.219.342 bytes, `E65EDB2ECBD761ED43CB814A889137C0F09882DD94E49865A9B2908FA9CF85D4`): 451 arquivos, 0 divergências; em relação ao r1 mudam `Collection.exe` (`2b1177f6…95d0fd`), CHANGELOG, NOVIDADES e o manifesto. O Defender não aponta nada no ZIP nem nos dois programas da pasta de teste.
- `test.ps1` (com o `Collection.exe` novo) e `test-release-info.ps1` passam; `--check` reconhece os cinco jogos. **Os jogos não foram abertos de novo com o r2** (o usuário estava no PC).
- Varreduras com `MpCmdRun -Scan -ScanType 3 -File <arquivo> -DisableRemediation`: não movem nem apagam nada. Repetir antes de publicar.

## 0.1.5 r1 (visual próprio e L1/R1 na tela) — 30/12/2026

- `out/wwe-svr-collection-0.1.5-r1.zip` (267.183.230 bytes, `2154D4BBBD2EB98AA085DF11F42C35223C2D4B55932CB6DA1C47450BD9F0AEDC`): 451 arquivos, 0 divergências; em relação à 0.1.4 publicada mudam só `WWECollection.exe`, `lang/en.txt`, CHANGELOG, NOVIDADES, os dois leia-me e o manifesto. Sem arquivos do jogo nem dados do usuário.
- `test.ps1`, `test-port-update.ps1`, `test-profiles-update.ps1` e `test-release-info.ps1` passam.
- **Launcher (capturas):** biblioteca em 858×546, 1280×800, 1600×900 e 2560×1080, com e sem capas, em português e inglês, com controle de Xbox (LB/RB), de PlayStation (L1/R1, nomes simulados) e sem controle; troca de jogo pelo clique numa capa; abas Gráficos, Controles, Jogabilidade, Perfis e saves, Conteúdo e Sobre; aviso de saída, mensagem de salvar, nome do jogador e botão vermelho de atualizar (versão simulada).
- **Jogos:** os cinco abertos pelo JOGAR da biblioteca, um por vez. Em todos, o F1 abriu o painel novo sobre o jogo, o F1 de novo voltou ao jogo, e ao fechar o jogo o launcher voltou a aparecer (na página do jogo, como antes). Só a abertura foi vista; nenhuma luta foi jogada.
- **Desfoque:** 71 ms por fundo de 1672 px e 105 ms por fundo de 4K, só na memória.
- **Falta:** controle físico na mão do usuário e a aprovação dele.

## 0.1.4 corrigida (música do 2007) — 30/12/2026

- `out/publicacao-0.1.4-corrigida/wwe-svr-collection-0.1.4.zip` (267.176.462 bytes, `5798B2A6BD3FF9FE2F7B3990C276E7ED8E57174207BD8A57E9B94EF60F6DABF9`): 451 arquivos, 0 divergências; em relação ao ZIP anterior mudam `WWECollection.exe`, CHANGELOG, NOVIDADES, os dois leia-me e SHA256SUMS. Nenhum dado pessoal novo nem arquivo do jogo. Os quatro testes de `packaging/` passam; o 2007 carrega a música e a aba Sobre mostra 0.1.4.

## 0.1.4.1 r1 (música do 2007) — 30/12/2026

- `--wwemusic <ISO do 2007> music/DVD_Music.xwb`: as 12 decodificadas, de 166 a 246 s, com a duração da tabela do banco e volume parecido (rms 4726 a 5604). Não foram ouvidas por uma pessoa.
- No launcher, a escolha do 2007, 2008, 2009 e 2010 carrega uma música de cada (`COGBOX_MUSIC_DUMP`). 2011 não testado (código dele sem mudança; a pasta de teste não tem a instalação).
- `out/wwe-svr-collection-0.1.4.1-r1.zip` (267.176.897 bytes, `B96DD512A9679A9FAD03D1327A7AC8FCDC1154FF190C35F816377EA65E9BE6C8`): 451 arquivos, 0 divergências; em relação à 0.1.4 mudam `WWECollection.exe`, CHANGELOG, NOVIDADES, os dois leia-me e SHA256SUMS. Nenhum dado pessoal novo nem áudio do jogo. Os quatro testes de `packaging/` passam.

## 0.1.4 final — 30/12/2026

- `out/publicacao-0.1.4/wwe-svr-collection-0.1.4.zip` (267.173.625 bytes, `14F0EBC29CE35927333D201F054DEA02EB29C24D2888A11462CAE32F54B89227`): 451 arquivos, 0 divergências; em relação ao r6 mudam só `CHANGELOG.md` e `SHA256SUMS.csv`. Sem a data no CHANGELOG, a montagem parou.
- Pacote e código: nenhum dado pessoal do usuário; nenhuma ISO, XEX, `.pac` ou save (os `.dds` são ícones do port do 2011, e os caminhos de outras pessoas vêm dos ports oficiais).
- `test.ps1`, `test-port-update.ps1`, `test-profiles-update.ps1` e `test-release-info.ps1` passam. Aberto de uma pasta nova: biblioteca com o 2007 e aba Sobre da 0.1.4. Nenhum jogo foi aberto de novo neste pacote.

## 0.1.4 r6 (novidades mais claras) — 30/12/2026

- `out/wwe-svr-collection-0.1.4-r6.zip` (267.173.630 bytes, `103666EB28F4C67966DE03108B6D4E2416A289B424210A03B21C63D22DA094CE`): 451 arquivos, 0 divergências; em relação ao r5 mudam só `CHANGELOG.md`, `NOVIDADES.txt` e `SHA256SUMS.csv`. `test-release-info.ps1` passa (16 erros recusados).
- Aba Sobre: textos legíveis, títulos separados, sem corte na largura; o resto aparece com a rolagem.

## 0.1.4 r5 (informações da versão) — 30/12/2026

- `packaging/test-release-info.ps1`: 16 erros de propósito recusados, um por vez, e `NOVIDADES.txt` apagado refeito igual.
- Montagem real com o leia-me na versão 0.1.3 e o port do 2009 na 4.1: parou com os dois erros e não criou o ZIP. Montagem normal: `out/wwe-svr-collection-0.1.4-r5.zip` (267.173.199 bytes, `35D98A0173193E7D3E92ABE153E844D0A3A04EDC89EDCA1DBF59B0F064DDA033`), 451 arquivos, 0 divergências; em relação ao r4 mudam só `CHANGELOG.md` e `SHA256SUMS.csv`. `packaging/test.ps1` passa.

## 0.1.4 r4 (verificação geral) — 30/12/2026

`out/wwe-svr-collection-0.1.4-r4.zip` (267.172.120 bytes, `563A059AFCE5EFA69F2712B94A1A1D287EFD50CA5A5C797875E66695A9F7A5F5`)
- ZIP: 451 arquivos conferidos, 0 divergências; em relação ao r3 mudam só `NOVIDADES.txt`, os dois leia-me e `SHA256SUMS.csv`. Sem dados pessoais do usuário, ISO, XEX ou `.pac`, no pacote e no código.
- `test.ps1`, `test-port-update.ps1` e `test-profiles-update.ps1` passam.
- Atualização da 0.1.3 publicada para o r4 e volta, com a tradução do 2009 instalada: os programas ficam iguais aos de cada pacote; saves, perfil, mod, capa, `Collection.ini` e a tradução ficam. Remover e Instalar trocam a tradução da 0.1.3 pela nova (12 arquivos iguais aos gerados). Depois da volta, `ports/2007` fica na pasta, sem uso pela 0.1.3.
- Launcher: 0.1.4 na biblioteca e na aba Sobre, com as novidades certas; 2007 com capa e fundo do usuário, Perfis e saves, Conteúdo, símbolo da WWE na janela do jogo e botão vermelho do port (simulado com uma versão 3.3).
- Ports nas últimas versões oficiais em 30/12/2026: 2007 3.2, 2008 3.2, 2009 4.2, 2010 3.3, 2011 2.2.9.

## 0.1.4 r3 (teste local, avisos do 2009 e termos essenciais) — 30/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.4-r3.zip` (267.171.503 bytes, `D83460011F70FEDFE755E0F1FD4A5F0530BAF1F8FB46239BB83C7C2234ED9D7A`))
- ZIP: 451 arquivos conferidos, 0 divergências; em relação ao r2 mudam só `CHANGELOG.md`, `SHA256SUMS.csv` e os três `.wpt`. Sem dados pessoais do usuário, ISO, XEX ou `.pac`. `packaging/test.ps1` passa.
- `ptbr-2007.wpt` (1.030.577 bytes), `ptbr-2009.wpt` (975.438) e `ptbr-2010.wpt` (2.923.571): nenhum bloco de imagem, metade de cor ou frase do disco nos dados novos.
- Aba Conteúdo, remover e instalar: 7 (2007), 12 (2009) e 16 (2010) arquivos, iguais aos gerados.

**No jogo, cerca de 60 fps**
- 2009: luta inteira pelo título, com CONTAGEM FORA, GOLPE DE ASSINATURA, Arrombar e "TEMA DE ENTRADA".
- 2007: menus e escolha de lutadores ("Superpesado", "Peso-pesado") até o carregamento da luta. 2010: menus até a entrada dos lutadores.

**Não visto no jogo:** no 2009, PIN, DESISTÊNCIA, TOQUE NA CORDA, TEMPO ESGOTADO, PRIMEIRO SANGUE e os avisos de luta de duplas; no 2010, os quatro letreiros novos e os países; no 2007, os dois avisos de Finalizador.

**Fica em inglês:** nomes próprios, golpes, eventos, tipos de luta e logos; KO, DQ e DEMO; e as imagens de cópia única, divididas com o inglês (ver r2).

**Quem já instalou a tradução** (0.1.3, r1 ou r2) precisa Remover e Instalar de novo.

## 0.1.4 r2 (teste local, revisão da tradução do 2007 e do 2010) — 30/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.4-r2.zip`, 267.020.203 bytes, `B84C5EE8FED98985227829BA3FD236754CDD4083A55590397B510FC076A4CCC4`)
- ZIP: 451 arquivos conferidos, 0 divergências; em relação ao r1 mudam só `CHANGELOG.md`, `SHA256SUMS.csv` e os dois `.wpt`. Sem dados pessoais do usuário, ISO, XEX ou `.pac`. `packaging/test.ps1` passa.
- `ptbr-2007.wpt` (1.028.501 bytes) e `ptbr-2010.wpt` (2.896.739 bytes): nenhum bloco de imagem, metade de cor ou frase do disco nos dados novos (2007: 79.566 blocos, 80.849 cores, 19.154 frases; 2010: 151.473, 144.710, 25.731).
- Aba Conteúdo, remover e instalar: 2007 com 7 arquivos e 2010 com 16 (cerca de 59 s), iguais aos gerados.
- BAIXAR CAPAS no 2007: "Capa e fundo baixados"; os dois arquivos são idênticos aos da release "artes" e aparecem no carrossel.

**No jogo, em português, cerca de 60 fps**
- 2010: menus, Story Designer (editor, lista, falas da história WWE REWIND), dicas de carregamento e começo do Road to WrestleMania (cartão "83 DIAS PARA A", vestiário, correio de voz).
- 2007: menus, dica avançada e uma luta inteira, com o letreiro PIN no fim.

**Fica em inglês:** imagem única dividida com o idioma inglês, que mudaria o jogo em inglês também: "TONIGHT" e "STILL TO COME" (2007), "None"/"No" do pôster do vestiário, adesivos do Highlight Reel, camisetas, pôsteres, placas e "SECURITY". Nomes próprios, golpes, eventos e logos ficam no original.

**Não visto no jogo:** os outros letreiros novos (DESISTÊNCIA, FORA DO RINGUE, CONTAGEM FORA, TEMPO ESGOTADO, TOQUE NA CORDA, EMPATE), as duas fotos de dicas do 2007, as três imagens das cenas do Road to WrestleMania, o contrato online (XBOX LIVE apagado no menu) e a história CAPTAIN EXTREME.

**Quem já instalou a tradução do r1** precisa Remover e Instalar de novo: o launcher não avisa que ela mudou.

## 0.1.4 r1 (teste local, SvR 2007 e tradução do 2007 e do 2010) — 30/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.4-r1.zip` (266.356.040 bytes, `233054945F2EF3BCAEBCA4B3CB93412CDE6E92830DC8EAE6BB0BA2FAC5533EE9`))
- Build do frontend: 0 erros; ctest do backend 3/3; `packaging/test.ps1`, `test-port-update.ps1` e `test-profiles-update.ps1` passam com os cinco ports. O `test.ps1` já falhava na 0.1.3 porque o `CREDITS.md` tinha perdido o crédito da miniz; o crédito voltou.
- ZIP: 451 arquivos conferidos pelo `SHA256SUMS.csv`, 0 divergências. Sem ISO, XEX, `.pac`, saves ou dados pessoais do usuário (os ports trazem caminhos das máquinas dos autores deles).
- `ptbr-2007.wpt` (778.343 bytes) e `ptbr-2010.wpt` (2.439.877 bytes): nenhum bloco de imagem, metade de cor ou frase do disco nos dados novos (2007: 20.254 blocos, 17.947 cores, 19.154 frases; 2010: 92.320, 73.086, 20.393).
- 2007 pela aba Conteúdo: instalar em cerca de 15 s, 7 arquivos iguais aos gerados, idioma 6; remover apaga os 7 e as pastas vazias e volta ao idioma 1; reinstalar funciona. `.wpt` cortado: recusado, nada gravado.
- 2010: instalar em 38 s, 355 MB; menus e luta em português.
- Atualização da 0.1.3 para o r1 pelo `Update-Collection.ps1` da 0.1.3 e desfazer: certos; saves e mods de teste (2009, 2010) e `Collection.ini` ficam. Ao abrir o pacote, `port-2007` vira `ports/2007`.
- BAIXAR CAPAS no 2007: capa e fundo baixados (x360db; o fundo é o genérico do Xbox 360).

**2007 no jogo, em português, cerca de 60 fps:** carregamento, menus, luta e pausa, Season (vestiário, e-mails, notícias, mensagens, cartão da luta, legendas da narração, tutorial) e GM Mode (draft, campeões, mensagem do Vince, agenda, montar luta).

**Limites conhecidos**
- 2007: a demonstração automática do título (cerca de 30 s parado) fecha o jogo em italiano, também com o italiano original do disco, e em português. As lutas não são afetadas.
- 2007: ficam em inglês a página do site da WWE no computador do vestiário e os textos dentro das fotos dos tutoriais.
- 2007, 2009 e 2010: avisos de luta com o botão desenhado na própria imagem mostram botões do Xbox para quem usa controle de PlayStation.

**Não testado:** Season e GM Mode inteiros, online do 2007, Road to WrestleMania do 2010 em português, ícone da janela do 2007 aberto pelo launcher, download real de um port pelo botão vermelho.

## 0.1.3 (pacote de publicação, refeito do r5) — 30/12/2026

- `out/wwe-svr-collection-0.1.3.zip` (221.669.443 bytes, `F04744D4CB903E3565A33BD5FEE95FF5C8F3337234E96BE072B7D04F7BE51C7C`): os 401 arquivos são idênticos aos do r5, que o usuário testou ("esta funcionando"). ZIP íntegro, sem arquivos do jogo, saves, logs ou dados pessoais do usuário. Substitui o pacote de publicação anterior, descrito abaixo.
- Publicada: o ZIP baixado do GitHub tem o mesmo SHA-256; uma cópia da 0.1.2 mostra ATUALIZAR PARA 0.1.3; o ZIP baixado, aplicado pelo `Update-Collection.ps1` dela, instala a 0.1.3 e mantém os saves. O clique no botão não foi testado nesta versão.

## 0.1.3 r5 (teste local, letreiros sem a arte original e ports novos) — 30/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.3-r5.zip` (221.669.443 bytes, `639CA5D13963E37459284265FFEDABE0515803DE47EF2F99F2A00DE91184094B`))
- Build do frontend: 0 erros. ZIP: 400 arquivos conferidos pelo `SHA256SUMS.csv`, 0 divergências. Em relação ao r4 entrou só `ports/2010/mods/PUT YOUR MODS HERE.txt`. Sem ISO, XEX, `.pac` ou dados pessoais do usuário.
- `ptbr-2009.wpt` (870.597 bytes, formato `WWEPTBR2`), comparado com as 54 imagens da ISO usadas como fundo (160.854 blocos DXT5 distintos, fora os triviais): nenhum bloco inteiro e nenhuma metade de cor no arquivo (no r4: 16 blocos inteiros e 457 metades de cor). As camadas de texto foram desenhadas sobre telas vazias, sem abrir imagens do jogo.
- Letreiros da luta, do carregamento e dos avisos comparados com os aprovados: diferença máxima de 21 em 255, invisível; `signintex` e `loadtex02` do `misc.pac` têm 37 e 5 pontos acima de 40, sem diferença visível lado a lado.
- Instalar tradução pelo botão: cerca de 24 s, 12 arquivos iguais aos gerados, idioma 6. 2009 **4.2**: menu principal, aviso ATENÇÃO e Road to WrestleMania em português, 60 fps.
- Remover tradução: só os 12 arquivos saem (um arquivo alheio ficou), idioma 1, menu principal em inglês.
- Arquivo do jogo alterado, cortado ou ausente e `.wpt` cortado, alterado ou do formato antigo: recusados, nada gravado.
- 2010 **3.3** aberto uma vez: chega ao aviso de criar save, 60 fps.
- Atualização da 0.1.2 para o r5 e desfazer: certos; mods, `userdata-mods`, saves e `Collection.ini` ficam. O `pipelines.bin` antigo do 2009 é mantido, como já era.

**Não testado:** letreiros dentro de uma luta com a tradução nova (só comparados fora do jogo), luta no 2010 3.3, mods no 2010, câmera nova do 2009, download real de um port pelo botão vermelho.

**Limite conhecido:** o backup de saves da coleção inclui `userdata-mods` só no 2009. No 2010 3.3, os saves próprios de mods ficam fora do backup.

## 0.1.3 (pacote de publicação) — 30/12/2026

- `out/wwe-svr-collection-0.1.3.zip` (221.368.513 bytes, `F14E521FD221C258A8AFF7E0B6C07D2D1920FE9A3A6A5435692D4AD891ACB345`), feito do r4 aprovado pelo usuário ("está tudo funcionando"): mesmos programas; mudou só a data no CHANGELOG.
- Dados pessoais: todos os arquivos do ZIP e do código foram varridos (texto, UTF-16, PNG/JPEG, caminhos de PDB). Nada do usuário. Os programas oficiais dos ports trazem caminhos das máquinas dos próprios autores, e as licenças trazem os e-mails públicos dos autores.
- Sem ISO, XEX, `.pac`, saves, logs ou perfis. Os letreiros refeitos somam cerca de 243 KB de blocos de imagem, com partes do fundo da arte original.

## 0.1.3 r4 (teste local, avisos da tradução) — 30/12/2026

- `out/wwe-svr-collection-0.1.3-r4.zip` (221.368.517 bytes, `5E06449642C53248F226F936B9F06B9748A05FF37C28D2E116184E0DF8F27250`): 399 arquivos, 0 divergências, sem mídia do jogo nem dados pessoais. Em relação ao r3 mudaram só os textos, `lang/en.txt` e `WWECollection.exe`.
- Capturas da aba Conteúdo do 2009 em português (com e sem a tradução) e em inglês (com a tradução): avisos inteiros, botão "Relatar erro da tradução" no lugar.
- Usuário (30/12): o r3 "a princípio está funcionando".
- Não conferido em captura: a dica (mouse em cima) de "Idioma" e o clique que abre a página de Issues.

## 0.1.3 r3 (teste local) — 29/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.3-r3.zip` (221.366.843 bytes, `D8817FC86BBCE6C0A02695F0907D992D2B6AACFFBC0198208E554F143C41EF99`))
- Build do frontend: 0 erros. ZIP conferido pelo `SHA256SUMS.csv`: 399 arquivos, 0 divergências; em relação ao r2, só entrou `traducao/ptbr-2009.wpt` e mudaram textos, `lang/en.txt` e `WWECollection.exe`. Sem ISO, XEX, `.pac` ou dados pessoais.
- Conteúdo do `ptbr-2009.wpt` (816.087 bytes): os bytes novos não têm frases em inglês do jogo; as sequências de 8 letras em comum com o original, olhadas por amostra, são palavras portuguesas parecidas com italiano/espanhol. Blocos de imagem que só tinham sido recomprimidos voltaram a ser copiados da ISO; ficam no patch só os blocos dos letreiros refeitos.
- Instalar tradução pelo botão, a partir da ISO: cerca de 20 s, 12 arquivos (224 MB) iguais byte a byte aos gerados aqui, `user_language = 6`, "Português (tradução)" na lista de idiomas.
- Remover tradução: só os 12 arquivos saem (um arquivo meu na pasta ficou) e o idioma volta a 1. Montagem interrompida no meio: nada vai para `mods`; a tentativa seguinte limpa e conclui.
- Arquivo do jogo com 1 byte diferente, cortado ou ausente: recusado, nada gravado. `.wpt` cortado ou alterado: recusado.
- 2009 aberto em cópia separada com a tradução montada: menu principal e Road to WrestleMania em português, 60 fps.
- 2011, versão simulada 9.9: o atualizador do port termina sem trocar nada, a coleção avisa, o botão continua, `[Ports]` não é gravado e o port fica igual.
- Atualização de uma montagem da 0.1.2 (mesmo atualizador da publicada) para o r3 e desfazer: certos; mods, saves e `Collection.ini` ficam.

**Não testado:** download e instalação reais de um port pelo botão vermelho; tradução em todas as histórias, na Carreira inteira e no online.

## 0.1.3 r2 (teste local) — 28/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.3-r2.zip` (220.535.114 bytes, `A0580E9D9FA397480DAB8F4C60BB69E8F67989D5A6F8B2F7036143052740B4E8`))
- Build do frontend: 0 erros. ZIP conferido pelo `SHA256SUMS.csv`: 0 divergências.
- Biblioteca com os ports 2009 4.1 e 2010 3.1 (capturas): botão com 4.2 no 2009, 3.2 no 2010; com o 2008 na frente, oferece o 2009; junto do botão da coleção ou em janela de 1024 px, desce para a segunda linha.
- Clique com endereço de download inexistente: "BAIXANDO PORT 2009", aviso de falha, botão de volta e `svr2009.exe` intacto.

- 2008 e 2011 com versão simulada 9.9: botão certo nos dois. No 2011, o clique abre o `SvR2011 Updater.exe --update` do port; ele consultou o GitHub, viu a 2.2.9 em dia, saiu com código 0 sem baixar nada, e os arquivos do port ficaram iguais.
- Falha achada (corrigida no r3): com código 0 e nada trocado, a coleção avisa "port atualizado para a versão 9.9" e grava essa versão em `[Ports]`.

**Não testado:** download e instalação reais pelo botão novo, seleção pelo controle.

## 0.1.3 (teste local) — 28/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.3.zip`, SHA-256 `E457E5E8EDD2A0558F02583270E96AC78FEED3659F0CA20BD4D7BCC83F757B23`)
- Build do frontend: 0 erros. `Collection.exe` e ports iguais aos da 0.1.2. ZIP: 398 arquivos conferidos, 0 divergências. Defender: nenhuma ameaça nos programas da coleção.
- Ícone, com uma janela de teste no lugar do `svr2008.exe`, `svr2009.exe` e `svr2010.exe` e JOGAR clicado pelo launcher: posto em até 1 s nos três; retirado de propósito aos 4 s, voltou em até 1 s.

**Não testado:** o ícone nos jogos de verdade.

## 0.1.2 (teste local) — 27/12/2026

**Automatizados** (`out/wwe-svr-collection-0.1.2.zip`, SHA-256 `14A13944034C4E71BCAA52E0C13FDC4CCFE6FCE1FA93DBDC8F0C40D4A092D000`)
- Builds do zero: 0 erros; `ctest` do backend 3/3. `Collection.exe` e ports iguais aos da 0.1.1.
- ZIP: 399 arquivos, 398 conferidos, 0 divergências; sem ISO/XEX/PAC/APK/DLSS. Defender: nenhuma ameaça nos programas da coleção.
- Pasta extraída: abrir não baixa nada; BAIXAR CAPAS no 2009 sem ISO mostra o aviso e não baixa nada; no 2008 com ISO real baixa só a capa e o fundo dele, e as artes aparecem ao reabrir (capturas).
- Atualização de uma cópia sintética da 0.1.1 publicada para a 0.1.2 e reversão: código 0; save, `Collection.ini`, TOML e capa preservados.

- Ícone: extraído do `WWECollection.exe` (16 a 256 px, conferido em imagem) e lido da janela aberta (classe da janela, 32 px): símbolo da WWE nos dois. O teste das capas foi feito no primeiro pacote desta versão, que só difere no ícone e nos textos.
- ZIP final: integridade, dados pessoais (0 achados), Defender no ZIP inteiro, abertura do launcher, atualização da 0.1.1 e reversão refeitos.

**Não testado:** jogos abertos nesta versão.

## 0.1.1 final — 22/12/2026

**Teste do usuário (r3, em jogo):** tudo funcionando; pediu os ports atualizados no pacote.

**Automatizados** (`out/wwe-svr-collection-0.1.1.zip`, SHA-256 `48B7B9F145E7D743F3C0359A28AF0AA15F5853874531CD02A309C1BBED02798C`)
- Ports baixados dos GitHubs dos autores, SHA-256 iguais aos `digest` da API. Os nomes das opções usadas pela coleção continuam nos executáveis; TOMLs de 2008-2010 sem mudança de conteúdo.
- ZIP: 399 arquivos, 398 conferidos contra o `SHA256SUMS.csv`, 0 divergências; sem ISO/XEX/PAC/APK/DLSS.
- Atualização de uma cópia sintética da 0.1.0 publicada para a 0.1.1 e reversão: código 0 nas duas; save, `Collection.ini`, ISO fictícia, TOML e capa preservados.
- Aba Sobre: a caixa mostrava as novidades da 0.1.0 (a release publicada) com a 0.1.1 instalada (achado do usuário); agora mostra as da versão instalada quando a publicada é mais antiga. Conferido por captura.
- Novidades dos quatro ports em português (`lang/ports-pt-BR.txt`) e campo Idioma só com "Automático": capturas dos quatro jogos em português e uma em inglês (texto do autor).
- O launcher do pacote abre (captura). Defender: nenhuma ameaça na pasta extraída.

**Teste do usuário (0.1.1 final, 22/12/2026):** com os ports novos (2008 v3.2, 2009 v4.1, 2010 v3.1, 2011 v2.2.9), "tudo certo"; sem detalhe por jogo.

## 0.1.1 r3 (teste local, ajustes) — 22/12/2026

**Teste do usuário (r2, em jogo):** a barra de tarefas não aparece mais no 2011; nome de perfil com maiúsculas funciona. O 2008, 2009 e 2010 estavam melhores antes do r2. O teclado na tela do nome do jogador não é desejado (ele vem do COGBox e já existia na 0.1.0: aparece com um controle conectado).

**Automatizados**
- Build do frontend: 0 erros. Backend igual ao do r2.
- Painel do nome do jogador por captura, com controle simulado (`COGBOX_PADPS=1`): só a caixa de texto (com o cursor), SALVAR NOME, AVATAR e PERFIS; sem o teclado.

**Não testado:** o painel em jogo do 2008-2010 e do 2011 com o r3.

## 0.1.1 r2 (teste local, correções) — 22/12/2026

**Teste do usuário (0.1.1, em jogo):** EXCLUIR funciona; a barra de tarefas ainda aparece no 2011 (captura com o jogo em janela); o nome do perfil não aceita maiúsculas.

**Diagnóstico pela captura:** os pixels da barra e do fundo têm máximo 110, o mesmo escurecimento da imagem congelada (`IM_COL32(110,110,110)`). A barra estava dentro da imagem tirada pelo launcher, não por cima da janela.

**Automatizados**
- Build do frontend e do backend: 0 erros. `ctest` do backend: 3/3.
- `Collection.exe --profile`, pasta sintética: `TioItachinho` por cima de `tioitachinho` renomeou a pasta, manteve o save e gravou `Profile = TioItachinho`; `Default` e nome com espaço recusados (código 4).

**Não testado:** o painel com o jogo aberto (F1 e Share + Start no 2011, em janela e em tela cheia).

## 0.1.1 (teste local) — 04/12/2026

**Automatizados**
- Build do frontend (`out/v0.1.x/build`) e do backend (`out/v0.1.x/launcher-build`): 0 erros. `ctest` do backend: 3/3.
- Excluir perfil, pela interface com cliques roteirizados (`COGBOX_SHOT_CLICK`) na pasta `out/v0.1.x/home` com dois perfis sintéticos (`joao`, `maria` ativo, um `save.bin` sintético cada): EXCLUIR abre a confirmação; CANCELAR não muda nada (as duas pastas continuam); EXCLUIR vermelho moveu `profiles/joao-player` para `_old-files/deleted-profile-joao-<data>` com o `save.bin`; o perfil ativo `maria` excluído foi movido do mesmo jeito e o `Collection.exe` voltou o `Collection.ini` para `Profile =` (dados da instalação). Capturas `out/v0.1.x/capturas/011-perfis-*.png`.
- ZIP: 396 arquivos, sem ISO/XEX/PAC nem `covers/` (conferido na listagem). O ZIP publicado da 0.1.0 conferiu intacto (`3AD76257…`).

**Não testado:** barra de tarefas e Back+Start do 2011 com o jogo aberto (precisam do jogo rodando e, para o Back+Start, de um controle físico).

## Teste manual do r7 pelo usuário — 30/11/2026

**Manual.** O usuário testou `out/Collection-Windows-x64-v0_1_0-full-ui-r7.zip` (SHA-256 `0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`) e relatou que "está funcionando". O relato não traz mais detalhes. As validações automatizadas do r7 e do r6 continuam registradas abaixo.

## Candidato r7 — 30/11/2026

**Automatizados.** ZIP: 387 arquivos conferidos contra o manifesto, 0 falhas, nenhum arquivo proibido nem caminho pessoal. Em relação ao r6, só mudaram os quatro `SOURCE.txt`, os READMEs PT/EN e o `THIRD_PARTY_NOTICES.md`; executáveis, DLLs e demais arquivos dos ports têm os mesmos hashes. O contato aparece nos 7 textos e não sobra nenhum `<<CONTATO-OFERTA-FONTE>>` no ZIP. Os testes de jogo e de atualização do r6 valem para o r7, porque os binários são os mesmos; não foram repetidos.

## Candidato r6 (sem DLSS) — 30/11/2026

**Automatizados**
- **ZIP r6.** 387 arquivos conferidos contra o manifesto, 0 falhas. Nenhum arquivo NVIDIA (`nvngx*`, `sl.*`, `nvapi*`, `NVIDIA*`) no manifesto. Em relação ao r5: saíram só `ports/2011/nvngx_dlss.dll` e `NVIDIA DLSS licence.txt`; mudaram os textos, `ports/2011/release_files.txt` e `ports/2011/SOURCE.txt`; 2008–2010 com os mesmos hashes.
- **Lista do 2011.** As 198 linhas do `release_files.txt` do pacote apontam para arquivos presentes. Na instalação limpa, a verificação equivalente à do `release_check.c` (existência e tamanho) deu 0 faltando ou divergentes.
- **Instalação limpa (`teste-r6`).** `--set-media` 2008–2010: 0. `--install 2011`: 0 em 36 s, sem `nvngx_dlss.dll` nem Bundled Mods depois.
- **Abrir e voltar** pelo botão JOGAR: 2008, 2009, 2010 e 2011 com janela em 4 s, sessão `exit_code=0` e biblioteca de volta. O log do 2011 registra "DLSS not available - nvngx_dlss.dll is not beside the game", sem erro. Sem gameplay.
- **Atualização r5 → r6** na instalação em uso que já tinha a DLL (`teste-primeira-execucao`), com o script instalado e sem `-Installation`: código 0, 382 arquivos trocados, 6 preservados, 0 divergências contra o r6. `Collection.ini`, `WWECollection.ini`, a extração do 2011, os TOMLs, `nvngx_dlss.dll` e a licença NVIDIA continuaram intactos (o atualizador não apaga arquivos fora do manifesto). `-Rollback`: código 0, `release_files.txt` e os demais arquivos de volta ao r5 (0 divergências), DLL ainda presente. A reaplicação do r6 deu código 0.

**Manual** — a interface é a mesma aprovada no r5 (mesmo `WWECollection.exe`). Nenhum teste manual novo.

## Aprovação visual do r5 — 30/11/2026, 15:51

**Manual.** O usuário aprovou a interface do candidato `out/Collection-Windows-x64-v0_1_0-full-ui-r5.zip` (SHA-256 `DB59B7401DA6177DFB7FC9C20BA69B6406F4EFE2B9C33F7CE9045DBD604CA505`) a partir das capturas comparativas COGBox × Collection em `out/refine-0.1.0/capturas/comparativos-r5`. A aprovação foi feita pelas capturas, sem gameplay. A validação técnica continua a registrada na seção do r5 abaixo; o r4 está superado.

## Refino 0.1.0 — candidato full-ui-r5 — 30/11/2026

**Automatizados**
- **Build** do frontend: 0 erros, 1 aviso conhecido (miniz).
- **Sem `lang/`.** Cópia da prévia sem a pasta `lang`: biblioteca, 8 páginas do 2008, 4 do 2011, edição de nome, avatar, perfis e janela de saída capturados; nenhum texto em inglês visível.
- **ZIP r5**: 389 arquivos conferidos contra o manifesto, 0 falhas; manifesto interno igual ao externo; nada proibido nem caminho pessoal.
- **Defeito do atualizador reproduzido.** Script instalado do r3, rodado sem `-Installation`: parou com "LiteralPath vazio", sem alterar nada. Script de teste mínimo confirma que `$PSScriptRoot` como padrão de parâmetro com `[CmdletBinding()]` chega vazio no PS 5.1.
- **Atualização real r3 → r5** na cópia em uso (`teste-primeira-execucao`, ISOs cadastradas, 2011 extraído, sessões): com `-Installation` (script do r3), código 0; rollback com o script novo, sem `-Installation`, código 0; nova atualização com o script do r3; reaplicação do r5 com o script novo, sem `-Installation`, código 0. Ao final, 0 divergências contra o manifesto r5, 6 arquivos de configuração e cache preservados, `Collection.ini`, TOMLs e os 580 arquivos da extração do 2011 intactos.
- **Abrir e voltar** pelo botão JOGAR na instalação atualizada: 2008, 2009, 2010 e 2011 com janela em 3–4 s, sessão `exit_code=0` e biblioteca de volta.

**Manual** — nenhum. Aguardando a aprovação visual do usuário.

## Refino 0.1.0 — candidato full-ui-r3 — 30/11/2026

Scripts em `out/refine-0.1.0/` (fora do git). Ports e ISOs originais só lidos; todo teste que grava ficou em cópias dentro de `out/refine-0.1.0/`.

**Automatizados**
- **Build.** Frontend `WWECollection.exe` em `out/refine-0.1.0/build` (Visual Studio 18 2026, SDL3 3.5.0 path-neutral): 0 erros, 1 aviso conhecido (C4005 em miniz). Sem a string do usuário no binário. Backend `Collection.exe` reaproveitado do r2 (`250F2AEB…864F`), sem mudança de fonte.
- **ZIP (`test-zip.ps1`).** 389 arquivos recalculados dentro do ZIP contra o manifesto: 0 divergências; manifesto interno idêntico ao externo; nenhum ISO/XEX/XEXP/STFS/BIK/SAV, Android, Bundled Mods, userdata, Saves, logs, cache ou assets; nenhum caminho pessoal nos textos. Ports: 2008 48 arquivos, 2009 51, 2010 50, 2011 203.
- **Primeira execução (`test-primeira-execucao.ps1`).** ZIP extraído em pasta limpa, sem INI. `--check` 2008–2011 sem mídia: 3 (port achado, mídia ausente); `Collection.ini` sem `PortFolder`. Capturas mostram SOLTE SUA CÓPIA AQUI nos quatro anos e "incluída na coleção" em Conteúdo. `--set-media` com as três ISOs: 0; `--check`: 0. Tamanho e data das ISOs inalterados.
- **Extração do 2011.** `Collection.exe --install 2011 <ISO>` na mesma cópia: código 0 em 29 s, `default.xex` em `ports/2011`, cerca de 5,6 GB gravados na cópia; ISO inalterada.
- **Abrir e voltar (`test-jogos.ps1`).** Clique no botão JOGAR da biblioteca (modo de captura) para 2008, 2009, 2010 e 2011: janela do port em 2–3 s, 20 s aberta, fechamento pela janela, sessão com `exit_code=0`, biblioteca redesenhada e captura `retorno-<ano>.png` gravada só depois do retorno, frontend saindo com 0. Sem entrada no jogo nem progresso. Sessões em `teste-primeira-execucao/logs/<ano>/`.
- **Gravação do TOML pela interface.** Clique em Taxa de quadros → 30 fps → SALVAR: `svr2008.toml` manteve a linha existente e recebeu `svr_60fps = false`.
- **Atualizador (`test-atualizador.ps1`).** Instalação de partida: full-ui anterior (`D95920D8…4EE5`; o ZIP r2 não está em `out/`), com INIs, capa, `svr2008.toml`, `pipelines.bin` do 2010, save do 2009, extração e save sintéticos do 2011. SHA-256 errado recusado sem alteração. Atualização para r3: 388 arquivos trocados, 2 preservados (TOML e cache existentes), 389 arquivos do r3 conferidos, `SHA256SUMS.csv` instalado igual ao do r3, dados sintéticos intactos, TOML padrão do 2009 criado, sem temporários. `-Rollback`: 25 arquivos anteriores restaurados, nenhum arquivo do r3 restante, dados intactos, manifesto anterior de volta. Pacote forjado com `ports/2011/Saves/SaveData.dat`: recusado ("Caminho reservado a dados do port"), instalação inalterada.
- **Capturas (B3).** COGBox 0.6.9 (biblioteca e 9 páginas) e Collection (biblioteca 4 anos, 8 páginas 2008, 4 páginas 2011, primeira execução) a 1280×800; 12 comparativos em `out/refine-0.1.0/capturas/comparativos/`.

**Manual** — nenhum nesta rodada. A aprovação visual do candidato fica com o usuário. Gameplay, saves, DLC, mods e ferramentas nativas do 2011 não foram exercitados.

## Pacote completo r2 e atualizador — 30/11/2026

Integração do empacotador e do atualizador. Nenhum jogo foi aberto e nada foi recompilado.

- **Empacotador (`-FullUi`).** Gerou `out/Collection-Windows-x64-v0_1_0-full-ui-r2.zip`, SHA-256 `45AE04C3960A34CD50476013C0A10F88C34F25A53A0AF133BA596CE90F7C81CC`. Os 26 arquivos de payload foram lidos de dentro do ZIP e recalculados: zero divergências de hash ou tamanho em relação ao manifesto externo. O `SHA256SUMS.csv` interno é idêntico byte a byte ao `.manifest.csv` externo e não lista a si mesmo. `WWECollection.exe` tem `1965DFCD…8B73` e `Collection.exe` tem `250F2AEB…864F`. Não há capas, fundos, ports, mídia, logs nem configs. Recusas testadas: repetir o comando com a saída existente e usar uma cópia de staging com `Collection.exe` alterado (hash divergente), ambas sem gerar arquivo.
- **Fumaça da interface.** O ZIP foi extraído em `out/full-ui-r2-smoke`. `WWECollection.exe` abriu a janela "WWE SmackDown vs. Raw Collection", ficou 8 s aberto, recebeu fechamento da janela e saiu com código 0. Na abertura criou `WWECollection.ini` e baixou as quatro capas para `covers/` dessa cópia, comportamento já documentado. Nenhum jogo foi iniciado.
- **Atualizador em cópia isolada.** O ZIP anterior `Collection-Windows-x64-v0_1_0-full-ui.zip` foi extraído em `out/full-ui-r2-update-test`, com um `WWECollection.ini` e uma pasta `covers/` falsos. Resultados: SHA-256 errado recusado com "SHA-256 do pacote incorreto." e nada alterado; atualização para o r2 com os 26 arquivos conferidos contra o manifesto r2 e nenhuma pasta temporária restante; ini e covers com os mesmos hashes; `-Rollback` com os 25 arquivos de volta aos hashes do manifesto anterior, `Update-Collection.ps1` (novo no r2) removido e ini e covers intactos; um segundo `-Rollback` foi recusado por falta de backup pendente.
- **Recusa com a coleção aberta.** Com `WWECollection.exe` aberto em `out/full-ui-r2-smoke`, a atualização e o rollback foram recusados com a mensagem do PID. Nenhum backup foi criado.
- **Não testado.** O caminho `-Port2011` não mudou e não foi repetido. `packaging/test-profiles-update.ps1` não foi executado, porque exige o build Release do launcher. O atualizador mantém compatibilidade com `manifest.json` para esse teste, mas essa compatibilidade não foi exercitada. Uma falha real no meio da troca, com restauração automática, também não foi simulada.

> **Nota de 30/11/2026:** a seção logo abaixo valida a edição reduzida (`Collection.exe`, ZIP `final-review-r2`), que não será publicada. A validação do pacote válido da 0.1.0, com `WWECollection.exe`, está em "Revisão da Collection completa" e "Validação do ZIP final".

## Revisão final de aceitação — launcher 0.1.0

- O ZIP final de revisão `out/Collection-Windows-x64-v0_1_0-final-review-r2.zip` foi extraído em `out/acceptance-clean-final-review-r2`; o arquivo de configuração não existia antes da primeira execução. `Collection.exe --check` retornou 0, a janela abriu sem `Collection.ini`, recebeu `WM_CLOSE` e encerrou com código 0.
- O PE importou apenas APIs de Windows (`ole32`, `shell32`, `user32`, `gdi32`, `xinput1_4`, `advapi32`, `kernel32`); o runtime C/C++ estático não precisou de DLLs distribuídas. O SHA-256 do `Collection.exe` no pacote coincide com o binário Release que foi usado nos testes reais.
- A cópia isolada de execução foi criada em `out/acceptance-0.1.0-20261130` a partir do candidato anterior e de ports privados já instalados em `out/Collection-local`. `Collection.ini` foi criado apenas nessa cópia. Foram excluídos TOMLs/configuração de origem, logs, saves, perfis, `Saves`, `UserData`, mods e dados pessoais. `pipelines.bin` foi copiado para a cópia privada e podia ser atualizado somente nela; portanto, os boots foram com caches aquecidos. Os três ISOs 2008–2010 foram referenciados por caminho e somente lidos; o port 2011 recebeu uma cópia privada dos dados, sem identidade ou saves de origem.
- Os testes rejeitaram pasta inexistente para port 2008 (código 4), ISO ausente (código 3) e pasta 2008 usada como port 2010 (código 4). Cadastro válido dos quatro executáveis e `--check`/identificação das mídias retornaram 0: XEX/media IDs 2008–2010 e XEX/CRC do `default.xex` 2011.
- Pela janela Win32 entregue, foram selecionados os quatro anos e acionado **Jogar**. Cada port abriu sua janela, permaneceu por 20 s, registrou inicialização do renderer, fechou pela mensagem da janela com código 0 e devolveu o launcher visível/restaurado. Sessões: `out/acceptance-0.1.0-20261130/logs/2008/20261130-092256-11792-63149921`, `.../2009/20261130-092317-11792-63170906`, `.../2010/20261130-092338-11792-63191843`, `.../2011/20261130-092359-11792-63212843`. Os ports 2008–2010 registraram D3D12 com GPU guest null usada para sincronização enquanto o app renderiza; 2011 registrou o renderer nativo principal.
- A cobertura chegou à inicialização gráfica e ao retorno ao launcher. Não foram simulados controles, navegados menus de jogo nem criados/carregados saves; não classificar isso como teste completo de gameplay.
- `packaging/test.ps1` passou após exigir README PT-BR/EN, licença do projeto, aviso COGBox MIT, MIT do miniz com Martin Raiber, Unlicense, pin do COGBox, ausência de ports/DLLs/mídia, integridade do manifesto e rejeição de caminhos de ZIP inseguros.
- O ZIP final tem oito arquivos listados no manifesto, hashes e tamanhos conferidos diretamente no arquivo, nenhum arquivo pessoal/mídia/temporário, zero ocorrências dos caminhos locais da raiz do projeto e da pasta dos ports, tamanho compactado de 391.999 bytes e SHA-256 `60E6D4F98E6A613A8E79C612293730E15D4C2E062018725D487E9B6B9CB7699F`. A extração limpa abriu e encerrou a interface sem `Collection.ini` preexistente.
- A interface 0.1.0 foi documentada como gerenciador Win32 reduzido, sem carrossel/artes/oito páginas/perfil visual/overlay da Etapa 4.1. A interface completa e o checkpoint continuam privados e preservados. O ZIP candidato anterior não foi sobrescrito.
## Encerramento técnico da ETAPA 4.1 — 30/11/2026

- O manifesto `out/stage4.1/artes-aprovadas.sha256.csv` registra as oito imagens decodificadas e seus hashes. Os oito hashes conferiram na montagem, na fixture e na restauração.
- `out/stage4.1/validacao-fechamento/capturas.csv` registra 20 capturas, todas com saída 0. A inspeção de `carrossel-e-transicoes.png` confirmou fundo e capa de cada título. Quatro cliques na capa adjacente confirmaram a sequência 2008 → 2009 → 2010 → 2011 → 2008, com comparação por pixels em `transicoes.csv`. A fixture reabriu em tela cheia a 1920×1080 e voltou à janela pelo mesmo atalho.
- As oito abas retornaram o índice esperado. O popup de perfil abriu com as artes finais e a persistência de nome e avatar reaproveita a validação anterior do mesmo executável. A montagem aprovada não foi usada para gravar estado de teste.
- `protecao-cache.csv` registra oito recusas de substituição pelo mesmo `MoveFileExW` usado na publicação de cache, com SHA-256 intacto. A preparação pelo script passou no modo somente preparação.
- `binarios.csv` registra 42 verificações de SHA-256 com referências históricas. Os resultados D3D12 e Vulkan de 2008–2010, menu nativo 2011, controles, desempenho e estabilidade foram reaproveitados. Não houve recompilação nem repetição de partidas.
- O ZIP foi extraído em diretório novo. Os 98 arquivos do manifesto interno foram verificados, as proteções das artes foram reaplicadas e o launcher restaurado capturou a biblioteca com saída 0 em `restaurado.png`. O teste de restauração abrange artefatos e abertura do frontend. As sessões em jogo continuam cobertas pelas validações anteriores com mídia local.


## Revisão definitiva da ETAPA 4.1

A retomada conferiu os artefatos existentes. 2008, 2009 e 2010 Vulkan têm `exit_code=0` e `menu.png` em `out/stage4.1/validacao-vulkan-<ano>`. Os SHA-256 das variantes em `preview-definitiva` conferem com o binário relinkado de 2008 e com a evidência de 2009/2010. A automação usou o gancho de captura e não mede hotplug físico. O 2011 segue pela rota nativa já validada.

A fixture inédita `out/stage4.1/validacao-fundos-fixture/results.csv` carregou fundos sintéticos 1920×1080 no candidato exato, em janela 1280×800. Em 2008 o PNG vermelho venceu o JPEG azul. 2009–2011 carregaram os respectivos JPEG. A amostragem RGB de (1000,180) e a saída 0 confirmaram 4/4. A fixture não usa mídia ou saves e não mede o enquadramento das futuras artes. `out/stage4.1/capturas-definitiva/comparativo-cogbox-wwe.png` reúne as capturas existentes de carrossel e gráficos em resolução equivalente, com catálogo sintético na referência e cache de capas no candidato.


As capturas em `out/stage4.1/capturas-definitiva` mostram as quatro artes do cache local ligadas ao carrossel e às páginas, oito abas e os popups de nome, avatar e gerenciamento. `test-perfil-definitivo.ps1` selecionou o perfil sintético pelo backend, salvou nome e avatar pelo popup, reabriu a biblioteca e confirmou que o hash de `Collection.ini` e a árvore de saves permaneceram intactos. Resultado em `out/stage4.1/validacao-perfil-definitiva/result.txt`. O Vulkan 2008 aprovado anteriormente não foi repetido. O check de mídia da montagem retornou 0 nos quatro títulos. Os novos Vulkan 2009 e 2010 abriram o menu pelo gancho de captura com ISO em leitura e saíram com código 0. As capturas foram inspecionadas. O SHA-256 de cada executável validado confere com preview-definitiva. Consulte out/stage4.1/vulkan-definitiva.csv. Nenhuma reconexão física foi simulada nessa rodada.

## Revisão visual da ETAPA 4.1

`out/stage4.1/capturas-revisao/wwe.csv` registra 16 capturas. Há carrossel e página Gráficos para cada título em 1280×800 e as oito categorias em 1024×768. O perfil foi reposicionado após detectar sobreposição com os botões do cabeçalho. A revisão usa fundos desenhados pelo código local e reaproveita a transição do carrossel.

O WWE 2008 Vulkan revisado inicializou com a ISO em leitura, apresentou o menu com a identidade dos D3D12 e encerrou com código 0. Captura, log e resultado em `out/stage4.1/validacao-vulkan-2008/`. A abertura do menu usou o gancho de captura existente. A rodada não repetiu a validação de controle físico de etapas anteriores. Os resultados Vulkan 2009/2010 foram concluídos na revisão definitiva acima. A aprovação foi registrada no encerramento acima.

## Validação da ETAPA 4.1

- Launcher candidato, comparação com o COGBox original em 1280×800 e capturas WWE em 1024×768, 1280×720, 1280×800 e 1600×900. A referência COGBox usa os fontes fixados, com catálogo sintético para mostrar o carrossel sem mídia Gears. A montagem passou clique na aba, Page Down e RB de um controle SDL virtual. A alteração para tela cheia foi gravada no INI privado, confirmada ao reabrir em 1920×1080 e revertida para janela. Planilhas e imagens em `out/stage4.1/capturas/`.
- A montagem `preview` passou `WWECollection.exe --check <ano>` nos quatro jogos. Os D3D12 2008–2010 revisados abriram pelo frontend com mídia real, saíram com código 0 e voltaram ao carrossel. Os hashes de `validacao-legados-20261129-170709/results.csv` conferem com a montagem. As imagens dessa primeira rodada registram o renderer, pois F1 enviado pela automação não abriu o menu.
- A rodada `validacao-legados-fixture-20261129-170914` capturou os três overlays revisados e registrou saída 0. O 2008 usou o candidato exato com o gancho de captura já existente. O 2009 e o 2010 usaram executáveis de teste com abertura programada do menu. As capturas comprovam desenho e legibilidade. As sessões não exercitaram o acionamento físico do menu nem hotplug.
- No 2011, o candidato exato abriu o menu pela rota nativa com entrada roteirizada, navegou para Configurações do port, gravou `vsync = false` no TOML privado, voltou à tela do jogo e encerrou com código 0. Capturas e log em `out/stage4.1/validacao-menu-2011-0bef58032dc1424badb398c44ea0f93b/`.

A mudança nos D3D12 foi de apresentação. Os executáveis Vulkan legados da ETAPA 3 ainda usam a apresentação anterior. Os testes históricos de cache de capas, perfis, saves, atualização e reconexão física continuam valendo para os contratos reaproveitados. A 4.1 acrescentou verificações de interface e integração, sem repetir os ensaios longos.


## Aceite da ETAPA 3 — 29/11/2026

O usuário confirmou a conclusão dos testes físicos durante a pausa. Os registros disponíveis identificam os executáveis abaixo. Não foi localizado um log posterior que vincule os novos testes físicos aos três binários corrigidos. O aceite reúne a confirmação manual de controle e a evidência automatizada de encerramento e retorno nas builds corrigidas.

| Título | Evidência física registrada | Evidência técnica de encerramento |
| --- | --- | --- |
| 2008 | Reconexão em `20261129-115416-9336-45249015` com `candidate/ports/2008/svr2008.exe` de 53.698.560 bytes, tamanho do readback anterior à correção. A sessão corrigida `20261129-120955-5380-46188125` registrou o DualShock conectado e saída 0. | `20261129-161829-1468-1683406`: D3D12 corrigido, saída 0 e captura do carrossel. |
| 2009 | Reconexão em `20261129-115911-2396-45543937`, com `baseline/ports/2009/svr2009.exe`. | `20261129-161844-2724-1698453`: D3D12 corrigido, saída 0 e captura do carrossel. |
| 2010 | Reconexão em `20261129-120155-3248-45708187`, com `baseline/ports/2010/svr2010.exe`. | `20261129-161858-14248-1712609`: D3D12 corrigido, saída 0 e captura do carrossel. |
| 2011 | Reconexão física no jogador 1 e saída 0 em `20261129-120336-9520-45809046`, com `baseline/ports/2011/svr2011.exe`. | Sessão física reaproveitada. |

A automação de 2008–2010 clicou em **Jogar** no carrossel, observou a renderização no jogo real, solicitou o fechamento da janela e verificou a saída do filho e a captura da biblioteca. Cada ISO permaneceu aberta em leitura. Caminhos, SHA-256, sessões e capturas constam de `out/stage3/stage3-close-automation/`. Os três EXEs correspondem aos builds de `port<ano>-input-shutdown`. O ensaio automatizado cobriu encerramento e retorno, sem simular hotplug. Os resultados anteriores de estabilidade, cache e readback foram reaproveitados.

## Histórico da reconexão física na montagem candidata

No encerramento seguro, o primeiro reteste corrigido do 2008, sessão `20261129-120955-5380-46188125`, saiu com código 0 após 63 s com o DualShock detectado. Essa sessão ainda não registrou remoção nem reconexão. Falta validar a sequência combinada no 2008 corrigido. O 2009 e o 2010 corrigidos aguardam reteste. Os resultados anteriores de reconexão continuam válidos para as composições observadas, e o 2011 passou também no encerramento.

O 2011 registrou o DualShock 4 como P1, a substituição temporária por teclado durante a desconexão e `PS4 Controller connected - player 1` na reconexão. O usuário confirmou a retomada da entrada. Saída 0 na sessão `20261129-120336-9520-45809046`.

O usuário confirmou movimento e pausa após reconectar o DualShock 4 no 2008, 2009 e 2010. Nos três logs, o SDL registrou a saída do dispositivo 1 e a entrada do dispositivo 2 no ordinal 0. Sessões `20261129-115416-9336-45249015`, `20261129-115911-2396-45543937` e `20261129-120155-3248-45708187` em `out/stage3/integration-candidate/logs`. Ao fechar, os três processos retornaram `0xc0000005`. Nos RVAs `0x11609`, `0x15d4c` e `0x165d9`, respectivamente, a instrução que falhou lia `WantCaptureMouse` no callback ativo de entrada. Os binários D3D12 corrigidos aguardam reteste físico e encerramento.

## Retomada da ETAPA 3 em 29/11/2026

O XInput devolveu 1167 nos quatro slots. A reconexão física ainda requer observar o controle em jogo. Os hashes da r6, do ZIP da ETAPA 2 e do launcher aprovado coincidiram com a auditoria. Os cinco clones estão limpos nos commits fixados.

Na calibração do 2010 em D:, o primeiro comando passou somente a primeira entrada ao PowerShell filho. O log registrou quatro pressões e a captura ficou no tutorial. A segunda execução recebeu 38 pressões e chegou à seleção dos lutadores. Faltavam confirmações depois da seleção. Ambas encerraram normalmente. A rota revisada está em `out/stage3/measure-2010-restarts.ps1`, com a sequência registrada em `conditions.json` por execução.

A releitura dos CSVs anteriores com janelas iguais de 18 s confirmou, no 2008 candidato, memória privada de 1.297,0 → 1.362,8 MiB e residente de 1.293,8 → 1.297,7 MiB. No 2010 histórico, memória privada de 1.481,9 → 1.483,2 MiB e residente de 1.323,7 → 1.328,8 MiB. As janelas começam em 145/215 s no 2008 e 82/145 s no 2010. A diferença entre memória privada e residente no 2008 orienta a investigação de memória comprometida. A atribuição a um alocador requer amostras adicionais.

No 2010 aquecido em D:, Cena e Orton chegaram à arena SummerSlam. O nome no avental do ringue identifica o cenário. As capturas de 179–186 s confirmam pausa, escolha de **Restart Match** e confirmação em **Yes**. As capturas de 207 e 228 s mostram a luta novamente na arena. Nas janelas de 135–153 e 208–226 s, a mediana privada passou de 1.482,5 para 1.485,8 MiB e a residente de 1.344,1 para 1.349,8 MiB. Saída 0 em 230 s. Dados em `out/stage3/measure-baseline-20261129-105519/2010`.

O 2010 frio passou duas vezes por **Restart Match** e retornou à SummerSlam. Os pares 186/207 s e 256/259 s registram as transições. Nas três janelas de 18 s iniciadas em 135, 208 e 282 s, as medianas foram 1.484,0 → 1.485,3 → 1.487,5 MiB de memória privada e 1.344,9 → 1.350,0 → 1.353,2 MiB de memória residente. Saída 0 após 305 s. Dados em `out/stage3/measure-baseline-20261129-105911/2010`.

| Métrica do 2010 na SummerSlam | Frio | Aquecido |
|---|---:|---:|
| Pipelines gravados na abertura | 0 | 169 |
| Compilações na thread de render até 172 s | 149 | 1 |
| Primeira janela | 683 ms | 600 ms |
| Quadros acima de 22 ms em quatro janelas de cerca de 10 s, até 172 s | 66 | 6 |
| Pior quadro dessas quatro janelas | 150,9 ms | 32,4 ms |
| CPU por segundo de luta em 135–153 s | 1,958 s | 1,429 s |
| Memória privada mediana em 135–153 s | 1.484,0 MiB | 1.482,5 MiB |

Ambas as rodadas usaram o mesmo executável, TOML, D3D12, perfil inicial, mídia em D: e entradas roteirizadas até o primeiro reinício. O 2010 frio detectou um controle PS4 no início e registrou sua remoção por SDL cerca de 143 s depois. Os lutadores reagiram de forma diferente durante a luta. O efeito observado de reuso de PSO sustenta manter o cache por título. As diferenças de fluidez, CPU, tempo de janela e VRAM global permanecem indicativas devido a essas variações e à amostra única por condição.

No 2011, a rota com o driver roteirizado em P1 abriu a pausa e confirmou dois reinícios da luta Cena × Orton na arena 11. Os registros de liberação do heap de modelos e de início da gravação de replay se repetiram depois de cada confirmação. Nas janelas de 18 s iniciadas em 76, 126 e 176 s, as medianas privadas foram 1.709,2 → 1.719,9 → 1.721,7 MiB e as residentes 1.276,0 → 1.288,4 → 1.290,7 MiB. Nas amostras finais, o log nativo registrou 382 MB de memória física do guest, 380 MB de VRAM do processo e cerca de 60 FPS. Saída 0 após aproximadamente 207 s. Coleta em `out/stage3/2011-match-20261129-110419`. O controle de P1 foi virtual.

O 2008 candidato voltou duas vezes à mesma arena e encerrou com código 0 após 305 s. As capturas de 183/195/220 s e 253/265/290 s mostram confirmação, carregamento e luta. Nas janelas de 12 s iniciadas em 159, 226 e 291 s, a memória privada mediana foi 1.362,0 → 1.365,0 → 1.365,0 MiB e a residente 1.296,8 → 1.301,4 → 1.303,1 MiB. O CSV registrou um degrau de 64,8 MiB antes do primeiro combate, aos 144,4 s. O mapa de regiões classificou os bytes comprometidos em MEM_PRIVATE em aproximadamente 1.293,3 → 1.297,9 → 1.297,9 MiB, com os totais de MEM_MAPPED e MEM_IMAGE constantes nas três sondagens. Dados em `out/stage3/measure-candidate-20261129-111022/2008`.

O 2009 em D: voltou duas vezes à Armageddon, em luta Triple H × Undertaker, com saída 0 após 305 s. Nas janelas de 18 s iniciadas em 138, 220 e 280 s, as medianas privadas foram 1.312,1 → 1.317,4 → 1.382,1 MiB e as residentes 1.295,4 → 1.303,2 → 1.304,3 MiB. O degrau de 64,7 MiB foi registrado aos 238,7 s durante a segunda luta, antes de abrir o menu do segundo reinício. Na mesma vizinhança, o log registrou dois novos alvos de 160×90 e compilações de PSO. A origem exige mais evidência. Dados em `out/stage3/measure-baseline-20261129-111530/2009`.

O ensaio prolongado do 2009 repetiu Triple H × Undertaker quatro vezes pelo **Restart Match** na Backlash e encerrou com código 0 após 435 s. As capturas de 183/195, 253/265, 320/335 e 390/405 s mostram as transições. Em cinco janelas de 18 s a memória privada foi 1.376,5 → 1.378,2 → 1.382,7 → 1.382,7 → 1.382,7 MiB. As janelas iniciaram em 138, 220, 280, 340 e 414 s. As seis regiões privadas de 64 MiB mantiveram as mesmas bases em todas as 18 sondagens de 85 a 425 s. A memória compartilhada WDDM passou de 121,3 para 185,3 MiB no carregamento inicial e fechou em 186,7 MiB. A dedicada ficou perto de 421,5 MiB durante os reinícios. O degrau durante a luta observado na Armageddon não se repetiu nos quatro ciclos da Backlash. Dados em `out/stage3/measure-baseline-20261129-112156/2009`.

A montagem candidata inicializou em 1280×800 com os três handles de mídia em leitura e produziu o terceiro quadro. O launcher encerrou com código 0. Foto em `out/stage3/candidate-readonly-media-smoke.bmp`. O ensaio cobre a abertura da montagem e a proteção das ISOs.

A inicialização do launcher foi medida com quatro capas sintéticas iguais nas duas variantes e a janela de 1280×800. Em seis pares alternados após o aquecimento, o arquivo do terceiro quadro ficou completo em mediana de 625,5 ms na referência e 627,5 ms no candidato. A primeira janela registrou 15,0 e 13,5 ms, respectivamente, com sondagem de aproximadamente 10 ms. Os 14 processos incluindo aquecimento saíram com código 0. O teste cobre inicialização, desenho e gravação da captura. A diferença ficou dentro da variação entre amostras. Dados em `out/stage3/launcher-startup-20261129-111011/results.csv`.

Os CSVs anteriores permitem comparar janelas de luta de 18 s na mesma arena por título. O 2008 compara o readback original e o candidato. Os demais comparam o cache inicial com o reaproveitado. O par do 2009 foi coletado antes da mudança de mídia para D: e ambos os lados daquele par usaram C:.

| Título | Início da janela | CPU por segundo de luta | Residente mediana | Privada mediana |
|---|---:|---:|---:|---:|
| 2008 | 145 s | 1,998 → 1,932 s | 1.292,3 → 1.292,0 MiB | 1.296,6 → 1.293,1 MiB |
| 2009 | 104 s | 1,619 → 1,675 s | 1.289,0 → 1.290,0 MiB | 1.375,7 → 1.311,1 MiB |
| 2010 | 135 s | 1,958 → 1,429 s | 1.344,9 → 1.344,1 MiB | 1.484,0 → 1.482,5 MiB |
| 2011 | 104 s | 2,081 → 1,696 s | 1.312,2 → 1.318,3 MiB | 1.854,2 → 1.853,7 MiB |

Os pares têm uma execução por condição e estados de luta variáveis. Eles quantificam as amostras e orientam a investigação de memória. A atribuição de ganho fica restrita às regiões instrumentadas e ao trabalho de compilação contado no log.

## Verificação da consolidação de mídia

Os pares C:/D: de 2009 e 2010 coincidiram por SHA-256. Após o redirecionamento, os launchers das sete montagens aprovaram `--check` para os dois títulos. Os boots privados anteriores em D: inicializaram D3D12 e encerraram com código 0 mantendo as ISOs protegidas por leitura durante a execução. As cópias de C: foram removidas após essas verificações. Evidências em `out/iso-direct-evidence` e `out/storage-validation-89da6a544be14c178cff4abd2bf1c7d1/iso-validation.json`.

## ETAPA 3 — Medições instrumentadas

Os quatro ensaios prolongados encerraram com código 0. O 2008 chegou ao menu de revanche, o 2009 mostrou a arena e dicas de controle, o 2010 registrou o percurso roteirizado em arena e o 2011 teve 250 s de observação depois da seleção dos lutadores. As medianas de memória privada nas duas janelas finais separadas foram 1.300,8 → 1.367,4 MiB no 2008, 1.314,2 → 1.314,2 MiB no 2009, 1.492,8 → 1.492,8 MiB no 2010 e 1.858,7 → 1.867,6 MiB no 2011. Os intervalos incluem estados distintos do jogo. Um ciclo isolado não permite inferir vazamento. Consulte `out/stage3/stress-summary.json` e `stress-<ano>.log`.

O candidato de readback D3D12 do 2008 passou em 1.944 comparações sintéticas com bytes iguais, incluindo swizzles, modos endian, pitch e offsets. A mediana da rotina CPU isolada foi de 27,175 → 5,968 ms para 1280×720 e de 27,870 → 13,530 ms de 1920×1080 para 1280×720. No teste em jogo de 170 s, o candidato do 2008 chegou à arena e encerrou com código 0. Dois readbacks de 1280×720, swizzle 0x60A e endian 2, ocorreram nas mesmas texturas e passaram de 90,4 para 48,8 ms e de 43,7 para 30,8 ms. Outro readback de abertura, com swizzle 0xA0A, passou de 39,9 para 50,0 ms. O pior quadro registrado foi 295,2 → 232,7 ms, em uma amostra por variante e com caches do sistema em estados diferentes. Dados em `out/stage3/readback-comparison.json`. Evidência sintética em `out/stage3/port2008-native-candidate/verify-readback.log`. Nos CSVs do mesmo percurso, perto de 165 s, a CPU acumulada foi de 194,609 → 194,719 s, a RAM residente de 1.293,4 → 1.293,2 MiB e a memória privada de 1.296,9 → 1.293,6 MiB. A medição não demonstra redução material no consumo agregado.


O candidato do 2008 também encerrou normalmente após 365 s. Pico residente de 1.325,7 MiB e pico de memória privada de 1.376,8 MiB. A captura de 355 s mostra a luta em curso. O comando temporizado da revanche não comprovou um segundo carregamento. Dados e capturas em `out/stage3/measure-candidate-20261128-214809`.

### Comparação por título

| Jogo | Evidência antes → depois no motor | Retorno sintético da biblioteca |
|---|---|---:|
| 2008 | Readbacks equivalentes de arena 90,4 → 48,8 ms e 43,7 → 30,8 ms. Cache de arena com 9 → 2 compilações na thread de render. | 43,33 → 6,60 ms |
| 2009 | Cache de 5 → 133 pipelines, com 128 → 0 compilações na thread de render no percurso comparado. Aproximadamente 60 apresentações/s nas duas condições. | 34,88 → 6,06 ms |
| 2010 | SummerSlam em D:, cache de 0 → 169 pipelines e 149 → 1 compilações na thread de render até 172 s. O ensaio anterior de 13 → 3 usou arenas diferentes. | 28,88 → 5,57 ms |
| 2011 | Cache frio → quente na mesma arena. Tempo de compilação de pipelines 953 → 141 ms nos primeiros 20 s. Menor FPS por janela 50,5 → 58,0 e mediana dos p99 27,15 → 23,20 ms no mesmo recorte. | 25,89 → 7,41 ms |

A coluna de retorno mede a gravação de LastPlayed após a saída do processo sintético. Ganhos de inicialização e de CPU, RAM ou VRAM ainda não foram demonstrados de forma pareada para os quatro títulos.

Na referência do 2010, o teste temporizado abriu a confirmação de **Restart Match** aos 113 s e voltou à mesma arena aos 130 s. A mediana de memória privada nas janelas de 82–100 s e 145–190 s foi de 1.481,9 → 1.483,2 MiB. Saída 0 após 198 s, pico privado de 1.497,4 MiB. Evidências em `out/stage3/restart-2010.log` e `out/stage3/measure-baseline-20261128-215610/2010`. Esse percurso cobre uma transição.

No candidato do 2008, as capturas de 179, 195 e 225 s mostram confirmação, carregamento e luta na mesma arena. A mediana de memória privada nas janelas de 140–166 s e 210–235 s foi de 1.297,0 → 1.362,8 MiB. Saída 0 após 245 s, pico privado de 1.362,9 MiB. Uma transição deixou um platô maior e requer mais ciclos para distinguir retenção de cache de crescimento persistente. Evidências em `out/stage3/restart-2008.log` e `out/stage3/measure-candidate-20261128-215930/2008`.

O launcher candidato também abriu o motor D3D12 otimizado do 2008 pelo botão **Jogar**, observou o renderer, recebeu a saída 0 e redesenhou a biblioteca. Evidências em `out/stage3/integration-readback-2008`.

No 2011 com cache quente reutilizado, a luta entre CPUs chegou aos marcadores de finalização e ao replay. O processo saiu com código 0 após 364,5 s observados, dos quais 310 s após a seleção. As capturas confirmam luta ativa e replay, e o log registra o fim às 22:10:12. O comando virtual START durante a luta foi recebido pelo driver, mas o menu de pausa não apareceu. A rodada cobre uma luta completa. O segundo carregamento continua pendente. Dados em `out/stage3/2011-match-20261128-220429` e `out/stage3/restart-2011.log`.

Ambiente com GTX 1060 6 GiB, driver 582.78, D3D12 e configurações preservadas. O processo foi amostrado a cada 400 ms no ensaio curto. VRAM do ensaio curto é a leitura global da GPU antes e durante a sessão, sujeita à atividade do desktop. CPU é tempo acumulado do processo. Janela e renderer pronto são eventos distintos. O teste do 2008 sem ISO foi descartado e repetido apenas para esse título com a ISO original em leitura. O 2008 usa D: e os demais usam a mídia disponível em C:.

| Título | Primeira janela | CPU acumulada | Pico de RAM residente | Pico de memória privada | VRAM global antes → durante | Encerramento | Apresentações observadas |
|---|---:|---:|---:|---:|---:|---:|---|
| 2008 | 59 ms | 22,531 s | 742 MiB | 996,6 MiB | 1.112 → 1.303 MiB | 162 ms | 58,3 e 60,0/s |
| 2009 | 276 ms | 11,078 s | 694,1 MiB | 992 MiB | 1.165 → 1.461 MiB | 364 ms | 57,9/s |
| 2010 | 366 ms | 21,656 s | 831,1 MiB | 1.094,4 MiB | 1.273 → 1.445 MiB | 165 ms | 58,0/s |
| 2011 | 443 ms | 7,703 s | 887,4 MiB | 1.514,1 MiB | 1.258 → 1.507 MiB | 290 ms | Medianas de quadro de 16,5–16,6 ms nas janelas registradas |

Fontes brutas em `out/stage3/measure-baseline-20261128-163541` e `measure-baseline-20261128-163746`. Todos os quatro processos válidos saíram com código 0. O ensaio curto mede inicialização e apresentação, com cenas potencialmente diferentes entre títulos.

O candidato preserva a textura de capa enquanto os arquivos e a ordem de prioridade permanecerem iguais. Em 80 atualizações da biblioteca por variante, mediana de 18,707 ms para 0,661 ms e p95 de 21,755 ms para 1,003 ms. Cinco pixels da capa foram iguais entre referência e candidato. Amostras em `out/stage3/bench-before` e `bench-after`. O tempo cobre a rotina de capas, excluindo foco do Windows e apresentação.

A fixture clicou em **Jogar**, retornou ao carrossel e verificou registro de saída/LastPlayed por título. Mede o intervalo entre a gravação imediatamente antes de sair do backend sintético e a primeira persistência de LastPlayed no launcher.

| Título | Antes | Candidato |
|---|---:|---:|
| 2008 | 43,33 ms | 6,60 ms |
| 2009 | 34,88 ms | 6,06 ms |
| 2010 | 28,88 ms | 5,57 ms |
| 2011 | 25,89 ms | 7,41 ms |

Resultados em `out/stage3/return-fixture-20261128-164413/results.csv`. A captura registra a biblioteca após saída. A carga sintética mede o supervisor e o retorno, sem passar pelo motor dos jogos.

No 2011, sem mudar executável, shader pack ou configuração, reusar o cache D3D12 de 7 KiB do ensaio frio registrou renderer pronto em 4.246 ms contra 5.053 ms no ensaio frio. Há uma amostra por condição, com resolução de aproximadamente 400 ms e o cache de arquivos do sistema em estado diferente. Os p99 de três janelas foram 18,9/19,6/18,7 ms no frio e 18,6/18,1/18,3 ms no quente. Nenhuma melhoria de código do renderer foi inferida desse ensaio. Logs em `out/stage3/measure-baseline-20261128-164429` e no ensaio frio já citado.

O ensaio roteirizado do 2011 encerrou com código 0. Nos recortes finais de gameplay, o renderer registrou cerca de 60 FPS, RAM de 1.312 MB, memória privada de 1.854 MB, VRAM do processo de 444 MB e CPU de 12–14% do total em amostras finais. O início da entrada na arena registrou 746 ms em construção de pipelines dentro de um intervalo de 5 s, enquanto os intervalos finais registraram 0 ms. A memória atingiu um platô na cena observada. O ensaio cobre uma sessão e não permite excluir vazamentos entre várias partidas. Veja `out/stage3/2011-match`.

O ensaio de 98 s de 2008–2010 encerrou os três processos com código 0. As capturas situam 2008 e 2009 na escolha de armazenamento e 2010 na seleção de personagens. No 2008, houve janelas de 59,8–60,0 apresentações/s com verificações de textura de 2,5–2,7 ms por quadro nas últimas janelas. No 2009, um quadro de 132,1 ms incluiu espera de GPU de 121,3 ms. Outro quadro de 140,8 ms ficou fora das regiões instrumentadas. No 2010, um quadro de 546,2 ms na transição teve 0 ms de compilação de pipelines e aproximadamente 0,1 ms de desenho instrumentado. Depois, a seleção reportou cerca de 600 quadros por janela de 10 s. Esses picos requerem correlação com as transições e não justificam alterar o pipeline de GPU ou o cache de textura isoladamente. Logs e capturas em `out/stage3/measure-baseline-20261128-164703`.

O ensaio de arena do 2011 foi repetido uma vez com o cache D3D12 de 362 KiB da partida anterior. Após a seleção dos mesmos lutadores, nas janelas registradas nos primeiros 20 s o tempo acumulado de compilação de pipelines foi de 953 para 141 ms. A pior janela de compilação passou de 746 para 110 ms. O menor valor de FPS por janela passou de 50,5 para 58,0 e a mediana dos p99 dessas janelas passou de 27,15 para 23,20 ms. Nos 65 s seguintes, a mediana dos p99 foi de 20,2 para 19,2 ms. Os dois ensaios encerraram com código 0. É uma comparação pareada de cache no mesmo binário e hardware, com resultados e amostras em `out/stage3/2011-cold-warm.json`, `2011-match` e `2011-match-20261128-170343`.

A montagem candidata abriu os quatro jogos reais por **Jogar**. O renderer foi observado, cada processo aceitou o fechamento pela janela com código 0 e a biblioteca voltou a ser desenhada. A associação do 2008 usou a ISO original em leitura. A cópia do 2011 usou executável e configuração privados, com a pasta de mídia apontada por ambiente. Logs e capturas em `out/stage3/integration-candidate`. Os quatro engines são os binários aprovados da ETAPA 2.

No roteiro de 125 s, o 2009 chegou à luta. A captura em 118 s mostra a arena com os lutadores em ação. As últimas janelas de 10 s registraram 601, 598, 600 e 600 quadros, com 0, 4, 1 e 2 quadros acima de 22 ms. O processo encerrou com código 0. O cache privado de pipelines cresceu de 328 bytes do marco para 20.764 bytes após as rodadas. O cache do marco manteve o mesmo arquivo. O 2008 ultrapassou a confirmação de armazenamento e chegou à tela **Tutorial Movies**, com encerramento normal. Esses dois testes estão em `out/stage3/measure-baseline-20261128-165627`.

No roteiro de 125 s do 2010, o jogo chegou à arena e respondeu ao comando de pausa. Nas últimas quatro janelas de 10 s, houve 599, 599, 598 e 596 quadros, com 1, 3, 5 e 9 quadros acima de 22 ms. O pico de RAM residente foi 1.331,5 MiB e a saída foi 0. Capturas e logs em `out/stage3/measure-baseline-20261128-170039`.

A fixture de controle virtual executou o loop SDL do launcher candidato, observou a transição conectado → desconectado → conectado e confirmou um novo identificador na reconexão. Registros em `out/stage3/controller-fixture/pad-report.txt.events`. A importação de uma capa sintética manteve a precedência sobre o cache e apareceu na biblioteca na mesma abertura. Captura em `out/stage3/cover-change-fixture/changed.bmp`.

Uma sessão de 170 s do 2008, com o mesmo roteiro de entrada e o cache atualizado, chegou à luta John Cena × Randy Orton. A captura aos 145 s confirma gameplay, separando esse resultado das tentativas anteriores na seleção de armazenamento e no tutorial. Evidências em `out/stage3/measure-baseline-20261128-171019/2008`.

O 2009 repetiu o roteiro de 125 s com os 133 pipelines aprendidos na cópia privada. As compilações registradas na thread de render passaram de 128, com 5 pipelines disponíveis na abertura do primeiro ensaio, para 0 no segundo. Ambos chegaram à mesma arena e saíram com código 0. As janelas finais ficaram próximas de 60 apresentações/s, com variações de cena durante a partida. A medição comprova o reuso do cache nessa rota. Logs em `out/stage3/measure-baseline-20261128-165627/2009` e `measure-baseline-20261128-170811/2009`.

Comparação do cache de pipelines do 2008–2010 no mesmo binário, D3D12 e roteiro temporal por título. O jogo controla as escolhas de arena e a evolução dos lutadores. No 2010, as capturas mostram arenas distintas nas duas rodadas. Por isso, os números daquele título descrevem cada execução e não isolam o efeito do cache.

| Título | Caminho de referência | Caminho com cache ampliado | Pipelines na abertura | Compilações registradas na thread de render |
|---|---|---|---:|---:|
| 2008 | `measure-baseline-20261128-170604` | `measure-baseline-20261128-171019` | 164 → 171 | 9 → 2 |
| 2009 | `measure-baseline-20261128-165627` | `measure-baseline-20261128-170811` | 5 → 133 | 128 → 0 |
| 2010 | `measure-baseline-20261128-170039` | `measure-baseline-20261128-171311` | 151 → 163 | 13 → 3 |

No 2008, a contagem é restrita aos primeiros 125 s em ambos os ensaios. O pico observado na transição permaneceu próximo de 169 ms. A fase final em arena no ensaio mais longo apresentou janelas de 596 a 601 quadros por aproximadamente 10 s. Isso preserva a constatação de redução de compilações sem atribuir uma redução do pior quadro.

Reconexão física pendente. O XInput informou 1167 nos slots 0–3 durante o ensaio. Entradas roteirizadas servem para reproduzir cenas e não cobrem a remoção e o reaparecimento de um dispositivo.

## Aprovação manual da montagem e validação das capas

O usuário aprovou o roteiro manual da montagem experimental, incluindo controles físicos, menus COGBox dos quatro títulos, saves restaurados e retorno à biblioteca. A solicitação manual de URL foi a única insatisfação relatada. O DLSS fica como compatibilidade opcional, pois a GTX 1060 não oferece esse recurso.

A nova busca automática e o clique em **BAIXAR CAPAS** passaram (4/4) com JPEGs sintéticos distintos associados aos Title IDs `5451080B`, `54510826`, `54510844` e `5451085D`. O cache coincidiu com o SHA-256 da imagem de cada título. A abertura offline desenhou a capa do cache, com três amostras de pixel idênticas. Uma resposta HTML inválida preservou a capa anterior. Capturas `automatic.bmp`, `button.bmp`, `offline.bmp` e `partial.bmp` em `out/stage2-cogbox/validation-covers-932347e62a744abb9d8ca87548e90d80`. CTest do backend passou 3/3.

O usuário confirmou posteriormente que o download automático das capas funciona na montagem revisada e que todos os testes manuais da ETAPA 2 foram aprovados. Esse relato fecha a validação em uso real.

No ambiente de automação, o teste anterior com a fonte pública terminou com 0/4 e exibiu a mensagem de falha, preservando as capas de fallback. O WinHTTP retornou `0x80072F99` nos dois hosts e reproduziu o erro no README público do x360db. A tentativa encerrou antes da resposta HTTP. A captura `online.bmp` está na mesma pasta.

## WWE 2011 nativo com Plume local

A configuração encontrou os quatro submódulos fixados e reaproveitou os alvos `svr2011_codegen` e `svr2011_recomp`. O executável vinculou com SHA-256 `9E61AEDE62D7C2AC523401303BBEC996BA3763950EDDD1D2BCF3C95290EFE972`.

A cópia privada iniciou o renderer nativo Direct3D 12 na GTX 1060, carregou o pacote de 1.522 shaders e abriu `SaveData.dat` do perfil restaurado. A entrada roteirizada percorreu **My WWE → Options → Graphics** (grupo 11, linha 6), abriu COGBox e selecionou **Configurações do port** com Down e Return. As telas `menu-cogbox-settings.png` e `configuracoes-do-port.png` e o log `native-menu-settings.log` estão em `out/stage2-cogbox/port2011-native-verification-e7f83fa41a484600b235fc674a5addf3`. O processo encerrou com código 0. O roteiro privado é `out/stage2-cogbox/check-port2011-native.ps1`.

A prova de persistência alterou **VSync** de ON para OFF pela página nativa e confirmou `vsync = false` no TOML isolado. Escape retornou às opções do jogo. O processo encerrou com código 0. Os registros são `native-menu-20261128-160048.log`, `vsync-desligado-20261128-160048.png` e `retorno-ao-jogo-20261128-160048.png`, no mesmo diretório.

O executável foi ativado na montagem privada. `WWECollection.exe --check 2011` retornou 0. Em `--play 2011`, o runtime nativo inicializou e o launcher propagou a saída 0. Sessão `out/stage2-cogbox/manual-20261128-102040/logs/2011/20261128-155925-4836-61749984`. A prova cobre o caminho real do menu com entradas simuladas, a leitura do save do 2011 e o fluxo de abertura pelo launcher. DLSS, controle físico e os saves em jogo de 2008–2010 continuam pendentes.

## 2011 — consolidação de mídia e menu diagnóstico

- Os testes da instalação histórica e da atual em `out/storage-2011-verification-7a931604cc2445878b94d47c4b47016d` passaram em `--check`, inicializaram no renderer nativo e encerraram com código 0 antes de descartar as cópias. Os 324 arquivos compartilhados conservaram o SHA-256 e a abertura para gravação foi recusada pelos dois caminhos. O inventário final confirmou oito junções e os seis caches autorizados ausentes.
- A build privada `SVR2011_D3D_TRACE` vinculou com o SDK instalado. Em `out/stage2-cogbox/port2011-menu-diagnostic-2b486d72e83d4d00ab5209705ed531e8`, `menu-cogbox-nav.png` mostra o menu aberto pelo gancho de diagnóstico. As teclas roteirizadas **Down** e **Return** levaram a **Configurações do port**, registrada em `configuracoes-do-port-nav.png`, com saída 0. A build e a prova usam GPU emulada. A entrada pelo menu do jogo com renderer nativo e controle físico continua pendente.

## ETAPA 2 — rodada de 2026-11-28

| Título | Evidência desta rodada | Ainda em aberto |
| --- | --- | --- |
| 2008 | Checagem de mídia na montagem privada. Fixture de sessão, diagnóstico, perfil, backup, restauração e reinício por capacidade. | Confirmação individual do controle físico, das duas variantes e da leitura do save restaurado. |
| 2009 | Checagem de mídia e fixture de sessão, diagnóstico, perfil, backup e restauração. Port diagnóstico vinculado. Captura de 497 shaders com saída 0. | Prova visual do menu COGBox, execução das variantes nativas e leitura visual do save restaurado. |
| 2010 | Checagem de mídia e fixture de sessão, diagnóstico, perfil, backup e restauração. Port diagnóstico vinculado. Captura de 434 shaders com saída 0. | Prova visual do menu COGBox, execução das variantes nativas e leitura visual do save restaurado. |
| 2011 | Checagem da instalação extraída, fixture de sessão, instalação real retomada pelo launcher e sintaxe de `graphics_page.cpp` com os headers do SDK do título. | Link e execução do port com menu COGBox. |

A rodada `out/stage2-cogbox/validation-6d99e0b3cd414c84a680461a4fc9ecae` aprovou também soltura de mídia, importação local de capa, recuperação pelo botão e tela cheia iniciada pelo INI. A captura `carrossel.png` mostra a marca da coleção. A revisão seguinte incorporou o mesmo símbolo como ícone Windows, vinculado no Release. O download HTTPS automático ainda carece de teste com fonte autorizada. O relato do usuário sobre a montagem anterior é evidência geral de uso.

O leitor confirmou em modo somente leitura o 2011 na ISO fornecida em D:. Com espaço novamente disponível, `WWECollection.exe --install 2011` retomou a extração parcial em uma pasta privada, retornou 0, registrou o destino no INI e passou em `--check 2011`. O SHA-256 do XEX instalado coincide com o XEX lido da ISO e com a entrada do codegen. Sessão `out/stage2-cogbox/real-2011-install-preflight/logs/2011/20261128-103556-10568-42340984`.

Após conferir por SHA-256 as 247 entradas Windows do port 2.2.6 na pasta instalada, `WWECollection.exe --play 2011` abriu a janela do jogo, inicializou o renderer nativo e propagou o encerramento com código 0. Sessão `out/stage2-cogbox/real-2011-install-preflight/logs/2011/20261128-104107-14624-42651781`. A montagem manual passou a apontar para essa instalação. A prova cobre a abertura e o encerramento do port original em uma instalação real retomada.

O ensaio isolado `cover-https-431d230412e041d68f582e0b33dcfead` configurou uma imagem sintética PNG autorizada para uso em testes. A consulta HTTPS independente retornou “Credenciais não disponíveis no pacote de segurança” e a abertura da interface não gravou o cache. [Documentação do endpoint de teste](https://www.dummyimg.in/)

O botão **Jogar** recebeu clique ImGui roteirizado, os quatro jogos abriram, cada janela aceitou fechamento e o carrossel voltou a ser desenhado. Todas as sessões saíram com código 0. O 2008 experimental Vulkan recebeu a declaração v2 e a captura de retorno está em `return-2008-212f67d5bf2d4340891ebdbc52895729/retorno.png`. Em 2009, 2010 e 2011, as capturas `retorno-*.bmp` ficam em `return-ports-d3853b99de4e43129442f7ab23b80889`. A evidência cobre integração visual do launcher com perfil de teste separado e mídia privada.

No 2008 experimental D3D12, a entrada de diagnóstico do menu publicou `Backend=vulkan`. O log identificou D3D12 12_1 e o launcher persistiu Vulkan após a saída normal. Sessão `return-2008-212f67d5bf2d4340891ebdbc52895729/logs/2008/20261128-105759-6892-43664203`. A interação usa o manipulador de entrada de diagnóstico. O botão de reinício na interface e o controle físico ainda pedem validação.

Os shaders foram coletados localmente em `port2009-session-d02f183bc0304ec9bab11d2866b7a6a8` e `port2010-session-331cb8ee95de465183ab05095d4e3b0c`, usando entrada roteirizada e perfis novos. A captura Win32 retornou quadros pretos, portanto a evidência é a execução, o encerramento e a geração dos shaders. A cobertura do menu e da partida continua aberta.

| Área | Resultado |
| --- | --- |
| Diretório e insumos | Cinco clones locais verificados. Nenhuma ISO, XISO ou XEX localizada na raiz oficial e nas árvores dos clones. |
| Toolchain | Build Release Windows x64 aprovado com Visual Studio Build Tools 18 e CMake. |
| Smoke test | `Collection.exe --check` retornou 0. |
| Sessão | 1/1 no CTest. Validou diretório de trabalho próprio, argumentos com espaços, Unicode, aspas e barra final, espera por processo descendente, código de saída do filho e logs. |
| Instalação existente | 1/1 no CTest. Testou caminho externo com espaços e Unicode, rejeição de pasta de outro título, fallback de mídia, lançamento da fixture na própria pasta e preservação byte a byte do TOML original. |
| Mídia | 1/1 no CTest. Fixtures sintéticas validaram reconhecimento dos quatro títulos, rejeição de mídia incorreta, CRC-32 do XEX 2011 e extração transacional para uma nova pasta. |
| Inventário de instalações | Fixture com um PE de teste confirmou detecção AMD64, leitura do SHA-256 e relatório dos arquivos ausentes. |
| Empacotamento | Fixtures de quatro ports exercitaram entradas ZIP e pasta, inventário de hashes, rejeição de caminhos fora da árvore e de mídia ISO e ausência dos ports no ZIP público. |
| Reconstrução privada | A montagem a partir de quatro árvores sintéticas validou a mídia antes de publicar, descartou o INI do launcher 2011 na cópia e preservou o original de teste. |
| Integridade do SvR 2011 | 247 entradas da distribuição Windows conferidas contra tamanho e SHA-256 de `release_files.txt`, com zero divergências. |
| Reuso de binários | 39 arquivos EXE e DLL copiados com SHA-256 idêntico ao original. O inventário fica em `out/Collection-local/ports-inventory.json`. |
| ISOs originais | O leitor reconheceu as quatro ISOs fornecidas. A identificação do 2011 incluiu a validação do tamanho e CRC-32 do XEX. |
| Inicialização e encerramento reais | 4/4. Cada port aceitou a mídia, abriu uma janela a partir do launcher e encerrou com código 0 após solicitação de fechamento. O supervisor concluiu nos quatro casos. |
| Renderização e áudio | 4/4 chegaram à tela de título em captura local. A medição WASAPI por PID encontrou sinal no mixer nos quatro títulos, com picos normalizados de 0,005184 (2008), 0,110443 (2009), 0,006006 (2010) e 0,078291 (2011). O teste não mede a saída física. |
| Teclado e overlays | Enter avançou a tela de título até um diálogo de armazenamento ou save nos quatro ports. F1 abriu o menu nativo de configurações no 2008, 2009 e 2010 e o painel Online no 2011. A rodada encerrou os quatro processos com código zero. |
| Leitura de configurações | 4/4. Os logs confirmaram 1280×720 temporário no 2008–2010 e `native_render_scale=2` no 2011. Todos os TOMLs de teste foram restaurados byte a byte. A tentativa de gravar resolução via setas no overlay de 2008–2010 não alterou o valor, portanto a persistência pela interface segue sem validação. |
| Vulkan e mods 2009 | O launcher passou `--svr_graphics_api=vulkan`. O port transferiu a execução ao segundo binário, detectou Vulkan 1.4.312 e encerrou a sessão com código 0. A mesma sessão identificou a pasta sintética no scanner de mods. Isso não valida um overlay real em partida. |
| Save 2010 | A cópia local criou `SaveData.Dat` (885.296 bytes) e o cabeçalho correspondente após as duas confirmações. Após reiniciar pelo launcher, o jogo prosseguiu para a área de treino sem pedir a criação de um novo save. |
| Save existente 2009 | O arquivo de 4.275.024 bytes na cópia privada tem o mesmo SHA-256 do arquivo na instalação original. Essa conferência comprova a preservação do arquivo durante a montagem. |
| Treino e menu 2010 | Capturas recuperadas da sessão anterior comprovam renderização 3D na área de treino, deslocamento do lutador após D e abertura do menu principal pelo teclado. |
| Retorno pela interface | 4/4. Jogar minimizou a interface e a janela foi restaurada após o encerramento. O supervisor registrou `exit_code=0` nos quatro títulos. No 2009 e 2011, o fechamento foi reenviado à janela já inicializada após uma tentativa precoce. |
| Verificação nativa de mídia 2011 | O comando `SvR2011 Launcher.exe --verify` aplicado à árvore local extraída retornou 0. |
| DLC e mods | O 2011 montou o Fan Axxess gerado pelo próprio port. Os 47 pacotes incluídos passaram na verificação de CRC e manifest. O log `2011/20261126-213228-17220-99287250/game.log` registrou três arenas de mods já habilitadas na montagem privada. No 2009 e 2010, os diretórios de DLC contêm somente instruções e não há pacotes instalados. O scanner de mods do 2009 reportou zero e a pasta contém somente instruções. O 2008 não tem importadores próprios no port auditado. |

A validação funcional abrange renderização, áudio, menu, gameplay, controles, salvamento, carregamento, configurações e funcionalidades suportadas de DLC e mods. O resultado de inicialização, por si só, confirma apenas as fases cobertas pelo teste.

A captura e os logs ficam somente na montagem privada. Os logs de alguns ports mostram consultas a dispositivos de cache sem montagem e arquivos opcionais ausentes, seguidas da apresentação de quadros e do encerramento normal. O teste de inicialização não avalia o efeito dessas consultas em partidas prolongadas.

## Validação manual confirmada pelo usuário

| Título | Inicialização pela coleção | Gameplay e partidas completas | Controles físicos | Salvamento e carregamento |
| --- | --- | --- | --- | --- |
| 2008 | Confirmada | Confirmado | Confirmados | Confirmados |
| 2009 | Confirmada | Confirmado | Confirmados | Confirmados |
| 2010 | Confirmada | Confirmado | Confirmados | Confirmados |
| 2011 | Confirmada | Confirmado | Confirmados, incluindo DualShock 4 via Bluetooth com SDL | Confirmados |

As confirmações vieram da montagem jogada pelo usuário e encerram essas pendências. A sessão de consolidação usou fixtures sintéticas para as alterações do launcher.

## Automação da consolidação

| Cobertura | Resultado |
| --- | --- |
| Build e CTest Release x64 | Aprovados. 3/3 em sessão, associação e identificação/extração de mídia. |
| Persistência da coleção | Processos independentes salvaram Vulkan para 2008 e D3D12 para 2009. A fixture do 2008 recebeu Vulkan no lançamento seguinte, registrou a sessão e manteve o TOML byte a byte. A opção de backend central foi recusada para 2011. |
| Backup e exportação | Fixtures 4/4. Conteúdo do ZIP conferido byte a byte na leitura, incluindo arquivo vazio, árvore independente de mod do 2009 e metadados de save de 2011. Cache, DLC e TU ficaram de fora. A exportação escolheu a sessão encerrada com uma sessão ainda em curso presente. |
| Importação STFS | Fixtures 3/3 em 2009, 2010 e 2011. Cada título recusou Title ID incorreto, aceitou o cabeçalho do próprio título, preservou os bytes e recusou sobrescrita. A fixture cobre a entrega ao diretório de entrada. |
| Empacotamento e integridade | Aprovado com fixtures. ZIP público sem ports ou mídias e com licença miniz. Cinco clones no commit esperado e limpos. 39/39 binários e DLLs da montagem privada coincidem com o inventário. |
| Atualização da montagem privada | O executável coincide com o build Release. `--check` passou para os quatro títulos na montagem real e o SHA-256 do INI permaneceu idêntico. Essa checagem lê a mídia sem iniciar o jogo. |

## Validação ainda pendente

| Título | Exercício que falta |
| --- | --- |
| 2008 | Gravação de uma opção pela interface nativa e leitura após reabrir. |
| 2009 | Gravação e reabertura de opção nativa, instalação e uso de DLC externo e overlay de mod real em partida. |
| 2010 | Gravação e reabertura de opção nativa, instalação e uso de DLC externo. |
| 2011 | Gravação e reabertura de opção nativa e instalação e uso de DLC externo. O reconhecimento de três arenas já está comprovado. |

## Histórico da automação em jogo

A retomada confirmou que o save existente do 2009 foi preservado e tentou avançar do treino do 2010 para uma partida. A primeira tentativa abriu a janela, mas o teste não conseguiu torná-la ativa. Por segurança, o script não enviou teclas a uma janela que não era a do jogo.

A segunda tentativa do 2010 também encerrou com código 0 sem conseguir foco. A rodada dependente de 2008/2009/2011 não iniciou porque aguardava uma captura pós-entrada do 2010 que não foi produzida. As tentativas não validam partidas completas.

No 2011, uma sessão separada usou o driver nativo de comandos com configuração e userdata temporários em `out/Collection-local/validation-native-input-f524ffee78934d458ff56e1295fd6afb`. O log `2011/20261126-220448-13900-101227078/game.log` reconheceu `P1 Xbox (Script)` e registrou START processado às 22:05:38, seguido do fechamento às 22:05:39 e saída 0. A sessão terminou antes de comprovar menu principal ou novo save. Esse resultado cobre entrada simulada, sem evidência de um controle físico.

## Validação da r5

| Cobertura nova | Evidência automatizada |
| --- | --- |
| Perfil e controles | Uma fixture do launcher confirmou a seleção persistida do perfil, `--user_data_root` e encaminhamento de `keybind_lstick_up`, com exclusão de um bind de mouse. Uma fixture de processo filho verificou a passagem de `SVR2011_USER_DATA`. |
| Importação e restauração | 4/4 com árvore de origem e ida e volta de ZIP para outro perfil. Exercitados `userdata-mods` no 2009, metadados de save plano no 2011, recusa de sobrescrita e cancelamento sem publicar arquivos quando o ZIP tem caminho inválido. |
| Diagnóstico | Fixture do 2011 encerrou com erro e produziu um relatório nativo sintético recolhido nos logs. Ambos os ZIPs de diagnóstico foram analisados, com minidump presente somente na exportação explícita. |
| Atualização | SHA-256 incorreto recusado. Instalação offline e rollback do launcher conservaram o INI. Uma fixture de updater do 2011 verificou o encaminhamento do ZIP e o diretório de trabalho. |
| Games on Demand | Fixture SVOD de 2008 passou em detecção via `Data0000`, rejeição do título incorreto, extração e revalidação do conteúdo. |
| Consolidação | Build Release Windows x64, CTest 3/3 e testes sintéticos da r5 aprovados. O atualizador instalou o launcher r5 na montagem privada. Os hashes do INI e dos 39 arquivos PE dos ports permaneceram idênticos e os cinco clones continuaram limpos. |

As validações manuais anteriores continuam registradas. O uso em jogo de um perfil novo, o efeito dos binds compartilhados nos quatro binários e uma atualização real de port com ZIP oficial permanecem sem validação. A rotina de teste do updater atua apenas sobre executáveis sintéticos.

## Evidência nova da r6

| Área | Resultado |
| --- | --- |
| Perfis reais | Os quatro ports abriram e encerraram no perfil da cópia isolada em `out/stage1-profile-validation`. Os argumentos de 2008–2010 registraram o caminho redirecionado. O 2011 registrou montagens distintas em `roundtrip` e `empty-check`. |
| Saves reais | Comparação SHA-256 antes e depois do ZIP passou para 2009, 2010 e 2011. O 2011 abriu `SaveData.dat` como `SaveDrive` no perfil restaurado, com entrada roteirizada nativa. Em 2008 não havia save de origem. Nos três primeiros títulos, a janela não recebeu foco para o teste de carregamento. A leitura após reinício e uma mudança de progresso entre dois perfis ainda precisam de validação por título. |
| Atualização dos ports | Fixture validou lote 4/4, recusa de SHA incorreto, rollback e recuperação repetida após interrupção simulada depois da troca de um arquivo. Os quatro arquivos ZIP oficiais, com digests de `BUILD.md`, atualizaram e reverteram 38 binários gerenciados em `out/stage1-official-update`. Os TOMLs de controle permaneceram intactos. O ensaio usa releases conhecidas, sem migração para uma versão superior. |
| Controles 2011 | Fixture validou importação e recusa de permutação incompleta. O port real, sob SDL, registrou `pad map: player 1: a=x,x=a` passando a configuração exclusivamente pelo launcher. Isso cobre a aplicação nativa, e o gesto físico e a reconexão ainda precisam de exercício específico. |
| Diagnóstico e menu | Build Release e CTest de sessão e associação passaram. Fixture confirmou que o piloto exige capacidade, grava a declaração e persiste uma mudança válida. Configuração do CMake do port piloto parou em `generated/rexglue.cmake` ausente. O acesso ao SDK pelo proxy falhou. |

Partidas completas e controles físicos já confirmados pelo usuário foram mantidos como evidência histórica. As inicializações desta rodada foram necessárias apenas para observar o novo perfil, o save restaurado e o mapa por slot.

### Conferência adicional após a r6

O SHA-256 de `SaveData.dat` e do cabeçalho correspondente coincide entre a cópia de origem do teste e a restauração por ZIP no 2009, 2010 e 2011. Essa verificação acrescenta cobertura dos metadados. A abertura nativa do save 2011 e a aplicação do seu mapa por slot continuam comprovadas pelos logs anteriores. O carregamento em jogo com os perfis novos em 2008–2010 e a verificação física de remapeamento e reconexão continuam pendentes.

O piloto 2008 tem a entrada XEX preparada na cópia privada. O codegen, a compilação e a prova do menu em jogo continuam bloqueados pelos insumos de build indicados na seção 13.1 de `ANALYSIS.md`.

### Prova do menu no piloto 2008

Após obter os insumos, o SDK e o executável experimental Windows x64 compilaram. O codegen produziu os arquivos gerados da revisão `5451080B / 5E35F037`. Na cópia `out/stage1-menu-2008`, `validate-menu.ps1` iniciou o jogo real via launcher r6, abriu o menu e encaminhou entrada roteirizada pelo manipulador do menu no renderer. O port publicou `Backend=d3d12` na sessão. Após o encerramento com código zero, o launcher persistiu `Backend = d3d12` no INI privado. A tentativa anterior com mensagens de janela não registrou mudança. A prova confirma o menu do port e a troca de arquivos de sessão, sem cobertura de teclado ou controle físico e sem o renderer nativo de distribuição.

### Renderer nativo do piloto 2008

| Variante | Inicialização nativa | Menu e persistência | Estabilidade observada |
| --- | --- | --- | --- |
| Vulkan | Log confirmou Vulkan 1.4.312 na GTX 1060 | Alteração roteirizada persistida pela r6 | 15 s após a alteração, saída 0, zero misses de shaders |
| D3D12 | Log confirmou D3D12 12_1 na GTX 1060 | Alteração roteirizada persistida pela r6 | 15 s após a alteração, saída 0, zero misses de shaders |

Logs sob `out/stage1-menu-2008/menu-validation-vulkan` e `menu-validation-d3d12`. A seleção foi verificada no INI para a próxima execução. A prova não cobre a troca de executável entre APIs, controle físico, sessão longa ou partida completa. A ausência de misses no recorte serve como verificação do cache. FPS e tempo de quadro precisam de comparação com a r6 em uma cena equivalente.

### Retomada e comparação de 2026-11-27

| Caso | Resultado | Classe e limite |
| --- | --- | --- |
| Menu 2008 D3D12 | 58.2 presents/s no primeiro intervalo e 60.0 nos seguintes, zero shader cache misses, menu escreveu a escolha ao launcher, sessão observada 60 s, saída 0. | Automatizado; renderer D3D12 12_1 confirmado. Não é uma partida. |
| Menu 2008 Vulkan | 57.9 presents/s no primeiro intervalo e 60.0 nos seguintes, zero shader cache misses, menu escreveu a escolha ao launcher, sessão observada 60 s, saída 0. | Automatizado; Vulkan 1.4.312 confirmado. Não é uma partida. |
| Referência r6 2008 D3D12 | Cópia isolada da build estável observada 60 s; 58.4 presents/s no primeiro intervalo e 60.0 nos seguintes; saída 0. | Automatizado. A comparação cobre o limite de apresentação no menu, não latência, frametimes ou gameplay. |
| Cache do piloto | 449 shaders disponíveis; nenhuma nova entrada no ensaio de censo. pipelines.bin experimental tem 640 bytes; a r6 tem 26.068 bytes. | Inspeção automática. Cobertura suficiente para o menu observado, insuficiente para declarar cache de partida completo. |
| Save restaurado 2009 | user_data_root apontou para profiles/roundtrip-player/2009/userdata; processo observado e encerrado com saída 0; SaveData.Dat manteve SHA-256 5BDADCC0DA3B7563AD08883DADB70185CD1702C1CA3520637EE4DF29EA305438. | Integração automática do launcher e integridade. A interface não comprovou visualmente o progresso carregado. |
| Save restaurado 2010 | user_data_root apontou para profiles/roundtrip-player/2010/userdata; processo observado e encerrado com saída 0; SaveData.Dat manteve SHA-256 7A055C38663BDD11D1B43643368809A79DFE3B9442DE35593B3EC89971F6F3B5. | Integração automática do launcher e integridade. A captura mostrou o vídeo inicial, sem comprovar visualmente o progresso carregado. |
| Controle físico no piloto | XInput slots 0–3 retornaram 1167 (ERROR_DEVICE_NOT_CONNECTED). | Não validado nesta sessão; requer dispositivo físico conectado. A confirmação do usuário para os ports estáveis não prova o novo build experimental. |
| Menus 2009/2010/2011 | A evidência histórica continua: F1 abre o menu de configurações em 2009 e 2010; 2011 conserva as opções no menu nativo do jogo e no launcher. | Fonte upstream e execução da r6. Nenhum recomp foi reconstruído ou modificado nesta sessão. |

O ensaio de censo do 2008 usou perfil isolado e não criou ou alterou saves de origem. A entrada roteirizada chegou ao diálogo de armazenamento; não avançou até a partida. Assim, estabilidade e desempenho do renderer em gameplay, coleta de shaders/pipelines de partida e a interação física do menu permanecem por validar. A validação deve usar a ISO e userdata privadas em out; nenhuma instalação original foi gravada.

### Observação estendida e falha do census

O menu D3D12 experimental ficou aberto por 150 s, terminou com exit_code=0 e não registrou DEVICE_REMOVED nem shader cache misses. Após o evento do driver, a build r6 ficou aberta pelo mesmo tempo e também terminou com exit_code=0. Foram 14 intervalos por execução: piloto média 56.9 presents/s (49.2–59.9); r6 média 58.11 (54.2–60.0). A diferença observada é aproximadamente 2%, restrita ao menu e sem dados de frametime; ainda não permite atribuir regressão.

Separadamente, o build de censo (SVR_NATIVE_RENDERER=OFF) terminou após 128.4 s com exit code 3221226505 e log D3D12 DEVICE_REMOVED às 16:01:18.794. O log escreveu is_responsible=false e o Windows registrou nvlddmkm evento 153 no mesmo instante. O caminho nativo Vulkan/D3D12 não estava em execução nessa falha. Não houve shaders novos além dos 449 já existentes; o jogo chegou à tela de carregamento Hardcore, mas não há evidência de partida concluída.

| Menu Vulkan, 150 s | Piloto: saída 0, zero shader misses/device removal, média 57.4 presents/s (44.4–60.0); r6: saída 0, média 58.73 (56.2–60.0). | Automatizado; observação em menu. O intervalo 44.4 isolado e a diferença de médias ~2.3% requerem medição em cena idêntica de jogo antes de atribuir regressão. |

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

## Etapa 2 — estado inicial

Catálogo WWE adaptado no fonte isolado. Build da interface e validações de sessão, controles, instalação e persistência pendentes.

### Validação da interface adaptada

A interface SDL3 foi configurada pelo CMake. O lançamento por meio da r6 e o cadastro de mídia para o título selecionado foram ligados no código. Permanecem pendentes de verificação em execução, assim como as capas recuperadas por Title ID. Ainda não há evidência de validação dos quatro títulos pela nova interface.


O primeiro Release vinculou, mas não abriu a interface. As duas tentativas de captura expiraram e a tentativa instrumentada retornou código 1, com SDL not built with rendering support. A configuração foi corrigida para recompilar o SDL3 com renderização habilitada. A validação gráfica e dos quatro jogos continua pendente.


Abertura gráfica da versão com SDL_RENDER habilitado: captura do carrossel após 60 quadros, saída 0. Cadastro de port, ISO e DLC foi implementado no fonte depois dessa captura e ainda não foi validado em execução.


### Catálogo e sessões pela interface COGBox

Inspeção das capturas library-wwe-catalog.png (2008 ao centro, 2011 e 2009 nas laterais) e library-wwe-2010.png (2010 ao centro, 2009 e 2011 nas laterais) confirmou a presença dos quatro títulos no carrossel. O segundo build também mostrou o cabeçalho WWE, fundo sem a silhueta de cidade e acesso a Configurações mesmo sem port. As capturas usam seleção inicial roteirizada, sem comprovar navegação física.

O incremental build-settings-bridge.log vinculou a revisão com API gráfica e importação de controles pelo backend. Em fixture sintética isolada, WWECollection.exe --play encaminhou 2008, 2009 e 2010 ao backend r6, com resultados do processo filho 24, 0 e 0 respectivamente. O 24 corresponde à fixture de 2008 que espera argumentos de outro cenário. Em 2011 o XEX sintético não passou na verificação de mídia e não houve sessão. Isso não valida gameplay nem os botões de gerenciamento.


A chamada de recuperação pela mesma linha de comando do painel, em fixture isolada, retornou código 1. O PowerShell informou que a execução de scripts está desabilitada, portanto a transação não chegou a iniciar. Ainda falta validar o clique, a aplicação de plano e o rollback pela interface, além da instalação de ISO do 2011.


Correção do atualizador: passar -Installation explicitamente e usar -ExecutionPolicy RemoteSigned somente para o processo PowerShell filho. A recuperação sem transação em fixture retornou 0 e criou o diretório do diário. Não houve alteração da política persistente do Windows. A evidência cobre a invocação do script, sem sessão de atualização acionada pelo painel.


### Retomada da Etapa 2 e matriz sintética

| Título | Integração pela interface | Evidência em jogo |
| --- | --- | --- |
| 2008 | A interface encaminhou sessão v1, persistiu a resposta do menu e passou no protocolo v2 com dois processos e escolha Vulkan persistida. Backup, restauração e exportação sintéticos aprovados. | O piloto Vulkan anterior tem aprovação manual registrada. As variantes com o menu COGBox e o save restaurado exigem nova verificação. |
| 2009 | Sessão, associação, diagnóstico e restauração sintéticos aprovados. | A execução anterior com o perfil restaurado comprovou o encaminhamento. A leitura do progresso salvo pela interface continua pendente. |
| 2010 | Sessão, associação, diagnóstico e restauração sintéticos aprovados. Um evento SDL de soltura, com o 2008 em foco no carrossel, cadastrou a mídia no 2010. | A execução anterior comprovou o encaminhamento. A leitura do progresso salvo pela interface continua pendente. |
| 2011 | ISO e instalador sintéticos aprovaram o fluxo e a recusa de reinstalação. Houve sessão com encerramento não zero esperado, diagnóstico nativo sintético, mapa de controles e restauração. | O histórico confirma abertura do save real. A instalação por ISO com o instalador real depende da mídia compatível. |

A rodada de `test-stage2.ps1` gerou carrossel, gerenciamento, recuperação, identificação de mídia e importação de capa em `out/stage2-cogbox/validation-f0157388b902411097b5dd5defe11354`. O botão de recuperação da interface disparou a criação do diário com entrada ImGui simulada. O teste de lote independente confirmou aplicação 4/4, rollback e recuperação repetida. O ensaio Win32 com o mouse do desktop parou antes de enviar entrada porque a janela não recebeu foco. CTest do backend privado passou 3/3. O primeiro ensaio concorrente do backend antigo expirou em dois casos enquanto compilava o frontend.

As fixtures usam cabeçalhos Xbox 360, mídia e saves sintéticos. Elas comprovam o encaminhamento, a persistência e os resultados do launcher. A verificação visual dos saves reais e do menu em jogo requer a montagem privada. Use um controle conectado para verificar o gesto em jogo e a navegação SDL no carrossel.


A rodada completa em `out/stage2-cogbox/validation-4ba44436e9f64fa8a355543dc02973c3` acrescentou a recusa de DLC incorreto e duplicado para 2009, 2010 e 2011, a recuperação acionada pela interface com clique ImGui sintético e a flag SDL de tela cheia ao abrir com a preferência persistida. A captura de soltura verificou a inscrição de mídia para o título identificado e a persistência de capa PNG local. A navegação por dispositivo físico e o atalho F11 ainda exigem uma janela interativa com foco.

A montagem `out/stage2-cogbox/manual-20261127-215711` passou em `--check` 4/4 e tem arquivos restaurados nos quatro perfis por título. Os dois executáveis 2008 com o menu do COGBox foram vinculados. O teste de reinício por capacidade usa executáveis sintéticos, e a prova de gameplay pelo port com menu v2 aguarda o roteiro `TESTE-MANUAL.md`. Os cinco clones foram conferidos limpos nos commits documentados. O ZIP da r6 ainda tem SHA-256 `6A06BC18B6FD6126DBB9E67511CD601437A63C1F6D94F0E9EF44177511892BA0`.


A suíte final de associação, sessão e mídia do backend privado aprovou 3/3. A rodada sintética mais recente pode ser conferida em `out/stage2-cogbox/validation-97c2ec7277fd400fba5ca2ac86be66ee`. Ambos os incrementais do 2008 com adaptador comum vincularam e foram copiados para a montagem manual, que aprovou `--check` novamente 4/4. SHA-256 do D3D12 `54A2C8BEC0CA06725A30E4A477BB2AA6E6D487B68C0C2ADA31AD863E07CEFC65`. SHA-256 do Vulkan `2CD32DE5DCB6AA2AEBDB33823FE1A3FB7B50F8D29942FED10A2E6E549ACEB242`. A validação em jogo continua separada desses resultados.

A rodada mais recente do frontend fica em `out/stage2-cogbox/validation-d9d41f8fd3674a0db9a07e121e88e612`. Além do fluxo positivo do 2008, a fixture confirmou a recusa do v2 quando falta a variante Vulkan e para o 2011, que usa o menu nativo. A checagem de sintaxe de 2009 e 2010 está em `out/stage2-cogbox/check-port-menu-syntax.log`. Essa checagem usa os headers dos SDKs correspondentes e ainda não cobre link ou execução.

## Revisão da Collection completa — 30/11/2026

- A compilação limpa do alvo completo `WWECollection` terminou sem erros; houve um aviso não fatal de macro já definida em miniz. O backend `Collection.exe` também compilou sem erros.
- A cópia limpa da distribuição abriu o frontend completo: carrossel de 2008–2011, oito páginas, perfis, mouse, teclado, controle SDL virtual e alternância tela cheia. O runtime MSVC app-local carregou sem instalar dependências adicionais. As capturas temporárias estão somente em `out/publication-full-ui-0.1.0/clean-install-check/`.
- `Collection.exe --check <ano>` detectou as quatro associações já registradas em uma configuração privada: retornou 0 para 2008, 2009, 2010 e 2011. As mídias e os ports dessa configuração pertencem à cópia de aceitação anterior; os testes não os iniciaram nem alteraram saves/perfis.
- Não foi feito gameplay nesta revisão do binário completo. A cópia privada 2011 contém saves/dados de usuário e o volume não pôde ser consultado por restrição de acesso; para preservar esse estado, a validação real do jogo não foi repetida. Evidências de gameplay da etapa anterior não são atribuídas automaticamente a esta compilação.
- O ZIP público não inclui capas, fundos, ports, mídia, XEX/XEXP, DLC, saves, assets de jogos, FFmpeg, Tracy, libmspack, DXC/DXIL ou binários NVIDIA. A interface permanece completa e usa cartões tipográficos sem artes locais. Os fundos/capas aprovados permanecem intocados na montagem privada.
- A identidade, integridade do ZIP e execução após extração ainda serão registrados após a geração do candidato final.

- Após esta revisão, o frontend exato do staging foi clicado em cada cartão do carrossel. 2008, 2009, 2010 e 2011 abriram o executável do port a partir da cópia isolada em `out/publication-full-ui-0.1.0/game-test/ports`; cada janela foi fechada e o backend/sessão retornou ao launcher. Não houve entrada de jogo nem validação de gameplay. As mídias 2008–2010 foram somente lidas nos caminhos locais; a cópia de teste 2011 foi feita sem `Saves`, `UserData`, `playtime.txt` e `svr2011.toml`. Nenhum port, mídia, save ou perfil original foi alterado.

A recompilação final path-neutral foi validada novamente após os ajustes de diagnóstico: a interface completa passou pelo conjunto visual (carrossel, oito páginas, mouse, teclado, controle SDL virtual, fullscreen); o caminho pelo botão Jogar abriu e retornou para o launcher em todos os quatro ports isolados. A compilação final teve 0 erros e 1 aviso não fatal; gameplay dentro dos menus não foi exercitado. A verificação da árvore de distribuição e do ZIP ainda será registrada após a montagem final.

## Validação do ZIP final — 30/11/2026

`out/Collection-Windows-x64-v0_1_0-full-ui.zip` contém 25 arquivos de payload e `SHA256SUMS.csv` (26 entradas). Os 25 tamanhos e SHA-256 foram recalculados diretamente dos streams dentro do ZIP e conferem com o manifesto; o manifesto interno é idêntico ao externo. O ZIP não contém caminhos locais, configurações privadas, logs, ports, mídias, XEX/XEXP ou imagens/capas. Após extração em `out/publication-full-ui-0.1.0/zip-extracted-check/`, `WWECollection.exe` abriu e passou de novo pelas páginas, entradas e tela cheia. O SHA-256 extraído coincide com o staging: `1965DFCDA33C2C536BF0720977D32E097AD9C401EEB456151838D8A8EAD98B73`.

A revisão certifica inicialização e retorno dos quatro ports em cópias isoladas, não gameplay completo. As capturas, arquivos de teste, fontes e ports usados na validação permanecem fora do ZIP.

O ZIP atualizado para incluir os limites de validação bilíngues foi revalidado em 30/11/2026. Resultado final: 26 entradas, 25 arquivos de payload (7.114.843 bytes) mais `SHA256SUMS.csv`; manifestos coincidem e todos os hashes/tamanhos internos conferem. SHA-256 final: `D95920D8762E778558F902B7010A8CB73977490E5208CAB681172B71E6EE4EE5`. A extração limpa repetiu a abertura das telas, entradas e fullscreen com o mesmo `WWECollection.exe` (`1965DFCDA33C2C536BF0720977D32E097AD9C401EEB456151838D8A8EAD98B73`).

## Configurações completas e capas (next-r1) — 30/11/2026

- **Unitário (fixture sintética).** `frontend/tests/wwe_settings_test.cpp`, compilado por `out/next-0.2/test/build-test.cmd`: 27/27 casos. Cobre as 25 opções do 2011 (leitura e gravação das opções de várias chaves como o `settings_save` do launcher nativo, preservação do resto do arquivo e da seção `[mods]`), as dicas com o nome original e as 24 teclas do F4 do 2008 (gravadas como o `SaveConfig` do SDK, só as alteradas).
- **Interface (integração do launcher, sem partida).** Capturas das cinco abas de configuração dos quatro títulos em `out/next-0.2/capturas`, a partir de `out/next-0.2/preview` com `svr2011.toml` sintético: os valores lidos conferem com o arquivo.
- **Capas.** Pasta sem `covers` (`out/next-0.2/art-test`): a abertura baixou as 8 imagens (x360db e LaunchBox). Artes somente leitura não são sobrescritas.
- **Procurar agora.** Clique roteirizado na aba Jogabilidade do 2008: a consulta ao GitHub respondeu e mostrou a versão 3.0 disponível.
- **Não validado em jogo.** Nenhuma partida foi aberta com as opções novas.

## ETAPA 4.2 — paridade funcional por título (30/11/2026)

| Recurso (COGBox) | 2008 | 2009 | 2010 | 2011 | Prova / limite |
| --- | --- | --- | --- | --- | --- |
| Configurações na tela do launcher | Sim (F1 do port + linhas 3.0) | Sim (F1 + linhas 4.0) | Sim (F1 + linhas 3.0) | Sim (42 opções: launcher nativo e páginas GRAPHICS/ADV. GRAPHICS/CPU) | `wwe_settings_test`: 27/27; capturas `out/next-0.2/capturas/20xx-*.png`. Ficam no 2011: PRESET, reversão da CPU, estilo VS, toque, canto da sobreposição, DLSS. |
| Teclas do teclado | Sim (24 `keybind_*`) | Sim | Sim | Mapas por jogador importados (existente) | Teste unitário; nomes em pt-BR. |
| Menu em jogo (F1) | Sim (overlay) | Sim | Sim | Sim (menu Online do port no F3) | Teste real com jogo aberto, 30/11: abrir, voltar, REINICIAR. Back+Start do controle ainda abre o menu do port (não configurável). |
| Atualização do port | Sim (ZIP oficial + `Update-Ports.ps1`) | Sim | Sim | Sim (atualizador do próprio port) | 2008 2.2.1 → 3.0 pela interface em cópia; 2011 sem caso real (já na mais recente). |
| Capas e fundos | Sim | Sim | Sim | Sim | x360db + LaunchBox; 8 imagens baixadas em pasta vazia. |
| Música da biblioteca | Sim (`musicas8`) | Sim | Sim | Sim | WAV sintético decodificado (dump 3 s a 44,1 kHz). Fonte: arquivos do jogador (os WWE não têm as ondas UE3 do COGBox). |
| Áudio (dispositivo, volumes) | Não | Não | Não | Saída XAudio2/SDL e mudo | Os ports não expõem dispositivo nem volume por chave; exigiria mudar o runtime. |
| Conquistas e social | Não | Não | Não | Online nativo preservado | Sem contrato WWE equivalente aos serviços dos Gears. |
| DLC, mods, TU | Encaminhamento existente (aba Conteúdo) | Importador STFS e mods do port | Importador STFS | Gerenciador nativo | Regras de conflito dos Gears não se aplicam. |
| Report a problem (2011, F12) | — | — | — | Pendente | Desativação decidida pelo usuário, adiada (aguarda instrução). |

## ETAPA 4.3 — instalação, atualização e recuperação (30/11/2026)

- **Migração r7 → versão nova, com dados do jogador (sintéticos).** `out/next-0.2/test-migracao.ps1` sobre `out/next-0.2/migracao-test` (r7 extraído; Collection.ini com mídia, perfil, save em `profiles/teste-player/2008`, save em `ports/2008/userdata` e `ports/2011/Saves`, capa `covers/2008.png`, música `musicas/2008`, linha própria no `svr2008.toml`). 1) `Update-Collection.ps1` do r7 → next-r4: código 0, 0 arquivos divergentes do manifesto, nenhum dado alterado. 2) `-Rollback`: código 0, 0 divergentes do r7, nenhum dado alterado. 3) atualização de novo: idem. 4) port 2008 → 3.0 pelo `Install-PortRelease.ps1` (como o botão) e `[Ports] 2008 = 3.0`. 5) pacote reaplicado: o `svr2008.exe` 3.0 ficou (regra nova do `Update-Collection.ps1`), nenhum dado alterado.
- **Procurar as ISOs numa pasta.** Cópia `out/next-0.2/scan-test` sem mídia; busca na pasta das ISOs (somente leitura) pelo gancho de teste `WWE_SHOT_SCAN`: 2008, 2009 e 2010 cadastrados no Collection.ini; o 2011 pediu confirmação para instalar. Captura `out/next-0.2/capturas/scan-conteudo.png`.
- **Coleção movida de lugar.** `[2011] PortFolder` apontando para uma pasta antiga inexistente (`E:\ColecaoAntiga\WWE\ports1`): ao abrir, a interface achou `ports1` na pasta atual e regravou o caminho.
- **Atualizar a coleção pela interface (aba Sobre).** `Apply-CollectionUpdate.ps1` (novo; a interface fecha e ele espera, aplica o `Update-Collection.ps1`, mostra o resultado e reabre). Teste em `out/next-0.2/migracao-test` com `-Quiet`: next-r4 → next-r5 código 0, `WWECollection.exe` igual ao do r5, port 2008 3.0 e save mantidos; "Desfazer" (`-Rollback`) código 0, save mantido. O clique na interface e a caixa de mensagem não foram exercitados (abririam janelas na tela do usuário).
- **Teste do usuário com `v0_2_0-teste-r12` (01/12/2026).** O usuário testou o launcher e aprovou o que foi feito (música dos jogos pelo botão MÚSICA, idiomas, dicas por botão, painel transparente). Observação dele: sem a cópia do jogo cadastrada o botão MÚSICA não toca nada, em todos os jogos (comportamento esperado: sem cópia e sem arquivos na pasta `musicas`, o botão só abre essa pasta).
- **Preparação da 0.1.0 (01/12/2026).** Usuário testou o `v0_2_0-teste-r14` e aprovou. Depois: compilação do `WWECollection.exe` e do `Collection.exe` sem erros; `collection_session_test` e `collection_media_test` sem falhas; capturas da aba Conteúdo (2008 e 2011, `out/next-0.2/capturas/final-*-conteudo.png`) com a caixa de novidades e a data com o port em dia, e o botão "Relatar um problema do port". ZIP final `full-ui-r9`: 396 arquivos conferidos pelo `package.ps1`, nenhum `covers/`, ISO, XEX, DLSS ou APK, nenhum caminho pessoal. Não testados: o download das artes pela release `artes` (ainda não existe), o F12 desativado dentro do jogo (precisa abrir o 2011, com o "pode" do usuário), e os ports novos dentro do jogo pelo pacote (o usuário já usa as versões novas pelo botão de atualizar).
- **Botão ATUALIZAR PARA (01/12/2026).** Compilação sem erros; captura da biblioteca em 1920x1080 com `WWE_SHOW_UPDATE=0.1.1` (`out/next-0.2/capturas/botao-atualizar-pt.png`): botão vermelho à esquerda de MÚSICA, como no COGBox 0.6.9. Não testados: a consulta real ao GitHub, o download e a aplicação pelo botão (sem release pública ainda); a aplicação pelo `Apply-CollectionUpdate.ps1` já foi testada antes pela aba Sobre.
- **Aba Sobre e pacote final (01/12/2026).** Compilação sem erros; captura da aba Sobre (`out/next-0.2/capturas/final-2008-sobre.png`) com o repositório ainda privado: versão 0.1.0, "Não foi possível consultar o GitHub da coleção agora", Procurar agora, novidades da versão instalada e o botão "Relatar um problema do launcher". ZIP `wwe-svr-collection-0.1.0.zip`: sem `covers/`, ISO, XEX, DLSS, APK ou caminhos pessoais, nenhum texto `0.2.0-teste` no executável. Não testados: a consulta real e as novidades da release (precisam do repositório público com a release v0.1.0).
