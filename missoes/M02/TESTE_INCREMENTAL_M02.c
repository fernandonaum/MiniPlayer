/* M02: teste adicional, sem modificar arquivos existentes. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL && "lse_criar deve retornar uma lista valida");
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    lse_destruir(l, NULL);
}

static void teste_lista_nula(void) {
    assert(lse_tamanho(NULL) == 0);
    assert(lse_primeiro(NULL) == NULL);
}

static void teste_destruir_lista_nula(void) {
    lse_destruir(NULL, NULL);
}

static void teste_primeiro_nao_altera_tamanho(void) {
    t_lse *l = lse_criar();

    assert(l != NULL);
    lse_primeiro(l);
    assert(lse_tamanho(l) == 0);

    lse_destruir(l, NULL);
}

static void teste_criar_e_destruir_varias(void) {
    for (int i = 0; i < 100; i++) {
        t_lse *l = lse_criar();
        assert(l != NULL);
        lse_destruir(l, NULL);
    }
}

int main(void) {
    teste_lista_vazia();
    teste_lista_nula();
    teste_destruir_lista_nula();
    teste_primeiro_nao_altera_tamanho();
    teste_criar_e_destruir_varias();

    puts("M02: teste de contrato passou.");
    return 0;
}
