# MiniPlayer

Projeto integrador da disciplina **ICC002 — 2026/2**, desenvolvido em linguagem C. O MiniPlayer é um reprodutor de músicas com execução **simulada**, biblioteca, fila de reprodução, histórico de navegação e persistência em arquivo.

## Funcionalidades

- Cadastro de músicas com ID, título, artista e duração.
- Listagem de todas as músicas cadastradas.
- Busca de músicas pelo ID.
- Reprodução simulada de uma música selecionada.
- Consulta da música atualmente selecionada.
- Fila de reprodução: adicionar músicas, consultar a próxima e avançar para ela.
- Navegação pelo histórico: voltar à música anterior e avançar novamente.
- Salvamento e carregamento da biblioteca em arquivo.
- Validação de entradas e tratamento de estruturas vazias e operações inválidas.

> **Importante:** o programa não reproduz áudio. Ele simula o controle de uma reprodução por meio das estruturas de dados implementadas no projeto.

## Tecnologias

- Linguagem C (padrão C11).
- GCC.
- Make.
- Estruturas de dados implementadas no projeto: Lista Simplesmente Encadeada (LSE), Pilha e Fila.

## Como compilar e executar

É necessário ter o GCC e o Make instalados.

Na pasta raiz do projeto, execute:

```bash
make
./build/miniplayer
```

Para remover os arquivos gerados pela compilação:

```bash
make clean
```

## Como utilizar

Ao iniciar, o programa apresenta um menu textual:

| Opção | Operação |
|---|---|
| 1 | Cadastrar música |
| 2 | Listar músicas |
| 3 | Buscar música |
| 4 | Reproduzir música |
| 5 | Consultar música atual |
| 6 | Adicionar música à fila |
| 7 | Consultar próxima música da fila |
| 8 | Avançar para a próxima música da fila |
| 9 | Voltar para a música anterior |
| 10 | Avançar no histórico |
| 11 | Salvar biblioteca |
| 12 | Carregar biblioteca |
| 0 | Salvar a biblioteca e sair |

Para selecionar uma música, o programa solicita o **ID** e a **ocorrência** desse ID na biblioteca. A ocorrência começa em 1 e segue a ordem em que as músicas aparecem na listagem. Esse critério permite selecionar registros mesmo quando existem músicas com IDs repetidos.

A opção **Avançar música** consome o primeiro item da fila e o define como música atual. A opção **Avançar histórico** não consome a fila: ela recupera uma música anteriormente visitada depois de uma operação de voltar.

## Persistência dos dados

A biblioteca é salva no arquivo `biblioteca.dat`, localizado na pasta raiz do projeto. O formato utilizado é textual, com um registro por linha:

```text
ID;TITULO;ARTISTA;DURACAO
```

Exemplo:

```text
1;Pais e Filhos;Legiao Urbana;300
2;O Sol;Vitor Kley;210
```

O salvamento também ocorre ao selecionar a opção de saída. Ao carregar a biblioteca, o programa primeiro tenta construir a nova biblioteca e um novo player. Se o carregamento falhar, a sessão atual é preservada. Quando o carregamento é concluído, o player anterior é destruído antes da biblioteca antiga.

A persistência contempla somente a **biblioteca**. A fila, a música atual e o histórico não são gravados no arquivo; por isso, uma nova sessão inicia com o player vazio.

Os campos de título e artista não podem estar vazios nem conter `;`, quebra de linha ou exceder o limite de 79 caracteres. A duração deve ser um valor não negativo no arquivo de persistência; no cadastro pela aplicação, deve ser maior que zero.

## Organização do projeto

```text
MiniPlayer-main-5/
├── include/              # Interfaces públicas dos TADs
├── src/                  # Implementações e aplicação principal
├── tests/                # Testes unitários e programas de demonstração
├── missoes/              # Testes e arquivos incrementais das missões
│   ├── M02/
│   ├── ...
│   ├── M10/
│   └── M11/
├── docs/                 # Documentação de arquitetura, contratos e testes
├── data/                 # Arquivos de dados do projeto
├── Makefile
├── biblioteca.dat        # Arquivo de persistência utilizado pela aplicação
└── README.md
```

### Principais módulos

| Arquivo | Responsabilidade |
|---|---|
| `musica.c` / `musica.h` | Criação e destruição de registros de música. |
| `lse.c` / `lse.h` | Implementação da Lista Simplesmente Encadeada genérica. |
| `pilha.c` / `pilha.h` | TAD Pilha implementado utilizando a LSE. |
| `fila.c` / `fila.h` | TAD Fila implementado utilizando a LSE. |
| `player.c` / `player.h` | Controle da música atual, fila e histórico de navegação. |
| `persistencia.c` / `persistencia.h` | Salvamento e carregamento da biblioteca. |
| `miniplayer.c` / `miniplayer.h` | Menu e integração dos módulos da aplicação. |
| `main.c` | Ponto de entrada do programa. |

## Estruturas de dados e gerenciamento de memória

### Lista Simplesmente Encadeada (LSE)

A LSE é a estrutura-base do projeto. Cada nó armazena um ponteiro genérico (`void *carga`) e um ponteiro para o próximo nó. Assim, a lista não depende do tipo de dado armazenado.

A LSE mantém referências para o primeiro e o último nó, além da quantidade de elementos. Ela oferece operações de inserção, remoção, busca, percurso e inserção ordenada.

### Pilha

A pilha reutiliza a LSE e segue a política **LIFO** (*Last In, First Out*): o último elemento inserido é o primeiro a sair. No MiniPlayer, duas pilhas são utilizadas para controlar o histórico de músicas e a navegação de avanço.

### Fila

A fila também reutiliza a LSE e segue a política **FIFO** (*First In, First Out*): o primeiro elemento inserido é o primeiro a sair. No MiniPlayer, ela armazena as próximas músicas que serão selecionadas para reprodução.

### Propriedade das músicas

A biblioteca é responsável por possuir e destruir as músicas. O player, a fila e as pilhas mantêm apenas referências às músicas; não são proprietários desses registros. Por esse motivo, o player é destruído antes da biblioteca, evitando referências para músicas que já foram liberadas.

## Testes

Para compilar e executar os testes unitários disponibilizados no Makefile principal:

```bash
make test
```

Para executar os testes incrementais das missões incluídas no projeto:

```bash
make test_missoes
```

Para executar especificamente o teste de integração da M11:

```bash
make test_m11
```

Para executar o teste M11 com AddressSanitizer e UndefinedBehaviorSanitizer:

```bash
make test_m11_san
```

Os testes devem ser executados a partir da pasta raiz. Os alvos de teste compilam os respectivos executáveis dentro de `build/`.

> Os comandos acima documentam como executar a suíte. Consulte `docs/relatorio-testes.md` para verificar quais testes foram efetivamente executados e seus resultados registrados.

## Documentação complementar

- `docs/arquitetura.md` — visão da arquitetura e da integração dos módulos.
- `docs/contratos.md` — contratos das operações dos TADs.
- `docs/diario-de-bordo.md` — registro do desenvolvimento por missão.
- `docs/relatorio-testes.md` — comandos, cenários e resultados dos testes.
- `GUIA_ESTUDANTE.md` — orientações fornecidas para o desenvolvimento.
- `missoes/M11/ENUNCIADO.md` — requisitos da etapa de integração e testes finais.

## Escopo

O projeto integra os TADs desenvolvidos ao longo das missões M01–M11 em uma aplicação de terminal. A reprodução é simulada e o foco está na implementação e integração das estruturas de dados, no gerenciamento de memória, na navegação entre músicas e na persistência da biblioteca.
