#include "persistencia.h"
#include "musica.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

/* Contexto privado utilizado pelos callbacks. */
typedef struct {
    FILE *arquivo;
    int erro;
} t_contexto_persistencia;

static t_contexto_persistencia contexto;

/* Valida os dados de uma música. */
static int musica_valida(const t_musica *musica) {
    if (musica == NULL) {
        return 0;
    }

    const char *fim_titulo =
        memchr(musica->titulo, '\0', sizeof(musica->titulo));

    const char *fim_artista =
        memchr(musica->artista, '\0', sizeof(musica->artista));

    if (fim_titulo == NULL || fim_artista == NULL) {
        return 0;
    }

    size_t tamanho_titulo =
        (size_t)(fim_titulo - musica->titulo);

    size_t tamanho_artista =
        (size_t)(fim_artista - musica->artista);

    if (tamanho_titulo == 0 || tamanho_titulo > 79 ||
        tamanho_artista == 0 || tamanho_artista > 79 ||
        musica->duracao < 0) {
        return 0;
    }

    if (strchr(musica->titulo, ';') != NULL ||
        strchr(musica->artista, ';') != NULL ||
        strchr(musica->titulo, '\r') != NULL ||
        strchr(musica->titulo, '\n') != NULL ||
        strchr(musica->artista, '\r') != NULL ||
        strchr(musica->artista, '\n') != NULL) {
        return 0;
    }

    return 1;
}

/* Callback utilizado para validar todos os registros. */
static void validar_registro(void *carga) {
    if (!musica_valida(carga)) {
        contexto.erro = 1;
    }
}

/* Callback utilizado para gravar uma música no arquivo. */
static void escrever_registro(void *carga) {
    if (contexto.erro) {
        return;
    }

    const t_musica *musica = carga;

    if (fprintf(contexto.arquivo, "%d;%s;%s;%d\n",
                musica->id,
                musica->titulo,
                musica->artista,
                musica->duracao) < 0) {
        contexto.erro = 1;
    }
}

/* Salva a biblioteca em um arquivo textual. */
int biblioteca_salvar(const t_lse *biblioteca,
                      const char *caminho) {

    if (biblioteca == NULL ||
        caminho == NULL ||
        caminho[0] == '\0') {
        return 0;
    }

    /* Primeira passagem: validar antes de abrir o arquivo. */
    contexto.arquivo = NULL;
    contexto.erro = 0;

    lse_percorrer(biblioteca, validar_registro);

    if (contexto.erro) {
        return 0;
    }

    /* Segunda etapa: abrir o arquivo para escrita. */
    FILE *arquivo = fopen(caminho, "w");

    if (arquivo == NULL) {
        return 0;
    }

    contexto.arquivo = arquivo;
    contexto.erro = 0;

    /* Terceira etapa: percorrer e gravar as músicas. */
    lse_percorrer(biblioteca, escrever_registro);

    int sucesso = !contexto.erro;

    /* Verificar se o fechamento ocorreu corretamente. */
    if (fclose(arquivo) != 0) {
        sucesso = 0;
    }

    contexto.arquivo = NULL;
    contexto.erro = 0;

    return sucesso ? 1 : 0;
}

/* Converte um texto em inteiro, validando todos os caracteres. */
static int converter_inteiro(const char *texto, int *resultado) {
    if (texto == NULL || texto[0] == '\0' || resultado == NULL) {
        return 0;
    }

    const char *p = texto;

    if (*p == '+' || *p == '-') {
        p++;
    }

    if (*p == '\0') {
        return 0;
    }

    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        p++;
    }

    errno = 0;
    char *fim;
    long valor = strtol(texto, &fim, 10);

    if (errno == ERANGE || *fim != '\0' ||
        valor < INT_MIN || valor > INT_MAX) {
        return 0;
    }

    *resultado = (int)valor;
    return 1;
}

/* Lê uma linha, detectando excesso de tamanho e NUL embutido. */
static int ler_linha(FILE *arquivo, char *linha, size_t capacidade) {
    size_t tamanho = 0;
    int caractere;

    while ((caractere = fgetc(arquivo)) != EOF) {
        if (caractere == '\0') {
            return -1;
        }

        if (caractere == '\n') {
            if (tamanho > 0 && linha[tamanho - 1] == '\r') {
                tamanho--;
            }

            linha[tamanho] = '\0';
            return 1;
        }

        if (tamanho >= capacidade - 1) {
            return -1;
        }

        linha[tamanho++] = (char)caractere;
    }

    if (ferror(arquivo)) {
        return -1;
    }

    if (tamanho == 0) {
        return 0;
    }

    linha[tamanho] = '\0';
    return 1;
}

/* Converte uma linha do arquivo em uma música. */
static t_musica *interpretar_linha(char *linha) {
    char *campo1 = strchr(linha, ';');

    if (campo1 == NULL) {
        return NULL;
    }

    *campo1 = '\0';
    campo1++;

    char *campo2 = strchr(campo1, ';');

    if (campo2 == NULL) {
        return NULL;
    }

    *campo2 = '\0';
    campo2++;

    char *campo3 = strchr(campo2, ';');

    if (campo3 == NULL) {
        return NULL;
    }

    *campo3 = '\0';
    campo3++;

    /* Rejeita campos extras. */
    if (strchr(campo3, ';') != NULL) {
        return NULL;
    }

    int id;
    int duracao;

    if (!converter_inteiro(linha, &id) ||
        !converter_inteiro(campo3, &duracao) ||
        duracao < 0) {
        return NULL;
    }

    size_t tamanho_titulo = strlen(campo1);
    size_t tamanho_artista = strlen(campo2);

    if (tamanho_titulo == 0 || tamanho_titulo > 79 ||
        tamanho_artista == 0 || tamanho_artista > 79 ||
        strchr(campo1, '\r') != NULL ||
        strchr(campo2, '\r') != NULL) {
        return NULL;
    }

    return musica_criar(id, campo1, campo2, duracao);
}

/* Carrega uma biblioteca a partir de um arquivo textual. */
t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') {
        return NULL;
    }

    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        return NULL;
    }

    t_lse *biblioteca = lse_criar();

    if (biblioteca == NULL) {
        fclose(arquivo);
        return NULL;
    }

    char linha[256];
    int resultado;
    int erro = 0;

    while ((resultado = ler_linha(arquivo, linha, sizeof(linha))) == 1) {
        t_musica *musica = interpretar_linha(linha);

        if (musica == NULL) {
            erro = 1;
            break;
        }

        if (!lse_inserir_fim(biblioteca, musica)) {
            musica_destruir(musica);
            erro = 1;
            break;
        }
    }

    if (resultado == -1 || ferror(arquivo)) {
        erro = 1;
    }

    if (fclose(arquivo) != 0) {
        erro = 1;
    }

    if (erro) {
        lse_destruir(biblioteca, musica_destruir);
        return NULL;
    }

    return biblioteca;
}

