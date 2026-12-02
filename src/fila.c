#include "fila.h"
#include "lse.h"
#include <stdlib.h>

struct fila {
    t_lse *lista;
};

t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof(t_fila));

    if (f == NULL) {
        return NULL;
    }

    f->lista = lse_criar();

    if (f->lista == NULL) {
        free(f);
        return NULL;
    }

    return f;
}

int fila_enfileirar(t_fila *f, void *carga) {
    if (f == NULL) {
        return 0;
    }

    return lse_inserir_fim(f->lista, carga);
}

void *fila_desenfileirar(t_fila *f) {
    if (f == NULL) {
        return NULL;
    }

    return lse_remover_inicio(f->lista);
}

void *fila_frente(const t_fila *f) {
    if (f == NULL) {
        return NULL;
    }

    return lse_primeiro(f->lista);
}

void fila_destruir(t_fila *f, void (*destruir_carga)(void *)) {
    if (f == NULL) {
        return;
    }

    lse_destruir(f->lista, destruir_carga);
    free(f);
}
