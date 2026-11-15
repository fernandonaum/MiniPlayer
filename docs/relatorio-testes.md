# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos | ponteiro não nulo e campos corretos | preencher | pendente |

| T02 | M02 | lse_criar | criar lista nova | ponteiro não nulo | `Assertion l != NULL` falhou; programa abortado | falha esperada (função ainda é stub) |
| T03 | M02 | lse_tamanho | lista recém-criada | retorna 0 | não executado (teste abortou em T02) | pendente |
| T04 | M02 | lse_primeiro | lista vazia | retorna NULL | não executado (teste abortou em T02) | pendente |
| T05 | M02 | lse_destruir | lista vazia | chamada sem erro | não executado (teste abortou em T02) | pendente |

## Casos-limite
- Estrutura vazia:
- Estrutura com um elemento:
- Chave inexistente:
- Falha de alocação (discutir estratégia de simulação):

- Estrutura vazia: coberta pelo teste da M02 (lista recém-criada: tamanho 0 e primeiro NULL).
- Estrutura com um elemento: não coberta na M02 (ainda não há inserção).
- Chave inexistente: não coberta na M02 (ainda não há busca).
- Falha de alocação: não testada na M02. `lse_criar` devolve `NULL` se o `malloc` falhar; a simulação ficará para uma missão posterior.

## Memória
Registrar comandos de compilação, ferramentas utilizadas e problemas corrigidos.

- Comando: `make -f missoes/M02/Makefile.incremental test_m02`
- Flags: `-std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`
- Ferramentas: GCC, Make e Git.

