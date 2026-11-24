
#include <stdlib.h>
#include "fila.h"

// Inicializa os ponteiros e o tamanho da fila
void fila_inicializar(Fila *fila) {
    if (fila == NULL)
        return;

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
}

// Insere um combatente em ordem decrescente
// de iniciativa, antes do inicio da batalha
int fila_inserir_iniciativa(Fila *fila,
                           Combatente *participante,
                           int valor_iniciativa) {

    if (fila == NULL || participante == NULL)
        return 0;

    NoFila *novo = malloc(sizeof(NoFila));

    if (novo == NULL)
        return 0;

    novo->participante = participante;
    novo->iniciativa = valor_iniciativa;
    novo->prox = NULL;

    // Caso a fila esteja vazia
    if (fila->inicio == NULL) {
        fila->inicio = novo;
        fila->fim = novo;
    }

    // Caso o novo participante tenha maior iniciativa
    else if (valor_iniciativa >
             fila->inicio->iniciativa) {

        novo->prox = fila->inicio;
        fila->inicio = novo;
    }

    // Procura a posicao correta para inserir
    else {
        NoFila *atual = fila->inicio;

        while (atual->prox != NULL &&
               atual->prox->iniciativa >= valor_iniciativa) {

            atual = atual->prox;
        }

        novo->prox = atual->prox;
        atual->prox = novo;

        // Atualiza o fim, se necessario
        if (novo->prox == NULL)
            fila->fim = novo;
    }

    fila->tamanho++;

    return 1;
}

// Insere um participante no final da fila
// Utilizada durante a rotacao dos turnos
int fila_enfileirar(Fila *fila,
                   Combatente *participante) {

    if (fila == NULL || participante == NULL)
        return 0;

    NoFila *novo = malloc(sizeof(NoFila));

    if (novo == NULL)
        return 0;

    novo->participante = participante;
    novo->iniciativa = 0;
    novo->prox = NULL;

    if (fila->inicio == NULL) {
        fila->inicio = novo;
        fila->fim = novo;
    } else {
        fila->fim->prox = novo;
        fila->fim = novo;
    }

    fila->tamanho++;

    return 1;
}

// Remove o primeiro participante da fila
Combatente *fila_desenfileirar(Fila *fila) {

    if (fila_vazia(fila))
        return NULL;

    NoFila *removido = fila->inicio;

    Combatente *participante = removido->participante;

    fila->inicio = removido->prox;

    // Se o ultimo no foi removido
    if (fila->inicio == NULL)
        fila->fim = NULL;

    free(removido);

    fila->tamanho--;

    return participante;
}

// Consulta o primeiro participante
Combatente *fila_frente(Fila *fila) {

    if (fila_vazia(fila))
        return NULL;

    return fila->inicio->participante;
}

// Remove um participante especifico da fila
int fila_remover(Fila *fila,
                 Combatente *participante) {

    if (fila_vazia(fila) || participante == NULL)
        return 0;

    NoFila *atual = fila->inicio;
    NoFila *anterior = NULL;

    // Procura o participante
    while (atual != NULL &&
           atual->participante != participante) {

        anterior = atual;
        atual = atual->prox;
    }

    // Participante nao encontrado
    if (atual == NULL)
        return 0;

    // Remocao do primeiro no
    if (anterior == NULL)
        fila->inicio = atual->prox;
    else
        anterior->prox = atual->prox;

    // Remocao do ultimo no
    if (atual == fila->fim)
        fila->fim = anterior;

    free(atual);

    fila->tamanho--;

    return 1;
}

// Verifica se a fila esta vazia
int fila_vazia(Fila *fila) {
    return fila == NULL || fila->inicio == NULL;
}

// Libera toda a memoria dos nos da fila
void fila_liberar(Fila *fila) {

    if (fila == NULL)
        return;

    while (!fila_vazia(fila))
        fila_desenfileirar(fila);
}
