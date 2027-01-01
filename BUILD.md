# Versão nova: onde mudar as informações

Mude o número em `frontend/src/app.h` (`COLLECTION_VERSION`), escreva a entrada no alto do `CHANGELOG.md` com `### Novidades` e `### What's new`, e as versões dos ports em `packaging/ports.ps1`; o `package.ps1` refaz o `NOVIDADES.txt` e as notas da release e para, com a lista do que falta, se versão, leia-me, ports ou jogos não baterem. Só conferir: `powershell -File packaging\release-info.ps1 -Run`. Teste dTeste das conferências: `packaging\test-release-info.ps1`. A aba Sobre e as notas da release mostram sempre as 3 últimas versões juntas (`$shown`): as duas anteriores também precisam dos dois textos e da data no CHANGELOG.

# 0.1.5 com os ports novos (01/01/2027)

Igual à 0.1.5 abaixo, com o mesmo `Collection.exe`, o frontend recompilado e os cinco ports novos em `out/ports-2027-01-01/<ano>` (versões, commits e SHA-256 em `packaging/ports.ps1`, conferidos com os da API do GitHub). O 2008 passou a trazer `mods/PUT YOUR MODS HERE.txt`. Do 2011 continuam fora `nvngx_dlss.dll` e sua licença, `Android/` e `Bundled Mods/` (700 MB na v2.3.0, com salas portadas de outros jogos).

# 0.1.5

Igual à 0.1.4 abaixo, com os mesmos ports, o frontend novo, o `Collection.exe` recompilado (`cmake -S launcher`; ganhou dados de versão e ícone) e `-Name wwe-svr-collection-0.1.5-r3`. O `CMakeLists.txt` do frontend troca o `theme.cpp` do COGBox por `theme_wwe.cpp`; o original fica na pasta, fora do build.

Justificativa técnica: `theme.cpp` desenha a identidade do Gears of War (placas de metal, engrenagens, cidade em ruínas), e a coleção usa identidade própria. `theme_wwe.cpp` parte dele e mantém a interface (`theme.h`), as fontes e o estilo do ImGui; só o desenho é novo. A barra de atalhos, as capas, as fontes e a navegação continuam sendo as do COGBox, adaptadas.

# 0.1.4

Igual à 0.1.3 abaixo, com `-Port2007 out/ports-0.1.4/2007/SVR2007-NATIVE.zip` (v3.2, `e93932877b5617cbeb8a6cc24395f2e1d17c7d69ddbfc742ba7bd52eec29ed4e`, conferido com o da API do GitHub) e o `Collection.exe` novo (conhece o 2007; `cmake -S launcher`). O pacote exige `traducao/ptbr-2007.wpt`, `ptbr-2009.wpt` e `ptbr-2010.wpt` na pasta de montagem. O port do 2007 vai em `port-2007/`, e a coleção o move para `ports/2007` ao abrir (`port_2007_place`, em `page.cpp`): o atualizador das versões 0.1.0 a 0.1.3 recusa um pacote com `ports/2007`.

Os `.wpt` do 2007 e do 2010 são feitos com a mesma ferramenta e o mesmo formato do 2009. Os letreiros da placa "Descanse em paz" (2007) usam só instruções: a placa da ISO é copiada sobre as letras antigas, e as novas são recortadas.

# 0.1.3

Igual à 0.1.2 abaixo (mesmo `Collection.exe`), com `-Name wwe-svr-collection-0.1.3` e dois ports novos em `out/ports-0.1.3`: 2009 v4.2 (`f6ec9f3779c2ed5afe2a5b622786790b583ffd0993ac742c145c3ef74978aff5`) e 2010 v3.3 (`96379da20a707602ced8e29f93995a5bea72f89d6173619f39576aeb5a663f1f`), SHA-256 conferidos com os da API do GitHub.

O pacote leva também `traducao/ptbr-2009.wpt` (exigido pelo `package.ps1`). Ele é feito com `frontend/tools/ptbr_patch_build.cpp` (compilado com `frontend/src/ptbr_patch.cpp` e miniz, `/utf-8`, bcrypt): `ptbr_patch_build <pasta com os .pac originais> <pasta com os traduzidos> <saida.wpt> <literais.bin> <pasta dos letreiros>`. Os letreiros são camadas com o texto desenhado sobre telas vazias, mais instruções; o fundo é lido da ISO na instalação. As duas pastas são privadas e nunca entram no Git nem no pacote; o `literais.bin` serve para conferir que o patch não leva texto original.

Por que não um patch binário comum: os `.pac` têm blocos "BPE " recomprimidos, que o xdelta levaria quase inteiros, com texto original dentro.

# 0.1.2

Igual à 0.1.1 abaixo (mesmos ports e mesmo `Collection.exe`), com `-Name wwe-svr-collection-0.1.2`.

# 0.1.1

Ports oficiais em `out/ports-0.1.1/<ano>/` (SHA-256 fixados no `packaging/package.ps1`). Pacote: `packaging/package.ps1 -FullUi -WithPorts -ReleaseStaging <pasta> -FrontendSha256 <h> -BackendSha256 <h> -SourceContact https://github.com/tioitachinho/wwe-svr-collection/issues -Name wwe-svr-collection-0.1.1 -Port2008 … -Port2011 …`.

# Compilação e pacote Windows x64

## Marco estável privado da ETAPA 4.1

O marco aprovado em 30/11/2026 fica em `out/stage4.1/marco-estavel-etapa-4.1.zip`. São 99 arquivos, 247.707.286 bytes compactados e 661.270.882 bytes descompactados. SHA-256 `1DB7C2696FD782F829F74D9BE40B140D45FA9100E7785DFA009F99884D57ED11`. O `.zip.sha256` verifica o contêiner e `marco-estavel-etapa-4.1.manifesto.csv` espelha o manifesto interno. `artes-aprovadas.sha256.csv` fixa formatos, dimensões, tamanhos e hashes das oito artes.

A partir da raiz, restaure em um destino novo:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File out/stage4.1/restore-marco-4.1.ps1 -Destination out/stage4.1/marco-restaurado
Start-Process -FilePath (Resolve-Path out/stage4.1/marco-restaurado/WWECollection.exe).Path -WorkingDirectory (Resolve-Path out/stage4.1/marco-restaurado).Path
```

O restaurador verifica todos os arquivos e aplica somente leitura às artes. Para jogar, associe as ISOs locais de 2008–2010. Para 2011, prepare na cópia privada `ports/2011` o `default.xex` e os dados exigidos da sua instalação local, mantendo os binários do marco. Use `REX_GAME_DATA_ROOT` para a raiz dos dados locais e `SVR2011_NATIVE_SHADERS` para seu diretório `native_shaders`, como em `open-preview.ps1`. O ZIP usa caminhos relativos, omite ISOs, XEX, DLCs, saves, identidade Online e caches regeneráveis, incluindo `pipelines.bin`. O desempenho observado com caches aquecidos continua documentado no histórico. Os binários e a montagem original não mudaram.

`build.cmd` grava seus produtos na área incremental e `Update-Ports.ps1` restringe suas gravações aos binários gerenciados sob `ports/`. Preserve as artes aprovadas em qualquer preparação futura. `open-preview.ps1` confere os hashes e mantém os oito arquivos somente leitura. Se a montagem aprovada estiver incompleta, o script indica restauração em pasta separada. Esta consolidação é privada. O teto de distribuição futura permanece inferior a 1 GB.


## Candidato da revisão definitiva da ETAPA 4.1

Para aplicar as artes finais, copie `2008-background.png` a `2011-background.png` para `out/stage4.1/preview-definitiva/covers/` e reabra pelo comando acima. JPEG é aceito com extensão `.jpg`. O PNG tem prioridade. O build existente carrega os recursos no início e ao recuperar o foco. O contrato foi confirmado em fixture sem recompilar. A composição recomendada é 1920×1080, com espaço para o carrossel no centro. Consulte a auditoria de fundos em `ANALYSIS.md`.


Abra com `powershell.exe -NoProfile -ExecutionPolicy Bypass -File out/stage4.1/open-preview.ps1`. O script prepara `preview-definitiva`. Fundos autorizados pelo usuário podem ficar localmente em `preview-definitiva/covers/<ano>-background.png` ou `.jpg`. Se ausentes, usa a capa local com o compositor do COGBox. Os caches de arte não integram o pacote público.

`prepare-vulkan.cmd` prepara cada árvore privada, copiando fontes e dependências locais já fixadas. `build-vulkan.cmd` compara o conteúdo gerado e as flags guest com a composição anterior antes de transferir os objetos compatíveis. Só depois o fluxo sobe o renderer Vulkan e os objetos de aplicativo corrigidos. `test-vulkan-legados.ps1` exercita a abertura do menu com o gancho de captura e mede a saída, com a ISO em leitura. Os executáveis validados de 2009 e 2010 estão em preview-definitiva com as variantes Vulkan nomeadas por título.

## Revisão visual da ETAPA 4.1

`out/stage4.1/build.cmd` relinka o frontend com as oito abas e os fundos autorais por título. `open-preview.ps1` prepara `preview-revisao`, preservando a montagem visual anterior em `preview`. `menu-2008-vulkan/build.cmd` recompila apenas o desenho compartilhado e relinka os objetos Vulkan existentes. O novo EXE Vulkan fica somente na revisão privada. Para 2009 e 2010, as montagens Vulkan anteriores fornecem binários e runtimes. Os caches de build encontrados contêm a configuração D3D12. O relink Vulkan requer objetos correspondentes recuperados ou recompilação isolada da variante.

## Candidato privado da ETAPA 4.1

A pasta `out/stage4.1` concentra as fontes e os produtos isolados. `build.cmd` recompila `front.cpp`, `main.cpp` e `page.cpp` com os objetos e bibliotecas anteriores. Os `menu-<ano>/build.cmd` recompilam apenas `menu_look.cpp` e religam os objetos por título. No 2008–2010 reaproveitam os objetos D3D12 corrigidos da ETAPA 3, inclusive o readback candidato do 2008. No 2011, reaproveitam o build nativo. Os binários Vulkan anteriores continuam disponíveis na composição local.

Para abrir a montagem privada em desktop interativo, execute `powershell.exe -NoProfile -ExecutionPolicy Bypass -File out/stage4.1/open-preview.ps1`. A primeira abertura prepara `preview` com runtimes por título, perfil próprio e referências às mídias locais. As ISOs são abertas em leitura. A montagem usa os shader packs locais do 2011. `inventario-preliminar.csv` registra a referência da ETAPA 3 e os arquivos da 4.1 para revisão futura. É um inventário de preparação, com a decisão de redistribuição ainda pendente.

## Mídia local dos WWE 2009 e 2010

As montagens deste workspace referenciam diretamente as ISOs originais em D:. `packaging/Resolve-CollectionIso.ps1 -Title 2009` ou `-Title 2010` localiza o arquivo na raiz original do port. `stage-installed.ps1` cadastra a ISO encontrada na raiz fornecida pelo usuário e deixa de copiá-la. Os diretórios de trabalho, perfis e logs continuam privados sob `out/`. A configuração externa da montagem aprovada mudou apenas nos campos de mídia. O ZIP estável e os binários não foram recompilados nem substituídos.

## Marco estável da ETAPA 3

O ZIP privado `out/stage3/marco-estavel-etapa-3.zip` fixa os dois executáveis do launcher candidato, os D3D12 corrigidos de 2008–2010, suas variantes Vulkan, o port 2011 aprovado e os runtimes locais. Inclui idiomas, fontes, marcadores e avisos. O inventário por entrada está em `SHA256SUMS.txt` no ZIP e em `out/stage3/marco-estavel-etapa-3.sha256`. O checksum do ZIP fica em `out/stage3/marco-estavel-etapa-3.zip.sha256`. Cada entrada foi verificada após reabrir o ZIP. Para execução local, a montagem privada e as mídias continuam nos caminhos de `open-stage3-candidate.ps1`. O snapshot fixa os binários e recursos auxiliares, enquanto mídias, perfis, configurações locais e caches permanecem na montagem.

Os builds existentes foram reaproveitados. O roteiro automatizado de fechamento está em `out/stage3/test-stage3-close.ps1`. Ele usou cópias privadas dos três D3D12 corrigidos em `out/stage3/stage3-close-automation/ports/`, com resultados, hashes e capturas na mesma montagem de teste. A ETAPA 4 aguarda autorização.

## Histórico do candidato da ETAPA 3

Na retomada anterior ao aceite, foram consultados `out/stage3/integration-candidate/logs/2008/20261129-120955-5380-46188125/game.log` e o `result.txt` adjacente. Aproveite qualquer evidência registrada antes de retestar. Execute os comandos abaixo em dois PowerShells, a partir da raiz. Abra o launcher pelo PowerShell do desktop interativo.

```powershell
Set-Location -LiteralPath '<raiz do projeto>'
powershell.exe -NoProfile -ExecutionPolicy Bypass -File '.\out\stage3\watch-candidate.ps1'
# No PowerShell do desktop, a partir da mesma raiz
powershell.exe -NoProfile -ExecutionPolicy Bypass -File '.\out\stage3\open-stage3-candidate.ps1' -Readback2008
```

Valide somente o que faltar no 2008, depois 2009 e 2010 corrigidos. Em cada título confirme reconexão em luta, fechamento com código 0 e navegação no carrossel. Reutilize a aprovação do 2011. Após a aprovação, fixe o manifesto dos binários efetivos da montagem privada e feche a ETAPA 3.

As correções de encerramento D3D12 estão em `out/stage3/port<ano>-input-shutdown` para 2008, 2009 e 2010. Cada `build.cmd` compila somente o objeto de `main.cpp` com o cabeçalho local do port e religa os objetos já preparados. O 2008 reaproveita também o objeto de readback candidato. Os produtos ficam em `out/stage3/candidate/ports/<ano>` para a validação física. A referência da ETAPA 2 e os objetos de origem permanecem preservados.

Nas novas medições de 2008–2010, `measure.ps1` cria um runtime privado D3D12 por ensaio com os binários existentes e a configuração do port. O cache de origem é copiado quando disponível. `-ColdPipeline` começa com o cache do port ausente na cópia. O script mantém a ISO aberta para leitura durante a execução. O ensaio do 2011 em `measure-2011-match.ps1` aceita `-PlayerOne` para manter o jogador no controle roteirizado e permitir testar a pausa.

Para reproduzir o roteiro do 2010, use `powershell.exe -NoProfile -ExecutionPolicy Bypass -File out/stage3/measure-2010-restarts.ps1`. Acrescente `-ColdPipeline -SecondRestart` para o ensaio frio prolongado. O manifesto com 45 binários da montagem candidata está em `out/stage3/candidate-binaries-20261129.csv`.

`measure-launcher-startup.ps1` compara os launchers já compilados com capas sintéticas e usa o terceiro quadro como ponto de observação. Execute com os jogos fechados. O par zero aquece os caches. `measure-legacy-restarts.ps1` reutiliza os binários e o cache existente do título e registra a memória comprometida por tipo nos tempos solicitados.

No 2009, acrescente `-TraceRetention` à chamada de `measure-legacy-restarts.ps1 -Title 2009` para prolongar a mesma rota com mais dois reinícios. `memory-map.jsonl` inclui bytes comprometidos agrupados por tipo e alocações privadas de pelo menos 16 MiB agrupadas pela base. A leitura WDDM em `gpu-process.csv` usou os contadores `\GPU Process Memory(*)\Dedicated Usage` e `\GPU Process Memory(*)\Shared Usage` a cada 4 s, filtrando as instâncias pelo PID do jogo.

`open-stage3-candidate.ps1` mantém as ISOs abertas em leitura durante a sessão da montagem privada. A montagem usa os avisos, licenças e créditos do launcher aprovado junto aos executáveis. Os avisos dos ports ficam nos respectivos diretórios.

O candidato D3D12 do 2008 fica em `out/stage3/port2008-native-candidate`. `readback.patch` e `native_texture_mirror.cpp` registram a mudança. `build.cmd` compila somente `mirror.obj` com os flags existentes e religa a cópia com os demais objetos do NMake. A receita não precisa regenerar o guest nem o SDK. `verify-readback.cmd` executa o ensaio sintético. O binário e o runtime de teste ficam em `out/stage3/candidate/ports/2008`. `open-stage3-candidate.ps1 -Readback2008` seleciona a cópia D3D12 do 2008 e preserva o executável Vulkan aprovado como opção. `measure.ps1 -Variant candidate` permite repetir a medição do candidato mantendo a referência. Use `compare-readback.py <game.log>` para refazer a comparação por dimensões, swizzle e endian. Para exercitar apenas o motor otimizado com o launcher, execute `powershell.exe -NoProfile -ExecutionPolicy Bypass -Command '& ./out/stage3/test-integration.ps1 -Titles @(2008) -Readback2008'` a partir da raiz. A configuração para os testes físicos está em `out/stage3/VALIDACAO.md`.


`out/stage3/frontend-optimization.patch` contém a alteração isolada do frontend para preservar texturas válidas e acordar o supervisor ao terminar o processo filho. A cópia de trabalho está em `out/stage3/frontend-candidate`. `build-candidate.cmd` e a receita de benchmark `build-frontend.cmd` reutilizam os objetos MSVC, SDL3 e collection_media da ETAPA 2 e direcionam os produtos para a ETAPA 3. Os comandos dependem dos caches e dos caminhos locais já instalados.

`out/stage3/measure.ps1` usa os binários extraídos do marco estável, userdata de teste por execução e mídia existente. `test-return.ps1` usa um backend sintético e saída capturada. `storage-compact.ps1` aplica compactação NTFS reversível somente aos diretórios aceitos em `-Caches` e emite um CSV com alocação e verificação de integridade. As saídas desta rodada são `storage-results.csv` e `storage-port-objects.csv`. A montagem aprovada permanece isolada. `open-stage3-candidate.ps1` abre a montagem de validação da ETAPA 3 com cópias privadas dos executáveis e perfis e sem duplicar as mídias. A receita prepara um perfil privado separado com o cache D3D12 do WWE 2011 medido na própria máquina. A cópia inicial verifica o SHA-256 do executável e deixa um cache já existente no lugar. O cache do 2009 foi gerado pelo port na cópia privada durante a partida e fica ao lado do seu executável.

## Marco estável da ETAPA 2

A montagem aprovada continua em `out/stage2-cogbox/manual-20261128-102040`. O snapshot privado `out/stage2-cogbox/marco-estavel-etapa-2.zip` preserva os launchers, executáveis e DLLs dos quatro ports, licenças e avisos. O manifesto registra os caminhos originais e os SHA-256 dos arquivos arquivados e das dependências locais inventariadas. O checksum do ZIP está no arquivo `.zip.sha256` ao lado. Para recuperar os binários aprovados, consulte os caminhos de origem no manifesto. A montagem existente mantém mídias, capas, perfis e configurações.

## Capas da montagem experimental

Ao abrir a biblioteca, o launcher busca automaticamente as capas ausentes pelo Title ID. **BAIXAR CAPAS** atualiza as quatro entradas do catálogo. As capas válidas são gravadas em `covers/<ano>-boxart.jpg` para uso offline. Imagens importadas têm prioridade, e o carregador aceita o cache legado `<ano>-download`. A antiga seção `[Capas]` de URLs não é consultada.

A consulta usa [x360db](https://github.com/xenia-manager/x360db) por HTTPS. A fonte documenta o uso das imagens para identificação e arquivo. As imagens servem à identificação na biblioteca local e ficam fora do pacote distribuível.

## Build nativo do 2011 com Plume local

`out/stage2-cogbox/build-port2011-native.cmd` usa `plume2011-native-src`, preparado a partir do Plume local no commit fixado e dos quatro submódulos, com `port/patches/plume-svr2011.patch` aplicado. O diretório fornecido pelo usuário fica intacto. O cache `port2011-diagnostic` passou a gerar o executável nativo com `SVR2011_D3D_TRACE=OFF`. Use `--resume` para continuar no mesmo cache. O SDK instalado é localizado via `CMAKE_PREFIX_PATH`. `SVR2011_SDK_SOURCE_DIR` aponta para as fontes exatas das duas unidades de textura compiladas pelo port. Os utilitários oficiais da montagem são reutilizados.

A montagem manual recebeu o executável nativo e as cinco DLLs do SDK verificado. O backup `out/stage2-cogbox/port2011-original-2.2.6-runtime` guarda os cinco binários oficiais substituídos e seus SHA-256. Para recuperar a versão anterior nessa montagem privada, restaure os arquivos do backup em conjunto e separe a DLL experimental TracyClient. O manifesto oficial e os utilitários do port continuam preservados. A reparação oficial do port pode restaurar o executável original.

O exemplar do diagnóstico emulado está preservado em `port2011-menu-diagnostic-2b486d72e83d4d00ab5209705ed531e8` dentro de `out/stage2-cogbox`. Use esse exemplar para `check-port2011-menu.ps1`. O SDK NVIDIA DLSS 310.9.16 é opcional na configuração e necessário para reproduzir a opção DLSS em GPUs RTX. A DLL presente na instalação original é um componente de execução. Consulte a [versão oficial do SDK](https://github.com/NVIDIA/DLSS/releases/tag/v310.9.16).

A receita `out/stage2-cogbox/stage-manual-validation.ps1` cadastra o 2011 em `out/stage2-cogbox/real-2011-install-preflight/ports/2011`. Os backups de perfil da montagem continuam vindo de `out/stage1-profile-validation`. A montagem histórica conserva seu próprio diretório de trabalho. Consulte a proposta de armazenamento em `PROGRESS.md` antes de alterar as mídias compartilhadas.

A montagem histórica usa junções para oito pastas de mídia da instalação privada validada do 2011. Os arquivos compartilhados usam o atributo NTFS somente leitura. Os PACs que o port modifica ao iniciar ficam separados. Para reparar ou editar a mídia compartilhada, desfaça o compartilhamento antes de gravar nessas pastas. O registro dos atributos anteriores está na pasta de verificação indicada em `PROGRESS.md`.


## Retomada de 2026-11-28 — ETAPA 2

- Execute as receitas privadas a partir de `out/stage2-cogbox`. `build-sdk2009.cmd` e `build-sdk2010.cmd` agora passam `-DHAVE_LIBM=FALSE`. A prova do CMake estava usando link estático e detectou indevidamente `m.lib` para o SDL3 no Windows. Ambos os SDKs foram instalados. Os caches diagnósticos `port2009-diagnostic` e `port2010-diagnostic` iniciaram com `build-port-diagnostic.cmd`, renderer emulado e `SVR_D3D_CENSUS=ON` para permitir captura de shaders em sessão privada. O codegen automático confirmou os mesmos 229/347 arquivos sem reescrita.
- O 2011 está em `port2011-src/port`, com codegen concluído e ReXGlue preparado em `sdk2011-src` a partir do pin `c94f5ebdcb3c9d1a460ca48e04f9758448f8d518` e do patch upstream. A checagem `check-port2011-menu.cmd` usa esses headers. O build integral precisa do Plume em `d72379344dacd3dbf9f810f92ddc87e6de1845b1`, com submódulos e `port/patches/plume-svr2011.patch`. Use `-DPLUME_DIR=<árvore privada>`, `-DREXSDK_DIR=<sdk2011-src>` e `-DSVR_COLLECTION_MENU_DIR=<port2008-src/cogbox-menu>` no build Windows do port. O log `fetch-plume2011.log` registra o bloqueio.
- A montagem experimental privada está em `out/stage2-cogbox/manual-20261128-102040`. As fontes de capas são persistidas em `WWECollection.ini`, seção `[Capas]`, com chaves `2008`, `2009`, `2010` e `2011`. O diálogo **Capa** registra ou remove cada fonte. A abertura normal busca capas ausentes e grava em `covers/<ano>-download`. PNG e JPEG importados têm precedência. Nenhuma URL de terceiros é configurada de fábrica.
- Os builds emulados vincularam nos caches diagnósticos. A execução privada de `check-diagnostic-menu.ps1 -Title <ano> -CaptureShaders` gerou 497 entradas para 2009 e 434 para 2010. Use os conversores e entradas registrados em `shader-cache-2009.log` e `shader-cache-2010.log`. `build-port-native.cmd <ano> Vulkan` e `build-port-native.cmd <ano> D3D12` reconfiguram o mesmo cache por título, conferem o SHA-256 das unidades guest e guardam cada variante em sua própria pasta de saída. Execute uma variante por vez no mesmo título. As sessões de captura preservam suas cópias diagnósticas.
- O CMake deixou opções de MSVC em `CMAKE_C_FLAGS` ao introduzir C em caches que só compilavam C++. A receita nativa reaplica Clang para C e repõe os flags para o compilador selecionado. Ela regulariza o timestamp do stamp de codegen após conferir os hashes, pois o gerador toca o manifest depois de gravar o stamp.
- O SDK privado 2011 foi instalado. Sem o Plume, `build-port2011-diagnostic.cmd` exercita o caminho emulado `SVR2011_D3D_TRACE=ON`, com o menu a partir dos mesmos fontes. `SVR2011_BUILD_TOOLS` fica ligado por padrão e é desligado somente na receita diagnóstica para reutilizar o SDK instalado.

## Launcher

Use Windows x64, CMake 3.25 ou posterior e o workload **Desenvolvimento para desktop com C++** do Visual Studio Build Tools com MSVC x64 e Windows SDK. O Visual Studio 2026 requer uma versão do CMake que ofereça o gerador `Visual Studio 18 2026`.

Na raiz do projeto, execute:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\packaging\build.ps1
ctest --test-dir .\out\launcher -C Release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File .\packaging\test.ps1
```

O launcher fica em `out\launcher\Release\Collection.exe`. O script usa a instalação do Visual Studio indicada por `vswhere`. Para selecionar outra instalação, passe `-Generator 'Visual Studio 17 2022'` ou use outra árvore de build com CMake. O build compila o launcher e suas dependências locais e deixa os cinco clones intactos.

O miniz vem da cópia local em `launcher/cogbox/miniz` e é ligado estaticamente. Para reproduzir o ZIP da r6, use `packaging/package.ps1 -LauncherOnly -Name Collection-Windows-x64-r6` com um nome de saída livre.

## Pacote público 0.1.0 Early Access — revisão de aceitação

O candidato revisado fica em `out/Collection-Windows-x64-v0_1_0-final-review-r2.zip` (391.999 bytes compactados; oito arquivos no manifesto SHA-256). Ele contém `Collection.exe`, READMEs PT-BR/EN, `CREDITS.md`, licença MIT do projeto, avisos MIT do COGBox e miniz, aviso Unlicense do miniz e `manifest.json`. A pasta `ports/` fica vazia. Não inclui jogos, ports, DLLs de ports, mídia, artes, saves, dados pessoais, builds ou logs.

O ZIP contém a edição reduzida de gerenciamento Win32, não a interface gráfica da Etapa 4.1. `README.pt-BR.md` e `README.en.md` documentam essa diferença, os ports/mídias que o usuário precisa fornecer, a configuração por caminho local e os recursos que estão disponíveis. O pacote não contém `Collection.ini` nem caminho de máquina predefinido.

O arquivo anterior `out/Collection-Windows-x64-v0_1_0-early-access.zip` foi preservado sem substituição. O SHA-256 do ZIP é `60E6D4F98E6A613A8E79C612293730E15D4C2E062018725D487E9B6B9CB7699F`. O checkpoint privado da Etapa 4.1 também permaneceu intacto. Build, testes reais em cópias isoladas, inventário do ZIP e limites da validação estão em `TESTS.md`.

Para gerar outra saída, use um nome livre porque o script recusa sobrescrever pacotes existentes:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\packaging\package.ps1 -LauncherOnly -Name Collection-Windows-x64-v0_1_0-next
```

O candidato revisado está no workspace e não foi enviado a serviço externo.
## Ports existentes

Selecione cada título no launcher e use **Selecionar pasta do port** para indicar sua instalação existente. Também é possível cadastrar um caminho pelo terminal com `Collection.exe --set-port 2008 "D:\Jogos\SvR2008"`, alterando o ano e a pasta para cada port. A pasta precisa conter `svrYYYY.exe` e as DLLs correspondentes. Para 2008–2010, o launcher pode reconhecer uma ISO junto do executável, a mídia selecionada no próprio port ou uma pasta `assets` com `default.xex`. Para 2011, a pasta do port pode ser a instalação já extraída com `default.xex`. A mídia, os saves e as configurações permanecem nas instalações em uso. O SvR 2011 preserva seu launcher original para instalação e recursos adicionais.

Use `packaging\inspect-installations.ps1 -Port2008 <pasta> -Port2009 <pasta> -Port2010 <pasta> -Port2011 <pasta>` para verificar arquivos e arquitetura PE das quatro instalações. O comando apenas inspeciona as pastas.

Para uma montagem local independente, o script também aceita quatro distribuições Windows limpas em formato ZIP ou pasta extraída. Uma pasta de jogo já em uso deve ser cadastrada no launcher, porque pode conter a ISO, DLCs, mods, saves ou arquivos extraídos.

```powershell
.\packaging\package.ps1 `
    -Port2008 '<pasta dos ports>\SVR2008-NATIVE.zip' `
    -Port2009 '<pasta dos ports>\SVR2009-NATIVE.zip' `
    -Port2010 '<pasta dos ports>\SVR2010-NATIVE.zip' `
    -Port2011 '<pasta dos ports>\SvR2011-PC-v2.2.6.zip'
```

A montagem local fica em `out\Collection-local`. O script conserva os diretórios e avisos por título, valida o formato PE x64 dos executáveis e DLLs na raiz dos ports e rejeita tipos de mídia e caminhos de conteúdo pessoal conhecidos. As distribuições podem incluir o código refeito a partir do disco e shaders convertidos, portanto essa montagem fica para uso local. Android e Bundled Mods do 2011 ficam fora da montagem Windows e continuam disponíveis na instalação original.

Para conferir um ZIP oficial já obtido, compare `Get-FileHash -Algorithm SHA256 -LiteralPath <arquivo>` ao digest do ativo correspondente. Os valores abaixo foram confirmados na API do GitHub e identificam versões específicas.

| Título | Distribuição Windows | SHA-256 publicado |
| --- | --- | --- |
| 2008 | [v2.2.1, SVR2008-NATIVE.zip](https://github.com/nefariousjosiah/WWE-SVR2008-RECOMP/releases/tag/v2.2.1) | `5081bf0a76bcb9b59b223cf5fb349ab29939a26eb17d8505babc56924cf5f19e` |
| 2009 | [v3.0, SVR2009-NATIVE.zip](https://github.com/nefariousjosiah/WWE-SVR2009-RECOMP/releases/tag/v3.0) | `80d981b6dbf8d370f8dedf6e2ea1ee52c4733b1224121169e277d78e3935b471` |
| 2010 | [v2.2.1, SVR2010-NATIVE.zip](https://github.com/nefariousjosiah/WWE-SVR2010-RECOMP/releases/tag/v2.2.1) | `3fd1890fe01560eedc7d7ff90abe521ac91fa0cf4deded8eb165723d27653052` |
| 2011 | [v2.2.6, SvR2011-PC-v2.2.6.zip](https://github.com/KaikoClanworth1/wwe-svr2011-pc/releases/tag/v2.2.6) | `a36dcff33812471fbb7068d459f86482ab79d781269eeb2480a09332fe8eeb6e` |

O build de um port a partir da mídia local é um fluxo separado de cada upstream e requer uma cópia de trabalho fora de `upstream`. Os manifests, setups e avisos por título estão registrados no ANALYSIS.md.


## Montagem privada deste projeto

A montagem de trabalho fica em out/Collection-local. Execute Collection.exe dentro dessa pasta para usar as cópias isoladas em ports/2008, ports/2009, ports/2010 e ports/2011. Os três primeiros títulos usam as ISOs copiadas junto aos seus executáveis. O 2011 usa a árvore já extraída e validada no próprio diretório. O pacote privado contém conteúdo de jogo e destina-se exclusivamente ao uso local.

Para reconstruir a montagem privada a partir das quatro instalações, informe suas pastas e um nome de saída livre.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\packaging\stage-installed.ps1 `
    -Port2008 '<pasta dos ports>\WWE SmackDown vs Raw 2008\SVR2008-NATIVE' `
    -Port2009 '<pasta dos ports>\WWE SmackDown vs Raw 2009\SVR2009-NATIVE' `
    -Port2010 '<pasta dos ports>\WWE SmackDown vs Raw 2010\SVR2010-NATIVE' `
    -Port2011 '<pasta dos ports>\WWE SmackDown vs Raw 2011\SvR2011-PC-v2.2.6' `
    -Name 'Collection-local-nova'
```

O script usa leituras das instalações e grava em uma pasta temporária sob `out`. Publica a pasta quando as quatro verificações de mídia passam. A montagem copia os dados extraídos do 2011 e deixa a ISO redundante na origem.

## Configuração e operações locais

- O launcher mantém `Collection.ini` ao lado do executável e usa `Collection.ini.lock` para serializar alterações. Preservar o INI durante a atualização mantém as associações, mídias, API gráfica por título, último título selecionado e datas das últimas sessões. O botão **Configuração** abre o TOML do port. O SvR 2011 usa seu próprio menu de configuração e suas ferramentas nativas.
- **Saves → Fazer backup de saves** cria um ZIP em `backups/<ano>/`. Inclui `userdata` em 2008–2010, também `userdata-mods` em 2009, e `Saves` e `UserData` em 2011. O backup ignora cache, conteúdo instalado de DLC e TU e pontos de reanálise. Feche o jogo antes do backup.
- **Logs → Exportar última sessão** grava localmente em `reports/<ano>/` e inclui os arquivos disponíveis `args.txt`, `game.log` e `result.txt`. O ZIP pode conter caminhos locais.
- **DLC → Adicionar pacote STFS** verifica cabeçalho, tipo de conteúdo e Title ID antes de copiar sem sobrescrever. O destino é `dlc` em 2009/2010 e `DLC` em 2011. Ao iniciar, o port valida e instala o conteúdo. O 2011 também mantém o atalho para a pasta do DLC instalado.
- Comandos equivalentes são `--backup-saves <ano>`, `--export-session <ano>` e `--import-dlc <ano> "<pacote>"`. Para 2008–2010, `--set-backend <ano> default|d3d12|vulkan` grava a mesma configuração do seletor gráfico.

## Automação no desktop

Para repetir o teste de inicialização e encerramento dessa montagem em um desktop interativo:

    powershell -NoProfile -ExecutionPolicy Bypass -File .\packaging\test-local-launch.ps1

O script opera sobre as cópias locais, recusa associações externas, verifica a mídia, observa a janela e solicita encerramento pelo Windows. As capturas ficam em out/Collection-local/test-captures.

Para observar a tela de título e testar Enter e F1, use `-ObserveSeconds 49 -ExerciseKeyboard`. O teste envia as teclas apenas quando a janela da cópia em execução está em primeiro plano.

Para repetir o teste de minimização e restauração pela interface, use `.\packaging\test-local-return.ps1 -Titles 2009,2010,2011` em um PowerShell interativo e com a montagem privada selecionada.

O alvo de teste `collection_audio_probe` mede o pico de sinal da sessão de áudio de um PID em endpoints Windows ativos. Após compilar, execute `out\launcher\Release\collection_audio_probe.exe <PID>` enquanto o jogo estiver emitindo áudio. Pico positivo comprova sinal da aplicação no mixer. A saída física depende do dispositivo selecionado.

O harness nativo do SvR 2011 aceita `SVR2011_INPUT_FILE`, `SVR2011_CONFIG` e `SVR2011_USER_DATA` no ambiente do processo de teste. Mantenha os três caminhos sob `out/`. Esse driver substitui a entrada física durante a execução e serve somente para validar o fluxo em jogo. A sessão e os comandos anteriores estão registrados no `TESTS.md`.

## Perfis, controles e recuperação de saves

- No menu **Saves**, crie ou selecione um perfil comum aos quatro jogos. Cada jogo grava em sua própria subpasta de `profiles/<perfil>-player/<ano>/`. A opção **Dados da instalação** volta aos caminhos nativos. O port 2009 conserva a árvore independente de cada mod. O 2011 recebe `SVR2011_USER_DATA` apenas no processo do jogo e mantém saves planos em `UserData/Saves`.
- **Restaurar ZIP em novo perfil** aceita backups da coleção e ZIPs com a mesma árvore de dados. **Importar dados de outra instalação** copia os saves e metadados de uma origem local. A restauração publica uma pasta por título após conferir os caminhos e extrair o ZIP completo. Uma pasta já existente é preservada. Identifique o título de origem antes de importar um ZIP antigo de 2008–2010, que usa a raiz comum `userdata`.
- **Configuração → Compartilhar teclas deste título no perfil atual** lê os mapeamentos de teclado explícitos do TOML e os aplica aos botões virtuais correspondentes em sessões do perfil. O botão também oferece limpar os mapeamentos. Mouse, dispositivos físicos, ordem dos jogadores, opções de toque e configurações de backend de entrada continuam nos ports. As ações de gameplay mapeadas para um mesmo botão virtual podem mudar conforme o jogo.
- Pela CLI, use `--profile <nome|default>`, `--import-saves <ano> <perfil> "<ZIP ou pasta do port>"` e `--sync-controls <ano>`. A importação pela CLI cria os dados e a seleção pode ser feita com um comando separado. Nomes de perfil aceitam letras minúsculas ASCII, dígitos, hífen e sublinhado.
- O relatório local da sessão agora inclui `system.txt` com arquitetura, processadores lógicos, memória, build do Windows e adaptadores de vídeo, além dos argumentos, log, código de saída e duração. Em saídas anormais do 2011, a coleção recolhe os relatórios nativos recentes e permite incluir minidumps em **Logs → Exportar com minidumps do port** ou `--export-crash 2011`. Minidumps podem conter dados do processo.
- Para Games on Demand, selecione o cabeçalho SVOD, a pasta `.data` ou um arquivo `DataNNNN` e use **Extrair SVOD**. O leitor do COGBox verifica o título e a revisão antes de extrair para uma pasta nova. Em 2008–2010, o launcher pode usar essa pasta como mídia. O 2011 continua precisando da árvore de jogo no layout que o port espera. O layout SVOD de arquivo único fica fora da cobertura do leitor reutilizado.

## Atualização offline

Feche o launcher e os jogos. Use o SHA-256 do ZIP obtido junto da release por um canal confiável.

```powershell
.\Update-Collection.ps1 -Package '<zip da coleção>' -Sha256 '<sha256>'
.\Update-Collection.ps1 -Rollback
.\Update-Collection.ps1 -Port2011 -Package '<zip oficial do port>' -Sha256 '<sha256>'
```

Desde 30/11/2026 (pacote r2) o primeiro comando atualiza o pacote completo: confere o SHA-256 do ZIP, lê `SHA256SUMS.csv` de dentro dele (ou `manifest.json` dos pacotes `-LauncherOnly` antigos), recusa caminhos inseguros, duplicados, ausentes, fora do manifesto ou reservados a dados do usuário (`*.ini`, `covers/`, `profiles/`, `saves/`, `logs/`, `ports/`…), extrai para `.update-<guid>` na própria instalação e confere tamanho e hash de cada arquivo. Antes de trocar, copia os arquivos que serão substituídos para `update-backups\<data>-<id>\files` com `backup.csv`; depois troca um a um com `MoveFileEx` e, se algo falhar, restaura sozinho. O rollback restaura o backup mais recente ainda não restaurado, guarda o estado anterior em `before-rollback` e remove apenas os arquivos que a atualização criou e que não foram alterados. Ambos recusam executar com `WWECollection.exe` ou `Collection.exe` da instalação abertos. Limitação conhecida: o `SHA256SUMS.csv` da instalação não é substituído, porque é o próprio manifesto e não se lista. O script aceita `-Installation` para indicar outra montagem. O parâmetro `-Port2011` delega o ZIP ao updater nativo da cópia privada em `ports/2011`; 2008–2010 conservam a atualização oferecida pelos próprios ports. O ZIP público inclui o script e seus arquivos de apoio. A troca do launcher preserva os dados vizinhos, incluindo `Collection.ini`, perfis e ports.

Para testar as funções novas com dados sintéticos, execute `packaging/test-profiles-update.ps1` após o build Release.

## Atualização transacional dos ports

Na montagem privada, com os jogos fechados:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Ports.ps1 -Plan .\plano.json
powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Ports.ps1 -Recover
powershell -NoProfile -ExecutionPolicy Bypass -File .\Update-Ports.ps1 -Rollback
```

Passe `-Installation` para selecionar a montagem quando usar o script a partir do repositório. O JSON tem `schema: 1` e lista `packages`. Cada pacote declara `title`, `zip` (caminho absoluto ou relativo ao plano), `sha256` do ZIP e `files`. Cada arquivo declara `path` (nome no diretório do port), `entry` (caminho exato dentro do ZIP, com o mesmo nome de arquivo) e `sha256` de seu conteúdo. Confira a procedência do ZIP fora do mecanismo de atualização antes de elaborar o plano. Inclua o executável, o par ReXGlue/Xenos e os binários obrigatórios da variante, conforme as regras do script. O fluxo cobre substituição de binários gerenciados na raiz. Assets, dados de usuário e migrações de formato seguem o fluxo nativo e precisam de avaliação por release.

O diário `.port-update/journal.json` e as cópias anteriores permitem recuperar uma interrupção ou voltar à versão anterior do último lote. O launcher atualizado bloqueia novas sessões enquanto o lote estiver pendente. Feche também os launchers mais antigos e aguarde a conclusão antes de abrir os ports diretamente.

## Pilotos da Etapa 1

- **SvR 2011.** `--sync-pad-layouts 2011` ou **Configuração → Importar layouts dos controles físicos do 2011** captura os mapas explícitos por slot. O launcher valida a permutação e encaminha somente ao 2011 no perfil selecionado. A aplicação em jogo depende do consumidor nativo. O fluxo pode ser revertido limpando os mapas do perfil.
- **SvR 2008.** O piloto do menu está na cópia `out/stage1-menu-2008`. O launcher tem um modo optativo `--launch-experimental-menu 2008` que exige `collection-menu-v1` no diretório do port experimental. O marcador só deve ser instalado com um binário experimental validado. O contrato usa arquivos de sessão e aceita a opção de backend para o lançamento seguinte. O fluxo padrão da coleção continua usando o menu nativo.

O setup experimental exige ReXGlue SDK 0.10.0 em `c94f5ebdcb3c9d1a460ca48e04f9758448f8d518`, Plume em `e0c8871` e reblue-XenosRecomp em `339af41`. Use LLVM 20+ com o linker e o Windows SDK do Visual Studio. Em uma preparação offline, confira os commits e submódulos e aplique os três patches da cópia experimental antes de rodar `tools/windows/setup.ps1 -SkipInstall` a partir dela. O setup pula a preparação dos checkouts que já contêm `CMakeLists.txt`, inclusive a aplicação dos patches. O `assets/default.xex` já foi extraído para o codegen. Como a presença do XEX também faz o setup pular a extração integral, use a ISO privada para os testes que precisarem do disco completo. A geração do cache do renderer nativo segue o fluxo de coleta de shaders documentado no próprio setup. Mantenha todo o resultado em `out/`.

Os hashes completos resolvidos para Plume e reblue-XenosRecomp são `e0c8871b930dc1a6544bf457f2348c456b9d7e13` e `339af41df2c23dbe3256c1c377716b81a0e0fe6b`. No ambiente atual, o MSVC 14.52 exige Clang 22 ou superior. Use o LLVM 22.1.8 x64 do pacote oficial `LLVM.LLVM`. Como esse instalador disponibilizou `ld.lld.exe` sem o nome COFF `lld-link.exe`, a cópia experimental usa o mesmo executável sob o nome `toolchain-bin/lld-link.exe`, com a pasta no `PATH` do build. No CMake das dependências do SDK, o piloto aponta `MSPACK_DIR` para os arquivos reais em `libmspack/libmspack/mspack`, pois o checkout Windows materializou os links do diretório `cabextract/mspack` como arquivos de texto. Nenhum pin foi alterado.

Na cópia já preparada, o setup `tools/windows/setup.ps1 -SkipInstall` gera e compila o piloto de diagnóstico, com renderer emulado, em `out/build/win-amd64-release` dentro da pasta experimental. O script `validate-menu.ps1` dessa pasta de projeto exercita o menu no executável real e verifica o INI em `menu-validation`. O script depende do launcher r6 em `out/launcher/Release` e da ISO da montagem privada. O modo roteirizado existe apenas no código experimental.

### Retomada do renderer nativo do piloto

A captura de 449 shaders fica em `out/stage1-menu-2008/logs/shaders`. O conversor já compilado fica em `out/xenosrecomp` dentro do piloto, e o cache gerado para DXIL e SPIR-V em `generated/native/shader_cache.cpp`. Reaproveite esses arquivos, `sdk/` e `generated/default/`. A cobertura da coleta é limitada à sessão roteirizada, sem comprovação de uma partida completa.

Os builds incrementais estão em `out/build/pilot-native-vulkan` e `out/build/pilot-native-d3d12` dentro do piloto. O log é `pilot-native-build.log`. Se a compilação for interrompida, rode `cmake --build <diretório-do-build> --parallel 8` no ambiente do Visual Studio, com o Clang 22.1.8, Ninja e `toolchain-bin` no `PATH`. Preserve o cache CMake para reaproveitar os objetos. Use `validate-menu.ps1 -Variant vulkan -ObserveSeconds 15` ou `-Variant d3d12 -ObserveSeconds 15` para verificar o menu e a inicialização nativa com o launcher na pasta privada de cada teste.

### Ponto seguro de retomada — 2026-11-27

Os builds nativos continuam em out/build/pilot-native-vulkan e out/build/pilot-native-d3d12. Executáveis compilados: Vulkan SHA-256 C857EA5334BF81AEC129AA091E74715680FA5C37D811709F6147FD232371544B; D3D12 SHA-256 91EE42D5A556070011BC66A7C5E8527DB724DC896EED0B9A7A266E80747C7257. SDK, codegen e XenosRecomp não precisam ser obtidos novamente.

As validações incrementais do menu, com 60 segundos de observação, estão em menu-validation-vulkan e menu-validation-d3d12. A comparação r6 foi isolada em r6-baseline: DLLs, executáveis e TOML vieram da montagem privada out/Collection-local; a ISO foi apontada em modo somente leitura; os dados de perfil e os logs ficaram dentro dessa pasta de retomada.

O cache de shaders cobre somente os 449 shaders coletados no menu. O primeiro ensaio automatizado de partida ficou no diálogo de armazenamento e não acrescentou shaders. Não trate pipelines.bin de 640 bytes como cache completo de partida; compare-o ao arquivo de 26.068 bytes da distribuição r6 apenas como evidência da cobertura limitada. Uma nova coleta precisa percorrer menus e partida com o build SVR_D3D_CENSUS, em uma pasta de dados privada, e então regenerar shader_cache.cpp antes do próximo build nativo.

Em 27-11, cmake --build ficou por mais de um minuto em [0/2] Re-checking globbed directories durante a regeneração do Ninja. A execução foi interrompida antes de compilar qualquer objeto; os dois executáveis acima permaneceram intactos. Na próxima retomada, preserve os diretórios CMake existentes e identifique a varredura de glob antes de tentar uma regeneração completa.

Nos commits upstream atuais, 2009 e 2010 já têm SettingsMenuDialog e ativação por F1 ou Back+Start. O 2011 mantém as opções gráficas no menu do jogo e no launcher. A diferença de arquitetura está registrada na seção 13.2 de ANALYSIS.md; não há nova cópia de código nem binários de outros ports nesta pasta.

A validação estendida 2008 D3D12 (150 s) e a execução r6 de referência (150 s) estão nos logs mais recentes de menu-validation-d3d12 e r6-baseline/launcher. Após o evento nvlddmkm 153, ambas encerraram com código zero e sem DEVICE_REMOVED. A média de presents diferiu por aproximadamente 2% no menu; não há captura de frametimes. validate-menu.ps1 na cópia experimental agora aceita ObserveSeconds até 180.

O build de censo, que não usa renderer nativo, perdeu o dispositivo D3D12 em 2026-11-27 16:01:18; o evento nvlddmkm 153 do Windows coincide no horário. Sua saída foi 3221226505, sem shaders novos. Trate como falha do ensaio de diagnóstico/driver a investigar; não como falha comprovada do renderer nativo. A partida não foi validada.

O teste de menu Vulkan foi estendido para 150 s no piloto e na r6. O piloto saiu com código zero, sem shader misses nem DEVICE_REMOVED; média de 57.4 presents/s (44.4–60.0). A referência r6 saiu com código zero; média de 58.73 (56.2–60.0). Os logs ficam em menu-validation-vulkan e r6-baseline/launcher. Diferenças de aproximadamente 2.3% e um intervalo baixo no piloto não bastam para concluir regressão sem tempo de quadro e uma partida idêntica.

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

## Etapa 2 — primeira adaptação em cópia isolada

A Etapa 1 foi encerrada com a r6 como base funcional estável. A cópia de desenvolvimento em `out/stage2-cogbox` foi extraída do commit COGBox `43b3a4bb5fca92f0d7dae67d42a06bf5f821e12c`, com as licenças e os fontes de suporte exigidos pelo build original. O catálogo em `Gears2-Native/cogbox/src/games.cpp` usa os quatro títulos WWE em ordem, Title IDs e nomes de executáveis da coleção. A cópia ainda contém rotas e textos do COGBox que precisam ser adaptados antes de qualquer uso. Nenhuma compilação ou validação da nova interface foi executada.

Próxima integração: ligar seleção e sessão do carrossel ao backend da r6, substituir as rotas ativas de instalação, perfil, configuração e atualização específicas de Gears, e portar capas e textos. Validar a interface SDL3/ImGui antes de habilitar o menu próprio em jogo. O piloto 2008 permanece como referência para o contrato de sessão.

### Build da interface SDL3

A configuração CMake Windows reutiliza os headers e a biblioteca estática SDL 3.5.0 do SDK privado do piloto e os fontes Dear ImGui do COGBox. A compilação inicial Release foi iniciada e seu log está em out/stage2-cogbox/build-release.log. Após a conclusão daquela compilação, repita incrementalmente com o mesmo cache para incorporar as alterações de catálogo, capa e cadastro de mídia feitas enquanto o build estava em execução.


Na próxima execução incremental, configure COLLECTION_R6_EXE com o caminho absoluto de out/launcher/Release/Collection.exe. O pós-build copia o backend e os arquivos de localização para a pasta de saída. A interface e o backend leem Collection.ini junto dos executáveis. As rotas de cadastro devem atuar somente sobre cópias privadas. Não use a montagem estável como diretório de execução.


Em caso de LNK1136 após compilação concorrente, aguarde o processo de build que já está em execução. O rebuild de recuperação usa --clean-first somente no diretório out/stage2-cogbox/build. Consulte out/stage2-cogbox/build-recovery.log.


O executável Release inicial foi gerado, mas a captura de interface falhou antes de desenhar. O diagnóstico de inicialização retornou SDL not built with rendering support. O SDL3 pré-compilado do piloto é inadequado para este frontend. A configuração passou a usar SDL3_SOURCE, apontando para o fonte privado out/stage1-menu-2008/third_party/rexglue-sdk/thirdparty/sdl3, com SDL_RENDER habilitado e compilação separada no diretório da Etapa 2. Logs: out/stage2-cogbox/configure-sdl-render.log e out/stage2-cogbox/build-sdl-render.log. Aguarde o build ativo antes de iniciar outro.


O build SDL3 corrigido produziu WWECollection.exe em out/stage2-cogbox/build/Release. Preserve SDL3_SOURCE e COLLECTION_R6_EXE no cache para os builds incrementais. A captura library-sdl-render.bmp foi produzida com COGBOX_SHOT e COGBOX_SHOT_FRAMES=60.


O build do carrossel e das opções r6 de gráficos e controles foi concluído em build-library-review.log e build-settings-bridge.log. O alvo Release permanece em out/stage2-cogbox/build/Release e o SDL3 estático foi reutilizado nesses incrementais.


O CMake copia packaging/Update-Ports.ps1 para o diretório Release. A integração usa o PowerShell do Windows com -NoProfile, -NonInteractive e -File, respeitando a política do sistema. Consulte out/stage2-cogbox/build-updater-bridge.log para o build incremental.


O painel usa o comando original com -Installation apontando para a montagem adjacente ao executável e RemoteSigned aplicado apenas ao processo filho. Log incremental: out/stage2-cogbox/build-updater-policy.log.


### Frontend e backend privados da Etapa 2

O backend da Etapa 2 é compilado em `out/stage2-cogbox/backend`. O cache original do frontend em `out/stage2-cogbox/build` mantém a origem SDL3 com renderização e usa o executável do backend privado no parâmetro histórico `COLLECTION_R6_EXE`. Esse parâmetro indica o executável a copiar como `Collection.exe` ao lado de `WWECollection.exe`.

```powershell
cmake -S launcher -B out/stage2-cogbox/backend -G "Visual Studio 18 2026" -A x64
cmake --build out/stage2-cogbox/backend --config Release --parallel 1 -- /nodeReuse:false
$backend = (Resolve-Path out/stage2-cogbox/backend/Release/Collection.exe).Path
cmake -S out/stage2-cogbox/Gears2-Native/cogbox -B out/stage2-cogbox/build "-DCOLLECTION_R6_EXE=$backend"
cmake --build out/stage2-cogbox/build --config Release --parallel 1 -- /nodeReuse:false
```

A configuração do frontend usa `WWECollection.ini`. Os dados compartilhados com o backend ficam em `Collection.ini`. O build Release inclui o atualizador de ports, localização, licença, avisos e créditos. Para validar com dados sintéticos use `out/stage2-cogbox/test-stage2.ps1`. Para preparar os saves reais em uma montagem privada use `out/stage2-cogbox/stage-manual-validation.ps1` após compilar as duas variantes do 2008.

A adaptação experimental do port 2008 fica em `out/stage2-cogbox/port2008-src`, com `menu_look` e `menu_input` do COGBox. Os scripts `build-port2008-nmake.cmd` e `build-port2008-d3d12.cmd` devem ser executados no diretório `out/stage2-cogbox`. Eles usam Clang 22.1.8, o SDK fixado e os objetos guest já gerados do piloto, com comparação SHA-256 dos fontes antes de reutilizar os objetos. NMake progrediu após o Ninja ficar preso na detecção de ABI. A geração de cabeçalhos de shader cria seu próprio diretório.

O backend escolhe o protocolo com `collection-menu-v2` somente para a montagem experimental correspondente. Ele aplica alterações válidas após saída normal e aceita o sinal de reinício quando existe mudança efetiva. O executável Vulkan fica como `svr2008_vulkan.exe` junto do D3D12. A pasta de configuração, bibliotecas e dados continua isolada por título. O marcador v1 e a CLI antiga continuam disponíveis para o piloto da Etapa 1.


### Portabilidade do adaptador e retomada incremental

O arquivo comum `out/stage2-cogbox/port2008-src/cogbox-menu/collection_menu.inc` reúne o adaptador do menu. As cópias `port2009-src` e `port2010-src` já têm seus patches CMake e adaptações de `SettingsMenuDialog`, com `SVR_COLLECTION_MENU_DIR` como caminho do código comum. O utilitário privado `prepare-port-input.cpp` validou as ISOs e extraiu somente `default.xex` para `assets` de cada cópia de código. Reaproveite esses arquivos, os manifests e os logs `codegen-2009.log` e `codegen-2010.log`.

O SDK do 2009 usa `sdk2009-src`, `sdk2009-build` e destino de instalação `sdk2009`. Execute `build-sdk2009.cmd` do diretório da Etapa 2 somente se não houver outro build ativo. O script preserva objetos já compilados. As junções de dependências apontam para o piloto, e a aplicação do patch 2009 e o ajuste local de MSPACK foram feitos na cópia do SDK. O 2010 usa a árvore preparada `sdk2010-src`, cache `sdk2010-build` e script `build-sdk2010.cmd`. A retomada usa `-march=x86-64-v2` no código dos SDKs, conforme o preset original. Veja `build-sdk2009-resume.log` e `build-sdk2010.log` antes de iniciar outra execução. As bibliotecas terceiras já compiladas podem ser reaproveitadas.

O marcador v2 do menu é validado pelo backend para 2008–2010 quando a dupla de binários do título está presente. As cópias de 2009 e 2010 na montagem manual conservam seus ports existentes. Para 2008, os builds já concluídos em `port2008-vulkan-nmake` e `port2008-d3d12-nmake` têm a integração do menu. Os logs `build-port2008-vulkan-final.log` e `build-port2008-d3d12-final.log` registram o incremental do código compartilhado.


Após a instalação de cada SDK, rode `build-port-diagnostic.cmd 2009` ou `2010` na pasta da Etapa 2. O script usa o SDK do próprio título e o adaptador compartilhado, com renderer emulado para verificar a integração. A dupla nativa ainda precisa do cache de shaders de cada jogo. O alvo `WWECollectionRuntime` copia o backend e os avisos a cada build do frontend, inclusive quando o executável da interface já estiver atualizado.

## Candidate 0.1.0 full UI — 30/11/2026

A distribuição completa é construída em `out/publication-full-ui-0.1.0/` a partir de uma cópia isolada do fonte COGBox/Collection; o frontend target é `WWECollection.exe` e `Collection.exe` permanece como backend adjacente. O build do frontend usa SDL3 3.5.0 estático, ImGui, miniz, LZMA SDK decoder, stb_image, fontes incorporadas, collection_media e módulos COGBox. FFmpeg é desativado nesta configuração. O backend é compilado separadamente a partir de `launcher/`. O pacote inclui os três CRT DLLs app-local não modificados e os avisos em `THIRD_PARTY_NOTICES.md`.

A árvore de build é privada e não integra o ZIP público. O comando CMake efetivamente usado e seus resultados ficam registrados em `out/publication-full-ui-0.1.0/`; nenhuma fonte, SDK, port ou mídia é incorporada à distribuição.

O build final em `cmake-build-path-neutral` compila o SDL3 a partir de uma cópia isolada 3.5.0. Seis arquivos C de GPU/render/window e um header receberam apenas diretivas `#line` para trocar `__FILE__` absoluto pelo basename em mensagens de diagnóstico; upstream e fontes do projeto original ficaram intactos. Essa revisão removeu caminhos locais do executável final. O build terminou sem erros (um aviso C4005 não fatal de macro duplicada em miniz).

Artefato gerado e validado: `out/Collection-Windows-x64-v0_1_0-full-ui.zip`. O manifesto interno está no ZIP como `SHA256SUMS.csv`; sua cópia externa é `out/Collection-Windows-x64-v0_1_0-full-ui.manifest.csv`. Ambos listam os 25 arquivos de payload, sem auto-hash do manifesto.

## Pacote r7 (final) — 30/11/2026

É o comando do r6 com `-SourceContact https://github.com/tioitachinho/wwe-svr-collection/issues` e `-Name Collection-Windows-x64-v0_1_0-full-ui-r7`. Saída: 227.880.773 bytes, SHA-256 `0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`.

## Preparação da publicação — 30/11/2026

- O frontend não depende mais de `out/stage2-cogbox`: `COGBOX_UPSTREAM_ROOT` aponta por padrão para `frontend/third_party/cogbox-upstream`. Bastam `-DSDL3_SOURCE=<SDL3 3.5.0>` e `-DCOLLECTION_MEDIA_SOURCE=<raiz do projeto>\media`.
- O pacote final exige o contato da oferta de código-fonte: acrescente `-SourceContact https://...` ao comando do r6. Sem ele, o `package.ps1` recusa empacotar enquanto houver `<<CONTATO-OFERTA-FONTE>>` nos textos.

## Pacote r6 (sem DLSS) — 30/11/2026

Mesmo comando do r5 com `-Name Collection-Windows-x64-v0_1_0-full-ui-r6`. O `package.ps1` agora tira `nvngx_dlss.dll` e `NVIDIA DLSS licence.txt` do `ports/2011`, recusa qualquer binário NVIDIA restante, reescreve o `release_files.txt` do 2011 sem as linhas do que não vai no pacote (DLSS, Bundled Mods, Android) e anota isso no `SOURCE.txt`. Saída: 227.880.543 bytes, SHA-256 `5371B6F8073DED510B3E1A3BD941733BFC653B7001A6564BAE80B4EEAAEA8F45`.

## Pacote r5 — 30/11/2026

Mesmo procedimento do r3 abaixo, com o staging `out/refine-0.1.0/release-staging-r4` (`WWECollection.exe` `83C4218C05C86D8AA2519A087E8C1C7435F07FADB282CBC9CAB3FA7DA08B4219`), `-FrontendSha256 83C4218C05C86D8AA2519A087E8C1C7435F07FADB282CBC9CAB3FA7DA08B4219` e `-Name Collection-Windows-x64-v0_1_0-full-ui-r5`. Saída: 259.034.943 bytes, SHA-256 `DB59B7401DA6177DFB7FC9C20BA69B6406F4EFE2B9C33F7CE9045DBD604CA505`. Para atualizar uma instalação r2/r3, cujo script antigo não acha a própria pasta, passe `-Installation <pasta da coleção>`.

## Pacote r3 com ports (`-FullUi -WithPorts`) — 30/11/2026

Frontend: configure e compile a partir de `frontend/` numa árvore em `out/` (a do refino é `out/refine-0.1.0/build`):

```powershell
cmake -S .\frontend -B .\out\refine-0.1.0\build -G "Visual Studio 18 2026" -A x64 -DSDL3_SOURCE=<raiz do projeto>\out\publication-full-ui-0.1.0\build-inputs\sdl3-path-neutral -DCOLLECTION_MEDIA_SOURCE=<raiz do projeto>\media -DCOGBOX_UPSTREAM_ROOT=<raiz do projeto>\out\stage2-cogbox
cmake --build .\out\refine-0.1.0\build --config Release --target WWECollection
```

O staging `out/refine-0.1.0/release-staging` tem o `WWECollection.exe` novo (`01282274D09AC1D31782C2A4B666D575A07C5C57B80976845284A64A10BB0B1E`), o `Collection.exe` do r2, os três CRT DLLs e `licenses/`. O pacote:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\packaging\package.ps1 -FullUi -WithPorts `
    -ReleaseStaging .\out\refine-0.1.0\release-staging -FrontendSha256 01282274D09AC1D31782C2A4B666D575A07C5C57B80976845284A64A10BB0B1E `
    -Name Collection-Windows-x64-v0_1_0-full-ui-r3 `
    -Port2008 '<pasta dos ports>\SVR2008-NATIVE.zip' -Port2009 '<pasta dos ports>\SVR2009-NATIVE.zip' `
    -Port2010 '<pasta dos ports>\SVR2010-NATIVE.zip' -Port2011 '<pasta dos ports>\SvR2011-PC-v2.2.6.zip'
```

`-WithPorts` exige os quatro ZIPs oficiais e recusa um ZIP cujo SHA-256 difira da release fixada. `Copy-Port` deixa Android e Bundled Mods de fora e recusa mídia e dados pessoais. Cada `ports/<ano>` recebe `SOURCE.txt` (release, ZIP SHA-256, licença, repositório e commit); o 2011 recebe `LICENSE-SvR2011-port.txt` do clone em `upstream/`. `lang/` vem de `frontend/lang` (ou `-LangSource`). Saída: `out/Collection-Windows-x64-v0_1_0-full-ui-r3.zip`, 259.030.408 bytes, SHA-256 `9B36CEB8B9936B2AB0D90C7E637D9E0487A056B0717B4E0D1D1BC85A4A637073`, mais o manifesto externo idêntico ao interno.

Atualizar uma instalação existente (coleção fechada): `.\Update-Collection.ps1 -Package <zip r3> -Sha256 9B36CEB8B9936B2AB0D90C7E637D9E0487A056B0717B4E0D1D1BC85A4A637073`; desfazer: `.\Update-Collection.ps1 -Rollback`.

## Pacote completo r2 (`-FullUi`) — 30/11/2026

O modo `-FullUi` do `packaging/package.ps1` monta o pacote completo sem compilar nada. Ele usa os binários validados em `out/publication-full-ui-0.1.0/release-staging`: `WWECollection.exe`, `Collection.exe`, os três CRT DLLs e `licenses/`. Os textos vêm da raiz (`LICENSE`, `LEGAL.md`, `CHANGELOG.md`, `THIRD_PARTY_NOTICES.md`, `README.pt-BR.md`, `README.en.md`) e de `packaging/` (`CREDITS.md`, `Update-Ports.ps1`, `Update-Collection.ps1`). O script recusa se o SHA-256 de `WWECollection.exe` não for `1965DFCD…8B73` ou o de `Collection.exe` não for `250F2AEB…864F`, e recusa sobrescrever um ZIP ou manifesto existente.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\packaging\package.ps1 -FullUi
```

Saída: `out/Collection-Windows-x64-v0_1_0-full-ui-r2.zip` (27 entradas: 26 arquivos de payload + `SHA256SUMS.csv`) e o manifesto externo `out/Collection-Windows-x64-v0_1_0-full-ui-r2.manifest.csv`, idêntico ao interno (`Path,SizeBytes,SHA256`, UTF-8 sem BOM, CRLF, sem auto-hash). SHA-256 do ZIP: `45AE04C3960A34CD50476013C0A10F88C34F25A53A0AF133BA596CE90F7C81CC`. `-ReleaseStaging` e `-Name` permitem outra origem ou outro nome de saída.

Atualizar uma instalação existente para o r2 (com a coleção fechada):

```powershell
.\Update-Collection.ps1 -Package '<pasta>\Collection-Windows-x64-v0_1_0-full-ui-r2.zip' -Sha256 '45AE04C3960A34CD50476013C0A10F88C34F25A53A0AF133BA596CE90F7C81CC'
.\Update-Collection.ps1 -Rollback
```

Uma instalação v0.1.0 full-ui anterior não tem o script; use `packaging\Update-Collection.ps1 -Installation '<pasta da instalação>'` ou copie o script do r2 para a instalação.

O fonte do frontend (`WWECollection.exe`) foi copiado para `frontend/` na raiz. O `CMakeLists.txt` dessa cópia usa `COLLECTION_MEDIA_SOURCE` (padrão `../media`) e `COGBOX_UPSTREAM_ROOT` (padrão `../out/stage2-cogbox`) no lugar dos caminhos absolutos. Os cinco arquivos de Gears2/Gears3-Native que ele referencia continuam em `out/stage2-cogbox`, fora do repositório git.