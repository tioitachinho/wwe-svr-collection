# Roteiro oficial da WWE SmackDown vs. Raw Collection

## Diretriz permanente — importar e adaptar antes de recriar

O COGBox original é a base tecnológica, estrutural, funcional e visual do projeto. Antes de implementar um componente:

1. Localize a implementação original.
2. Identifique os arquivos, funções, recursos e dependências necessários.
3. Verifique o reaproveitamento direto.
4. Importe somente os componentes necessários.
5. Adapte exclusivamente o que for específico dos WWE.
6. Preserve os comportamentos originais sempre que tecnicamente possível.
7. Preserve licenças, créditos e atribuições aplicáveis.

Desenvolva uma implementação nova somente quando o reaproveitamento direto for comprovadamente inviável ou incompatível. Registre a justificativa técnica. Evite importar módulos inteiros quando apenas algumas funções forem necessárias.

A r6 é a base funcional estável do projeto. O objetivo é unificar os quatro SvR para Windows x64, adaptando o COGBox como base funcional, estrutural e visual e respeitando os contratos de cada recomp. Estas quatro etapas são os objetivos oficiais para as próximas sessões. A ordem é obrigatória. Antes de avançar, registre o que foi entregue, a evidência obtida e os limites técnicos aceitos.

## ETAPA 1 — Consolidação funcional

**Encerrada.** A r6 foi aceita como base funcional estável. Atualização offline transacional, diagnóstico por sessão, perfis isolados, backup, importação e restauração formam a base da adaptação. O piloto 2008 Vulkan foi aprovado manualmente e fica como referência técnica.

A verificação em jogo dos saves restaurados em 2008–2010 acompanha o fluxo da Etapa 2. O menu próprio do COGBox e a integração de controles por capacidade também passam à Etapa 2. Medição instrumentada, estabilidade prolongada e reconexão passam à Etapa 3. Migração entre versões, procedência dos pacotes e instalação limpa passam à Etapa 4.

## ETAPA 2 — Interface e integração COGBox

**Encerrada.** O usuário aprovou todos os testes manuais da montagem dos quatro jogos e confirmou o download automático das capas.

- Adaptar diretamente a interface SDL3 + Dear ImGui do COGBox, preservando estrutura reaproveitável, avisos e créditos. Substituir a identidade Gears pela identidade da coleção e localizar em português brasileiro.
- Montar a biblioteca com as quatro capas e oferecer download a partir de fontes autorizadas, armazenamento local e fallback. Identificar mídias automaticamente e aceitar importação por arrastar e soltar.
- Integrar navegação por teclado, mouse e controle, modo tela cheia e menus de configuração e gerenciamento.
- Integrar o menu próprio do COGBox nos quatro ports, com persistência e reinício por capacidade. Preservar os controles nativos e expor apenas opções suportadas. Confirmar carregamento dos saves restaurados de 2008–2010 pela nova interface.
- Verificar paridade com os fluxos das versões anteriores, incluindo CLI, acessibilidade por múltiplos dispositivos, estados de erro e retorno do jogo.

**Marco estável.** A montagem aprovada fica em `out/stage2-cogbox/manual-20261128-102040`. O snapshot privado dos binários é `out/stage2-cogbox/marco-estavel-etapa-2.zip`. O DLSS do WWE 2011 fica como pendência opcional de compatibilidade RTX.

**Critério de saída.** Os quatro títulos e os recursos da Etapa 1 estão acessíveis pela interface adaptada, com cobertura de navegação, importação e tela cheia.

## ETAPA 3 — Otimização e estabilidade

**Encerrada em 29/11/2026.** O usuário confirmou a conclusão dos testes físicos. Os logs históricos comprovam reconexão nos quatro jogos. O 2011 também encerrou com código 0 na sessão física. Nos D3D12 corrigidos de 2008–2010, três sessões automatizadas registraram renderização, encerramento com código 0 e retorno ao carrossel. As duas formas de validação compõem o aceite, com a atribuição de executáveis registrada em TESTS.md.

O marco privado está em `out/stage3/marco-estavel-etapa-3.zip`, com manifesto SHA-256. Foram preservados os resultados de abertura, cache e estabilidade por título, incluindo pelo menos dois reinícios na mesma arena em cada jogo. Os runtimes continuam isolados por título. A ETAPA 4 aguarda planejamento e autorização separados.

- Comparar partidas equivalentes, observar estabilidade prolongada e testar reconexão de controles na integração definitiva.
- Medir uso de recursos e tempos de inicialização do launcher e dos jogos. Priorizar regressões e gargalos observáveis.
- Inventariar arquivos e dependências dispensáveis. Comparar hashes, ABI, comportamento, versão e licenças antes de compartilhar componentes. Manter runtimes, diretórios de trabalho e configurações isolados quando necessário.
- Corrigir problemas de integração e validar compatibilidade dos quatro títulos, com foco nas mudanças introduzidas e nos cenários de recuperação.

**Critério de saída.** Registrar medições comparáveis e resultados de estabilidade por título. Compartilhar componentes somente após comprovar compatibilidade.

## ETAPA 4 — Empacotamento e lançamento

A versão 1.0 deve atingir a máxima equivalência funcional, visual e estrutural tecnicamente possível com o COGBox, com identidade WWE e respeito aos contratos de cada port. Recursos aplicáveis e tecnicamente viáveis fazem parte do escopo. Limites devem ser demonstrados por título, com evidência registrada.

| Subetapa | Entrega e critério |
| --- | --- |
| **4.1 — Interface e organização visual** | **Concluída em 30/11/2026.** Interface aprovada pelo usuário e consolidada em `out/stage4.1/marco-estavel-etapa-4.1.zip`. Validações e restauração em TESTS.md e BUILD.md. |
| **4.2 — Máxima paridade funcional** | **Concluída em 01/12/2026. Paridade por título em TESTS.md.** Implementar todos os fluxos equivalentes aplicáveis e tecnicamente viáveis. Registrar por recurso o suporte por título, a prova de aceite e os limites específicos de runtime, mídia e entrada. **Especificação do usuário (30/11/2026):** botão na tela de configuração para atualizar os ports quando o autor lança versão nova, com o launcher detectando a versão e avisando. **Feito:** aviso na abertura e botão "Atualizar port" na aba Jogabilidade (2008–2010 pelo `Install-PortRelease.ps1` + `Update-Ports.ps1`, transacional; 2011 pelo `SvR2011 Updater.exe --update`). **F12 do 2011 (decisão do usuário, 01/12/2026): feito.** O Collection.exe desativa o F12 (`--bind_report_problem=None`) e a aba Conteúdo tem "Relatar um problema do port" (Issues do GitHub do port), nos quatro jogos. |
| **4.3 — Instalação, atualização e recuperação** | **Concluída em 01/12/2026.** A consulta automática da coleção (botão vermelho ATUALIZAR PARA, como no COGBox) está pronta e passa a funcionar quando o repositório for público. Busca de ISOs numa pasta, caminhos refeitos ao mover a coleção, atualização e reversão da coleção e dos ports pela interface, migração r7 → nova testada com preservação de saves, perfis e configurações (TESTS.md). Automatizar identificação e instalação a partir de cópias locais. Verificar migração, recuperação e rollback com preservação de perfis, configurações e saves. |
| **4.4 — Distribuição reproduzível** | **Não iniciada.** Produzir pacote Windows x64 inferior a 1 GB, excluindo jogos, DLCs e caches gerados. Fixar inventário, SHA-256, instruções, créditos e licenças. Distribuir somente componentes com direito de redistribuição estabelecido. |
| **4.5 — Validação final** | **Não iniciada.** Validar o artefato em Windows x64 limpo e registrar por título a cobertura manual e automatizada de paridade, instalação, atualização, recuperação e regressões. |
| **4.6 — Lançamento 1.0** | **Não iniciada.** Publicar depois do aceite das subetapas, com documentação, checksums e limitações técnicas comprovadas. |

A autorização para a 4.1 foi cumprida. As demais subetapas aguardam autorização. O pacote público exclui ISOs, XEX, XEXP, assets extraídos e dados pessoais.


### Estado oficial em 30/11/2026

- ETAPA 1 — CONCLUÍDA.
- ETAPA 2 — CONCLUÍDA.
- ETAPA 3 — CONCLUÍDA.
- ETAPA 4.1 — CONCLUÍDA.
- ETAPA 4.2 — CONCLUÍDA.
- ETAPA 4.3 — CONCLUÍDA.
- ETAPA 4.4 — NÃO INICIADA.
- ETAPA 4.5 — NÃO INICIADA.
- ETAPA 4.6 — NÃO INICIADA.

**Versão 0.1.0 Early Access.** Em 30/11/2026, o usuário decidiu publicar uma versão inicial antes da 1.0: a interface completa (`WWECollection.exe` com o backend `Collection.exe`) e os quatro ports oficiais em `ports/`, sem DLSS, capas, fundos ou mídia. O usuário fornece só a ISO. **Etapa concluída em 30/11/2026.** O candidato aprovado é `out/Collection-Windows-x64-v0_1_0-full-ui-r7.zip` (SHA-256 `0C6260A581D5139B8548901DEB4A8906884ED7DE5C6834622AC3DC816FD1E525`), testado pelo usuário. O código está no repositório privado `tioitachinho/wwe-svr-collection`. A publicação (release e repositório público) aguarda ordem do usuário. A 0.1.0 não conclui nem autoriza as subetapas 4.2–4.6. Os detalhes estão em HANDOFF.md.

### Versões depois da 0.1.3 (decisão do usuário, 30/12/2026)

- **0.1.4:** SvR 2007 no launcher, como os outros jogos, e tradução para português do 2010 e do 2007 com as regras da do 2009. Só pacote de teste até o usuário aprovar.
- **0.1.5:** mudança do visual do launcher e ícones L1/R1 (LB/RB no controle de Xbox) em dois lugares, pedidos pelo usuário em 30/12/2026: nas abas das configurações (L1 à esquerda da primeira, R1 à direita da última) e na biblioteca, onde alternam entre JOGAR e CONFIGURAÇÕES. PlayStation mostra L1/R1, Xbox mostra LB/RB; sem controle, somem. L1/R1 já funcionam nas duas telas (`page.cpp`, `front.cpp`); falta mostrar os ícones. Estilo escolhido pelo usuário em 30/12/2026: a prévia v3 de 02/12 (abaixo), com o desfoque leve (escolhido entre três prévias), SMACKDOWN em azul e RAW em vermelho. **Em teste desde 30/12/2026 (0.1.5 r1).** A aba CONQUISTAS do rascunho antigo só entra se o usuário quiser.
  - Estilo v3 (descrição passada pelo assistente do projeto; a imagem não está neste PC): título no estilo do logo SmackDown VS. RAW com "COLLECTION" espaçado embaixo; faixa fina no topo vermelha, dourada e azul; linha dupla vermelha/azul acima da barra de atalhos, que fica embaixo.
  - Jogo escolhido: nome grande em branco com o ano em dourado, etiqueta vermelha inclinada com o ano e números gigantes do ano translúcidos atrás. Capas em fileira à direita, a selecionada maior e com moldura dourada. Incluir o 2007.
  - Botões: JOGAR vermelho inclinado, CONFIGURAÇÕES cinza-escuro inclinado, caixa alta condensada; no topo, botões pequenos arredondados (Música, Baixar capas, Sair). Avisos em cartões escuros que somem.
  - Fundo: arte do jogo escolhido com transição suave, escurecida nas bordas. O usuário pediu menos desfoque: arte reconhecível, mas suave (partir de cerca de metade do desfoque da v3), sem perder a leitura do texto.
  - Conferir na prévia: a descrição traz SmackDown em vermelho e RAW em azul; no launcher atual e nos logos dos jogos é o contrário.
  - Primeiro passo, quando autorizado: imagem de prévia para o usuário aprovar o desfoque, antes de mexer no launcher.
- **2008 e 2011:** sem tradução por enquanto. O 2008 não tem suporte a mods; o do 2011 depende da resposta do autor do port ao pedido que o usuário envia.

## Regras entre sessões

Preservar o progresso, as instalações originais e os cinco clones. Usar o código original do COGBox como primeira referência e testar alterações em fixtures ou cópias privadas. Reexecutar validações somente quando a mudança atingir o contrato já testado. Diferenciar implementação, teste automatizado e validação em jogo. Registrar decisões em `ANALYSIS.md` e atualizar `PROGRESS.md`, `BUILD.md` e `TESTS.md` conforme o impacto. Usar agentes e automações quando trouxerem benefício concreto. Solicitar intervenção diante de bloqueios que exijam decisão ou acesso do usuário.

