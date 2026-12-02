# Relatório de testes

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar e musica_destruir | Criar música com dados válidos e depois destruí-la | Ponteiro válido, campos armazenados corretamente e destruição sem erro | `test_musica: OK` | Aprovado |
| T02 | M02 | lse_criar | Criar lista nova (teste inicial) | Ponteiro não nulo | `Assertion l != NULL` falhou; programa abortado | Falha inicial registrada |
| T03 | M02 | lse_tamanho | Lista recém-criada | Retorna 0 | Verificado na execução final; passou | Aprovado |
| T04 | M02 | lse_primeiro | Lista vazia | Retorna NULL | Verificado na execução final; passou | Aprovado |
| T05 | M02 | lse_destruir | Lista vazia | Chamada sem erro | Verificado na execução final; passou | Aprovado |
| T06 | M02 | Contratos da LSE | Lista nula e lista vazia | Retornos conforme contrato | Testes de contrato passaram | Aprovado |
| T07 | M03 | lse_inserir_inicio | Inserção de três inteiros | Elementos encadeados na ordem correta | Teste passou | Aprovado |
| T08 | M03 | lse_percorrer | Percorrer lista com três elementos | Visitar elementos na ordem esperada | Teste passou | Aprovado |
| T09 | M03 | Carga genérica | Inserção de string e inteiro | Armazenar diferentes tipos de carga | Teste passou | Aprovado |
| T10 | M03 | lse_destruir | Destruição com callback | Liberar as cargas utilizando callback | Duas cargas destruídas corretamente | Aprovado |
| T11 | M04 | lse_inserir_fim | Inserção de três elementos | Manter a ordem de inserção | Teste passou | Aprovado |
| T12 | M04 | lse_buscar | Elementos presentes e ausentes | Retornar carga encontrada ou NULL | Teste passou | Aprovado |
| T13 | M04 | lse_remover | Remoção da cabeça, meio e cauda | Remover somente o elemento correspondente | Teste passou | Aprovado |
| T14 | M04 | lse_remover_inicio | Lista vazia e lista com vários elementos | Retornar a carga removida ou NULL e atualizar o tamanho | Teste passou | Aprovado |
| T15 | M04 | lse_remover_inicio | Lista com um único elemento | Retornar a carga e deixar a lista vazia | Teste passou | Aprovado |
| T16 | M04 | lse_remover | Elementos duplicados | Remover somente a primeira ocorrência | Teste passou | Aprovado |
| T17 | M04 | Carga genérica | Busca e remoção de música por ID | Comparação utilizando callback | Teste passou | Aprovado |
| T18 | M01 | musica_criar | Título NULL | Retornar NULL | Teste passou | Aprovado |
| T19 | M01 | musica_criar | Artista NULL | Retornar NULL | Teste passou | Aprovado |
| T20 | M01 | musica_criar | Título ou artista com 80 caracteres | Retornar NULL sem ultrapassar os vetores | Teste passou | Aprovado |
| T21 | M01 | musica_destruir | Destruir carga NULL | Não provocar erro | Teste passou | Aprovado |
| T22 | M05 | lse_inserir_ordenado | Lista vazia e inserção no início, meio e fim | Manter a lista ordenada e atualizar o tamanho | Teste passou | Aprovado |
| T23 | M05 | lse_inserir_ordenado | Elementos duplicados | Preservar a ordem de chegada | Teste passou | Aprovado |
| T24 | M05 | lse_inserir_ordenado | Lista nula e comparador nulo | Retornar 0 sem modificar a lista | Teste passou | Aprovado |
| T25 | M05 | lse_inserir_ordenado | Reinserção da mesma carga | Permitir a inserção e atualizar o tamanho | Teste passou | Aprovado |
| T26 | M05 | Carga genérica | Inserção ordenada de músicas por ID | Comparação utilizando callback | Teste passou | Aprovado |
| T27 | M06 | pilha_criar | Criar pilha vazia | Retornar pilha válida | Teste passou | Aprovado |
| T28 | M06 | pilha_empilhar | Empilhar elementos | Elementos adicionados ao topo | Teste passou | Aprovado |
| T29 | M06 | pilha_desempilhar | Desempilhar elementos | Retornar elementos na ordem LIFO | Teste passou | Aprovado |
| T30 | M06 | pilha_topo | Consultar topo | Retornar o elemento sem removê-lo | Teste passou | Aprovado |
| T31 | M06 | pilha_destruir | Destruir pilha | Liberar estrutura sem erro | Teste passou | Aprovado |
| T32 | M07 | player_criar | Criar player | Player sem música atual e com pilhas vazias | Teste passou | Aprovado |
| T33 | M07 | player_reproduzir | Reproduzir músicas diferentes | Atualizar música atual e histórico | Teste passou | Aprovado |
| T34 | M07 | player_anterior | Navegar para música anterior | Recuperar música do histórico | Teste passou | Aprovado |
| T35 | M07 | player_avancar | Avançar na navegação | Recuperar música da pilha de avanço | Teste passou | Aprovado |
| T36 | M07 | player_reproduzir | Reproduzir a mesma música | Manter o estado sem alterações | Teste passou | Aprovado |
| T37 | M07 | Navegação independente | Utilizar dois players | Manter históricos independentes | Teste passou | Aprovado |
| T38 | M07 | Argumentos inválidos | Utilizar player ou música NULL | Retornar valores previstos pelo contrato | Teste passou | Aprovado |
| T39 | M08 | fila_criar | Criar fila vazia | Retornar fila válida | Teste passou | Aprovado |
| T40 | M08 | fila_enfileirar | Inserir elementos na fila | Inserir no final, preservando FIFO | Teste passou | Aprovado |
| T41 | M08 | fila_desenfileirar | Remover elementos | Retornar na ordem FIFO | Teste passou | Aprovado |
| T42 | M08 | fila_frente | Consultar fila não vazia | Retornar o primeiro elemento sem removê-lo | Teste passou | Aprovado |
| T43 | M08 | fila_destruir | Destruir fila com callback | Liberar cargas restantes utilizando callback | Teste passou | Aprovado |
| T44 | M08 | Argumentos inválidos | Utilizar fila NULL | Retornos conforme contrato | Teste passou | Aprovado |
| T45 | M08 | LSE com ponteiro fim | Inserções e remoções em diferentes posições | Verificar o funcionamento da lista após inserções e remoções, incluindo lista vazia e elemento único | Teste passou | Aprovado |
| T46 | M08 | lse_inserir_fim | Análise da implementação | Inserção no final com complexidade O(1) | Código utiliza diretamente o ponteiro `fim`, sem percorrer a lista | Verificado |




## Casos-limite

- Argumentos nulos na criação de música: verificados na M01.
- Textos maiores que a capacidade dos vetores: verificados na M01.
- Destruição de ponteiro nulo: verificada na M01.
- Estrutura vazia: coberta na M02, M03 e M04.
- Estrutura com um elemento: verificada nos testes de remoção da M04.
- Chave inexistente: verificada nos testes de busca e remoção da M04.
- Elementos duplicados: verificado na M04, removendo somente a primeira ocorrência.
- Argumentos inválidos: verificados na M04, incluindo lista nula e comparador nulo.
- Carga genérica: verificada na M03 e M04 com inteiros, strings e estrutura de música.
- Falha de alocação: não simulada. As funções possuem verificações para tratar retorno NULL de malloc.
- Inserção ordenada: verificada na M05 em lista vazia, início, meio e fim.
- Estabilidade de elementos duplicados: verificada na M05.
- Reinserção da mesma carga: verificada na M05.
- Argumentos inválidos na inserção ordenada: verificados na M05, incluindo lista nula e comparador nulo.
- Fila vazia: verificada na M08, incluindo consulta à frente e desenfileiramento.
- Ordem FIFO: verificada na M08 com inserções e remoções consecutivas.
- Filas independentes: verificado o funcionamento de duas filas distintas.
- Propriedade das cargas: verificado na M08 que a carga removida é retornada ao chamador e não é liberada pela Fila; as cargas restantes podem ser liberadas pelo callback de destruição.
- Callback de destruição: verificada a liberação das cargas restantes ao destruir a fila.
- Argumentos inválidos na Fila: verificados com fila NULL.
- Ponteiro fim da LSE: verificada sua atualização em inserções e remoções, incluindo lista vazia e elemento único.
- Otimização: a inserção no final utiliza diretamente o ponteiro fim, sem percorrer a lista.
- Pilha vazia: verificada na M06 (`pilha_topo` e `pilha_desempilhar` retornam NULL).
- Reuso após esvaziar: verificado na M06.
- Intercalação de empilhar, consultar e desempilhar: verificada na M06 pelo teste próprio `intercalacao`.
- Pilhas independentes: verificado o funcionamento de duas pilhas distintas.
- Propriedade das cargas na Pilha: a carga desempilhada volta ao chamador sem ser liberada; na destruição, o callback libera somente as cargas restantes.
- Argumentos inválidos na Pilha: verificados com pilha NULL.
- Falha de alocação em `pilha_criar`: tratada (libera a pilha se a lista falhar), mas não simulada.


## Memória


Nas missões M01 a M08, foram realizados testes de criação, destruição, inserção, remoção, navegação e tratamento de argumentos inválidos.

A responsabilidade pela liberação das cargas foi mantida conforme os contratos de cada TAD. Na M06 e na M07, as estruturas Pilha e Player liberam seus próprios nós e estruturas, sem destruir as músicas armazenadas. Na M08, a Fila permite liberar as cargas restantes por meio de callback, enquanto elementos removidos são retornados ao chamador sem serem destruídos.


### Comandos executados

```bash
make -f missoes/M02/Makefile.incremental test_m02
make -f missoes/M03/Makefile.incremental test_m03
make -f missoes/M04/Makefile.incremental test_m04
make -f missoes/M05/Makefile.incremental test_m05
make -f missoes/M06/Makefile.incremental test_m06
make -f missoes/M07/Makefile.incremental test_m07
make -f missoes/M08/Makefile.incremental test_m08
make test
```

### M02
- Comando executado: `make -f missoes/M02/Makefile.incremental test_m02`
- Resultado obtido: `M02: teste de contrato passou.`
- Status: APROVADO.

### M03
- Comando executado: `make -f missoes/M03/Makefile.incremental test_m03`
- Resultado obtido: `M03: todos os testes passaram.`
- Status: APROVADO.

### M04
- Comando executado: `make -f missoes/M04/Makefile.incremental test_m04`
- Resultado obtido: `M04: todos os testes passaram.`
- Status: APROVADO.

### M05
- Comando executado: `make -f missoes/M05/Makefile.incremental test_m05`
- Resultado obtido: `M05: todos os testes passaram.`
- Status: APROVADO.

### M06
- Comando executado: `make -f missoes/M06/Makefile.incremental test_m06`
- Resultado obtido: `M06: todos os testes passaram.`
- Status: APROVADO.

### M07
- Comando executado: `make -f missoes/M07/Makefile.incremental test_m07`
- Resultado obtido: `M07: todos os testes passaram.`
- Status: APROVADO.

### M08
- Comando executado: `make -f missoes/M08/Makefile.incremental test_m08`
- Resultado obtido: `M08: testes aprovados`.
- Status: APROVADO.

### Testes de regressão
- As missões M02, M03, M04, M05, M06, M07 e M08 foram executadas individualmente e passaram.
- O comando `make test` foi executado com sucesso.
- Resultados: `test_musica: OK`, `test_lse: OK`, `test_pilha: OK` e `test_fila: OK`.


### Conclusão geral

As implementações das missões M01 a M08 foram verificadas por meio dos respectivos testes incrementais.

Os testes confirmaram o funcionamento das operações de criação e destruição de músicas, das funcionalidades da Lista Simplesmente Encadeada, da Pilha, da navegação entre músicas no Player e da Fila.

A otimização da LSE também foi validada, garantindo a inserção no final em O(1) por meio do ponteiro `fim`.

As missões M02, M03, M04, M05, M06, M07 e M08 foram aprovadas em suas execuções individuais. O teste geral `make test` também foi executado com sucesso.
