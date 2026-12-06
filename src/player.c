#include "player.h"
#include "pilha.h"
#include <stdlib.h>
#include "fila.h"

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));

    if (p == NULL) {
        return NULL;
    }

    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    p->fila = fila_criar();

    if (p->historico == NULL || p->avanco == NULL || p->fila == NULL) {
        pilha_destruir(p->historico, NULL);
        pilha_destruir(p->avanco, NULL);
        fila_destruir(p->fila, NULL);
        free(p);
        return NULL;
    }

    return p;
}


int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }

    if (p->atual == m) {
        return 1;
    }

    if (p->atual != NULL) {
        if (!pilha_empilhar(p->historico, p->atual)) {
            return 0;
        } 
    }

    p->atual = m;

    while (pilha_desempilhar(p->avanco) != NULL) {
    }//a limpeza só acontece depois que a música atual é empilhada com sucesso no histórico.

    return 1;
}


int player_anterior(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    if (pilha_topo(p->historico) == NULL) {
        return 0;
    }

    if (!pilha_empilhar(p->avanco, p->atual)) {
        return 0;
    }

    p->atual = pilha_desempilhar(p->historico);

    return 1;
}


int player_avancar(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    if (pilha_topo(p->avanco) == NULL) {
        return 0;
    }

    if (!pilha_empilhar(p->historico, p->atual)) {
        return 0;
    }

    p->atual = pilha_desempilhar(p->avanco);

    return 1;
}

int player_enfileirar(t_player *p, t_musica *m){
    if(p == NULL || m == NULL){
        return 0;
    }
    return fila_enfileirar(p->fila, m);
}

t_musica *player_proxima( const t_player *p){
    if(p == NULL){
        return NULL;
    }
    return fila_frente(p->fila);
}

int player_proximo(t_player *p){
    if(p == NULL){
        return 0;
    }
    t_musica *m = fila_frente(p->fila);
    if(m == NULL){
        return 0;
    }
    if(!player_reproduzir(p, m)){
        return 0;
    }
    fila_desenfileirar(p->fila);
    return 1;
}

t_musica *player_atual(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }

    return p->atual;
}

void player_destruir(t_player *p) {
    if (p == NULL) {
        return;
    }

    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->fila, NULL);

    free(p);
}