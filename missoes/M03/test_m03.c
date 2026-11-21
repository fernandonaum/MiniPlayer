/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"

static int valores_esperados[] = {30, 20, 10};
static int indice = 0;

static void verificar_ordem(void *carga) {
    int valor = *(int *)carga;

    assert(indice < 3);
    assert(valor == valores_esperados[indice]);

    indice++;
}

static int cargas_destruidas = 0;

static void destruir_int(void *carga) {
    assert(carga != NULL);

    free(carga);
    cargas_destruidas++;
}
static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();

    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    lse_percorrer(l, verificar_ordem);
    assert(indice == 0);

    lse_destruir(l, NULL);
}


static void teste_encadeamento_e_percurso(void) {
    int a = 10, b = 20, c = 30;

    t_lse *l = lse_criar();
    assert(l != NULL);

    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);

    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == &c);

    indice = 0;
    lse_percorrer(l, verificar_ordem);

    assert(indice == 3);

    lse_destruir(l, NULL);
}

static void teste_carga_generica(void) {
    char nome[] = "MiniPlayer";
    int numero = 42;

    t_lse *l = lse_criar();
    assert(l != NULL);

    assert(lse_inserir_inicio(l, nome) == 1);
    assert(lse_inserir_inicio(l, &numero) == 1);

    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == &numero);

    assert(lse_remover_inicio(l) == &numero);
    assert(lse_primeiro(l) == nome);

    assert(lse_tamanho(l) == 1);

    lse_destruir(l, NULL);
}


static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);

    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));

    assert(a != NULL);
    assert(b != NULL);

    *a = 10;
    *b = 20;

    assert(lse_inserir_inicio(l, a) == 1);
    assert(lse_inserir_inicio(l, b) == 1);

    cargas_destruidas = 0;

    lse_destruir(l, destruir_int);

    assert(cargas_destruidas == 2);
}

int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    puts("M03: todos os testes passaram.");
    return 0;
}
