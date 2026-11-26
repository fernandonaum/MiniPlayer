/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}


static void teste_vazia_inicio_meio_fim(void) {
    t_lse *l = lse_criar(); assert(l);
    int v10 = 10, v5 = 5, v20 = 20, v15 = 15;
    assert(l);

    assert(lse_inserir_ordenado(l, &v10, comparar_int) == 1);  /* vazia */
    assert(lse_inserir_ordenado(l, &v5,  comparar_int) == 1);  /* início */
    assert(lse_inserir_ordenado(l, &v20, comparar_int) == 1);  /* fim */
    assert(lse_inserir_ordenado(l, &v15, comparar_int) == 1);  /* meio */
    assert(lse_tamanho(l) == 4);

    assert(lse_remover_inicio(l) == &v5);
    assert(lse_remover_inicio(l) == &v10);
    assert(lse_remover_inicio(l) == &v15);
    assert(lse_remover_inicio(l) == &v20);
    assert(lse_tamanho(l) == 0);

    lse_destruir(l, NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);

    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);
    assert(lse_tamanho(l) == 4);

    assert(lse_remover_inicio(l) == &c);   /* id 5 vem primeiro */
    assert(lse_remover_inicio(l) == &a);   /* empates: ordem de chegada */
    assert(lse_remover_inicio(l) == &b);
    assert(lse_remover_inicio(l) == &d);
    assert(lse_tamanho(l) == 0);

    lse_destruir(l,NULL);
    
}

static void teste_invalido_e_reinsercao(void) {
    int v = 1, w = 2;
    t_lse *l = lse_criar();
    assert(l);

    assert(lse_inserir_ordenado(NULL, &v, comparar_int) == 0);  /* lista NULL */
    assert(lse_inserir_ordenado(l, &v, NULL) == 0);             /* comparador NULL */
    assert(lse_tamanho(l) == 0);                                /* nada mudou */
    assert(lse_primeiro(l) == NULL);

    assert(lse_inserir_ordenado(l, &v, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &v, comparar_int) == 1);     /* mesmo ponteiro */
    assert(lse_inserir_ordenado(l, &w, comparar_int) == 1);
    assert(lse_tamanho(l) == 3);

    assert(lse_remover_inicio(l) == &v);
    assert(lse_remover_inicio(l) == &v);
    assert(lse_remover_inicio(l) == &w);
    assert(lse_tamanho(l) == 0);

    lse_destruir(l, NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
