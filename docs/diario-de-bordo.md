# Diário de bordo

## Missão M01

- Integrantes: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar as funções de criação e destruição de músicas.
- O que implementamos: `musica_criar` e `musica_destruir`.
- Decisão técnica e justificativa: implementar as funções de criação e destruição da estrutura de música, garantindo que a memória alocada durante sua criação fosse liberada corretamente ao final de sua utilização.
- Testes realizados: criação de música, conferência dos campos, argumentos nulos, textos maiores que os vetores e destruição de carga nula.
- Resultado: todos os testes executados passaram.
- Próxima ação: iniciar a implementação dos contratos da Lista Simplesmente Encadeada na M02.

## Missão M02 — 13/11
- Integrantes e papéis: Fernando Naum: implementação e testes; Eduardo Guimarães: relatório dos resultados.
- Objetivo: instalar o pacote incremental da M02 sem sobrescrever arquivos existentes e implementar os contratos iniciais da LSE.
- O que implementamos: `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`.
- Decisão técnica e justificativa: preservar os arquivos originais do projeto e implementar as funções diretamente em `src/lse.c`. Utilizamos Git em um repositório compartilhado para manter o histórico e permitir que a dupla trabalhasse sobre a mesma versão.
- Problema encontrado e solução: o teste inicial apresentou falha na criação da lista. Após analisar o contrato e os testes, implementamos as funções necessárias e corrigimos o tratamento de lista nula em `lse_tamanho`.
- Evidências de testes: comando `make -f missoes/M02/Makefile.incremental test_m02`. Resultado final: `M02: teste de contrato passou`. Detalhes em `docs/relatorio-testes.md`.
- Próxima ação: implementar inserção no início, percurso por callback e destruição com callback opcional na M03.

## Missão M03
- Integrantes e papéis: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar a inserção no início, o percurso por callback e a destruição da lista com callback opcional.
- O que implementamos: `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir`.
- Decisão técnica e justificativa: manter a estrutura interna `t_elem` em `src/lse.c` e utilizar callbacks para permitir o percurso dos elementos e a liberação opcional das cargas armazenadas.
- Problema encontrado e solução: ajustamos as declarações e a utilização do callback de percurso, além de corrigir os testes incrementais da missão.
- Evidências de testes: comando `make -f missoes/M03/Makefile.incremental test_m03`. Resultado: `M03: todos os testes passaram`.
- Próxima ação: implementar inserção no final, busca e remoção de elementos na M04.

## Missão M04
- Integrantes e papéis: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar operações de inserção no final, busca e remoção de elementos na Lista Simplesmente Encadeada.
- O que implementamos: `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio`.
- Decisão técnica e justificativa: utilizar callback comparador para permitir operações com diferentes tipos de carga. As funções de remoção liberam somente os nós, preservando a responsabilidade sobre as cargas armazenadas.
- Problema encontrado e solução: corrigimos a lógica de remoção, o tratamento de listas vazias e os argumentos inválidos. Também ampliamos os testes para verificar remoções da cabeça, do meio, da cauda, de elemento único e de duplicatas.
- Evidências de testes: comando `make -f missoes/M04/Makefile.incremental test_m04`. Resultado final: `M04: todos os testes passaram`. Foram verificados os cenários de lista vazia, remoção da cabeça, do meio, da cauda, de elemento único e de elementos duplicados.

## Missão M05
- Integrantes e papéis: Fernando Naum: relatório dos resultados; Eduardo Guimarães: implementação e testes.
- Objetivo: implementar a operação de inserção ordenada na Lista Simplesmente Encadeada.
- O que implementamos: `lse_inserir_ordenado`.
- Decisão técnica e justificativa: utilizar callback comparador para determinar a posição correta de inserção, permitindo operações com diferentes tipos de carga e preservando a ordem de chegada dos elementos com valores iguais.
- Problema encontrado e solução: a inserção ordenada exige o tratamento de diferentes posições da lista. Utilizamos os ponteiros `ant` e `cam` para realizar o encadeamento correto dos nós nos casos de inserção em lista vazia, início, meio e fim.
- Evidências de testes: comando `make -f missoes/M05/Makefile.incremental test_m05`. Resultado final: `M05: todos os testes passaram`. Foram verificados os cenários de inserção em lista vazia, início, meio, fim, elementos duplicados e argumentos inválidos. Os testes das missões M03 e M04 também passaram.

- Próxima ação: aguardar a M06.

## Missão M07
- Integrantes e papéis: Fernando Naum e Eduardo Guimarães.
- Objetivo: implementar o TAD Player com histórico e navegação entre músicas.
- O que implementamos: `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir`.
- Decisão técnica e justificativa: utilizar duas pilhas independentes, uma para o histórico e outra para o avanço. O player armazena referências às músicas, sem assumir sua propriedade.
- Problema encontrado e solução: foi necessário garantir que a navegação transferisse as músicas entre as pilhas sem perder referências. Também foi tratado o caso de reproduzir novamente a mesma música, sem alterar o estado do player.
- Evidências de testes: comando `make -f missoes/M07/Makefile.incremental test_m07`. Resultado: `M07: todos os testes passaram`.
- Próxima ação: atualizar o relatório de testes e revisar a documentação da missão.