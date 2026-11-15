# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis:
- Objetivo:
- O que implementamos:
- Decisão técnica e justificativa:
- Problema encontrado e solução:
- Evidências de testes:
- Próxima ação:

> Duplicar esta seção a cada missão e alternar os papéis na dupla.

## Missão M02 — 13/11
- Integrantes e papéis: Fernando Naum: Implementação de testes, Eduardo Guimarães: Relatório dos resultados
- Objetivo: instalar o pacote incremental da M02 sem sobrescrever arquivos e executar o teste de contrato de `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`.
- O que implementamos: Nenhuma função, conforme a orientação do professor; apenas executamos o teste e documentamos.
- Decisão técnica e justificativa: executar o teste antes de qualquer alteração para registrar o estado inicial do projeto. Passamos a usar Git em um repositório compartilhado para a dupla trabalhar sobre a mesma versão.
- Problema encontrado e solução:
- Evidências de testes: comando `make -f missoes/M02/Makefile.incremental test_m02`. Saída: teste_lista_vazia: Assertion `l != NULL && "lse_criar deve retornar uma lista valida"' failed.. Detalhes em `docs/relatorio-testes.md`.
- Próxima ação: M03, implementar a LSE: criação, tamanho, primeiro e destruição.
