#include "miniplayer.h"
#include "musica.h"
#include "lse.h"
#include "player.h"
#include "persistencia.h"
#include <stdlib.h>
#include <string.h>

#include <stdio.h>
#include <ctype.h>

typedef struct {
    t_lse *biblioteca;
    t_player *player;
} t_miniplayer;

static int ler_texto(char *mensagem, char *texto, int tamanho)
{
    int caractere;

    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL) {
        return 0;
    }

    if (strchr(texto, '\n') == NULL) {
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }

        printf("Texto muito longo.\n");
        return 0;
    }

    texto[strcspn(texto, "\n")] = '\0';

    if (texto[0] == '\0') {
        printf("O campo nao pode ficar vazio.\n");
        return 0;
    }

    return 1;
}

static int ler_inteiro(char *mensagem, int *numero)
{
    char texto[100];
    char *fim;
    long valor;

    printf("%s", mensagem);

    if (fgets(texto, sizeof(texto), stdin) == NULL) {
        return 0;
    }

    valor = strtol(texto, &fim, 10);

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (fim == texto || *fim != '\0') {
        printf("Entrada invalida. Digite um numero inteiro.\n");
        return 0;
    }

    if (valor < -2147483648L || valor > 2147483647L) {
        printf("Numero fora do limite permitido.\n");
        return 0;
    }

    *numero = (int) valor;

    return 1;
}

typedef struct {
    int id;
    int ocorrencia;
    int encontrados;
} t_chave_musica;

static int comparar_id(const void *a, const void *b)
{
    const t_musica *musica = a;
    t_chave_musica *chave = (t_chave_musica *) b;

    if (musica->id != chave->id) {
        return 1;
    }

    chave->encontrados++;

    if (chave->encontrados == chave->ocorrencia) {
        return 0;
    }

    return 1;
}

static t_musica *buscar_por_ocorrencia(t_lse *biblioteca, int id, int ocorrencia)
{
    t_chave_musica chave;

    chave.id = id;
    chave.ocorrencia = ocorrencia;
    chave.encontrados = 0;

    return lse_buscar(biblioteca, &chave, comparar_id);
}

static void exibir_musica(void *carga){
    t_musica *musica = carga;
    printf("ID: %d\n", musica->id);
    printf("Titulo: %s\n", musica->titulo);
    printf("Artista: %s\n", musica->artista);
    printf("Duracao: %d\n", musica->duracao);
}

static t_musica *selecionar_musica(t_lse *biblioteca)
{
    int id;
    int ocorrencia;
    int total = 0;
    t_musica *musica;

    if (!ler_inteiro("Digite o ID da musica: ", &id)) {
        return NULL;
    }

    printf("\nMusicas encontradas com ID %d:\n\n", id);

    /* Exibe todas as musicas com o ID informado */
    ocorrencia = 1;

    musica = buscar_por_ocorrencia(biblioteca, id, ocorrencia);

    while (musica != NULL) {
        total++;

        printf("Ocorrencia %d:\n", total);
        exibir_musica(musica);
        printf("-------------------------\n");

        ocorrencia++;
        musica = buscar_por_ocorrencia(biblioteca, id, ocorrencia);
    }

    if (total == 0) {
        printf("Nenhuma musica encontrada com esse ID.\n");
        return NULL;
    }

    /* Se houver apenas uma musica, retorna automaticamente */
    if (total == 1) {
        return buscar_por_ocorrencia(biblioteca, id, 1);
    }

    /* Se houver duplicatas, solicita a ocorrencia */
    printf("Foram encontradas %d musicas com esse ID.\n", total);

    if (!ler_inteiro("Escolha a ocorrencia desejada: ", &ocorrencia)) {
        return NULL;
    }

    if (ocorrencia < 1 || ocorrencia > total) {
        printf("Ocorrencia invalida.\n");
        return NULL;
    }

    return buscar_por_ocorrencia(biblioteca, id, ocorrencia);
}


static void cadastrar_musica(t_lse *biblioteca){
    int id;
    char titulo[80];
    char artista[80];
    int duracao;
    t_musica *musica;

    if (!ler_inteiro("Digite o ID da música: ", &id)) {
    return;
}

    if (!ler_texto("Digite o titulo da musica: ", titulo, 80)) {
        return;
    }

    if (!ler_texto("Digite o artista da musica: ", artista, 80)) {
        return;
    }

    if (!ler_inteiro("Digite a duração da música: ", &duracao) || duracao <= 0) {
        printf("Duracao invalida.\n");
        return;
    }

    musica = musica_criar(id, titulo, artista, duracao);

    if (musica == NULL) {
        printf("Musica nao criada.\n");
        return;
    }

    if (!lse_inserir_fim(biblioteca, musica)) {
        printf("Erro ao colocar a musica na biblioteca.\n");
        musica_destruir(musica);
        return;
    }

    printf("Musica cadastrada.\n");
}

static void listar_musicas(t_lse *biblioteca){
    if(lse_tamanho(biblioteca) == 0){
        printf("Biblioteca vazia.");
        return;
    }
    lse_percorrer(biblioteca, exibir_musica);
}

static void buscar_musica(t_lse *biblioteca)
{
    t_musica *musica;

    musica = selecionar_musica(biblioteca);

    if (musica == NULL) {
        return;
    }

    printf("\nMusica encontrada:\n");
    exibir_musica(musica);
}

static void reproduzir_musica(t_miniplayer *miniplayer)
{
    t_musica *musica;

    musica = selecionar_musica(miniplayer->biblioteca);

    if (musica == NULL) {
        return;
    }

    if (player_reproduzir(miniplayer->player, musica)) {
        printf("Reproduzindo: %s\n", musica->titulo);
    } else {
        printf("Erro ao reproduzir musica.\n");
    }
}

static void consultar_musica_atual(t_miniplayer *miniplayer){
    t_musica *musica;
    musica = player_atual(miniplayer->player);
    
    if(musica == NULL){
        printf("Nenhuma musica esta sendo reproduzida.\n");
        return;
    }
    printf("Musica atual:\n");
    exibir_musica(musica);
}

static void enfileirar_musica(t_miniplayer *miniplayer)
{
    t_musica *musica;

    musica = selecionar_musica(miniplayer->biblioteca);

    if (musica == NULL) {
        return;
    }

    if (player_enfileirar(miniplayer->player, musica)) {
        printf("Musica adicionada a fila.\n");
    } else {
        printf("Erro ao adicionar musica a fila.\n");
    }
}

static void consultar_proxima_musica(t_miniplayer *miniplayer){
    t_musica *musica;
    musica = player_proxima(miniplayer->player);
    if(musica == NULL){
        printf("Sem musicas na fila.\n");
        return;
    }
    printf("Proxima musica:\n");
    exibir_musica(musica);
}

static void avancar_proxima_musica(t_miniplayer *miniplayer){
    if(player_proximo(miniplayer->player)){
        printf("Avancou para a proxima musica.\n");
        exibir_musica(player_atual(miniplayer->player));
    }
    else{
        printf("Nao foi possivel avancar para a proxima musica.\n");
    }
}

static void voltar_musica_anterior(t_miniplayer *miniplayer){
    if(player_anterior(miniplayer->player)){
        printf("Voltou para a musica anterior.\n");
        exibir_musica(player_atual(miniplayer->player));
    }
    else{
        printf("Nao foi possivel voltar para a musica anterior.\n");
    }
}

static void avancar_historico(t_miniplayer *miniplayer){
    if(player_avancar(miniplayer->player)){
        printf("Avancou no historico.\n");
        exibir_musica(player_atual(miniplayer->player));
    }
    else{
        printf("Nao foi possivel avancar no historico.\n");
    }
}

static void salvar_biblioteca(t_miniplayer *miniplayer){
    if(biblioteca_salvar(miniplayer->biblioteca, "biblioteca.dat")) {
        printf("Biblioteca salva com sucesso.\n");
    } else {
        printf("Erro ao salvar a biblioteca.\n");
    }
}

static void carregar_biblioteca(t_miniplayer *miniplayer, const char *caminho)
{
    t_lse *nova_biblioteca;
    t_player *novo_player;

    nova_biblioteca = biblioteca_carregar(caminho);

    if (nova_biblioteca == NULL) {
        printf("Erro ao carregar biblioteca.\n");
        return;
    }

    novo_player = player_criar();

    if (novo_player == NULL) {
        lse_destruir(nova_biblioteca, musica_destruir);
        printf("Erro ao criar o player.\n");
        return;
    }

    player_destruir(miniplayer->player);
    lse_destruir(miniplayer->biblioteca, musica_destruir);

    miniplayer->biblioteca = nova_biblioteca;
    miniplayer->player = novo_player;

    printf("Biblioteca carregada com sucesso.\n");
}

static void exibir_menu(void){
    printf("=== Mini Player ===\n");
    printf("1. Cadastrar música\n");
    printf("2. Listar músicas\n");
    printf("3. Buscar música\n");
    printf("4. Reproduzir música\n");
    printf("5. Consultar música atual\n");
    printf("6. Enfileirar música\n");
    printf("7. Consultar próxima música\n");
    printf("8. Avançar música\n");
    printf("9. Voltar música anterior\n");
    printf("10. Avançar histórico\n");
    printf("11. Salvar biblioteca\n");
    printf("12. Carregar biblioteca\n");
    printf("0. Sair\n");
    printf("===================\n");
}

static void executar_menu(t_miniplayer *miniplayer){
    int opcao;
    do{
        exibir_menu();
        if (!ler_inteiro("Escolha uma opção: ", &opcao)) {
    continue;
};
        switch(opcao){
            case 1:
                cadastrar_musica(miniplayer->biblioteca);
                break;
            case 2:
                listar_musicas(miniplayer->biblioteca);
                break;
            case 3:
                buscar_musica(miniplayer->biblioteca);
                break;
            case 4:
                reproduzir_musica(miniplayer);
                break;
            case 5:
                consultar_musica_atual(miniplayer);
                break;
            case 6:
                enfileirar_musica(miniplayer);
                break;
            case 7:
                consultar_proxima_musica(miniplayer);
                break;
            case 8:
                avancar_proxima_musica(miniplayer);
                break;
            case 9:
                voltar_musica_anterior(miniplayer);
                break;
            case 10:
                avancar_historico(miniplayer);
                break;
            case 11:
                salvar_biblioteca(miniplayer);
                break; 
            case 12:
                carregar_biblioteca(miniplayer, "biblioteca.dat");
                break;
            case 0:
                salvar_biblioteca(miniplayer);
                printf("Saindo do Mini Player.\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while(opcao!= 0);
}

t_miniplayer *miniplayer_criar(void)
{
    t_miniplayer *miniplayer;

    miniplayer = malloc(sizeof(t_miniplayer));

    if (miniplayer == NULL) {
        return NULL;
    }
    miniplayer->biblioteca = lse_criar();

    if (miniplayer->biblioteca == NULL) {
    free(miniplayer);
    return NULL;
}
    miniplayer->player = player_criar();

    if(miniplayer->player == NULL){
        lse_destruir(miniplayer->biblioteca, musica_destruir);
        free(miniplayer);
        return NULL;
    }
    return miniplayer;
}

void miniplayer_destruir(t_miniplayer *miniplayer){
    if(miniplayer == NULL){
        return;
    }
    player_destruir(miniplayer->player);
    lse_destruir(miniplayer->biblioteca, musica_destruir);
    free(miniplayer);
}

int miniplayer_executar(void){
    t_miniplayer *miniplayer;

    miniplayer = miniplayer_criar();
    if(miniplayer == NULL) {
        printf("Erro ao criar o Mini Player.\n");
        return 1;
    }
    executar_menu(miniplayer);
    miniplayer_destruir(miniplayer);

    return 0;
}

