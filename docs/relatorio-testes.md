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

## Memória

Nas missões M01 a M07, foram realizados testes de criação, destruição, inserção, remoção, navegação e tratamento de argumentos inválidos.

A responsabilidade pela liberação das cargas foi mantida conforme os contratos de cada TAD. Na M06 e na M07, as estruturas Pilha e Player liberam seus próprios nós e estruturas, sem destruir as músicas armazenadas.

### Comandos executados

```bash
make -f missoes/M02/Makefile.incremental test_m02
make -f missoes/M03/Makefile.incremental test_m03
make -f missoes/M04/Makefile.incremental test_m04
make -f missoes/M05/Makefile.incremental test_m05
make -f missoes/M06/Makefile.incremental test_m06
make -f missoes/M07/Makefile.incremental test_m07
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

### M07
- Comando executado: `make -f missoes/M07/Makefile.incremental test_m07`
- Resultado obtido: `M07: todos os testes passaram.`
- Status: APROVADO.

### Testes de regressão
- As missões M02, M03, M04, M05, M06 e M07 foram executadas individualmente e passaram.
- O comando `make test` apresentou falha no teste da fila, relacionado à implementação da M08 (`fila_criar`).
- Essa falha não está relacionada aos testes específicos da M07.


### Conclusão geral

As implementações das missões M01 a M07 foram verificadas por meio dos respectivos testes incrementais.

Os testes confirmaram o funcionamento das operações de criação e destruição de músicas, das funcionalidades da Lista Simplesmente Encadeada, da Pilha e da navegação entre músicas no Player.

As missões M02, M03, M04, M05, M06 e M07 foram aprovadas em suas execuções individuais.