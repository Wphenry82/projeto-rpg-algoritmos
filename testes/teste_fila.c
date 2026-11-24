
#include <stdio.h>
#include <assert.h>
#include "../src/estruturas/fila.h"

// Combatente ficticio, utilizado apenas nos testes
struct Combatente {
    char nome[30];
    int vida;
    int velocidade;
};

// Exibe a ordem atual dos combatentes
void exibir_fila(Fila *fila) {
    NoFila *atual = fila->inicio;

    printf("Fila: ");

    while (atual != NULL) {
        printf("%s -> ", atual->participante->nome);
        atual = atual->prox;
    }

    printf("NULL\n");
}

int main(void) {
    Fila fila;

    Combatente mago = {"Mago", 100, 20};
    Combatente tank = {"Tank", 150, 10};
    Combatente goblin = {"Goblin", 80, 15};
    Combatente assassino = {"Assassino", 90, 25};

    // Teste 1: inicializacao
    fila_inicializar(&fila);

    assert(fila_vazia(&fila));
    assert(fila.tamanho == 0);

    printf("Teste 1: OK\n");

    // Teste 2: insercao ordenada por iniciativa
    assert(fila_inserir_iniciativa(&fila, &tank, 12));
    assert(fila_inserir_iniciativa(&fila, &mago, 28));
    assert(fila_inserir_iniciativa(&fila, &goblin, 19));
    assert(fila_inserir_iniciativa(&fila, &assassino, 24));

    assert(fila.tamanho == 4);
    assert(fila_frente(&fila) == &mago);

    printf("\nTeste 2: OK\n");
    exibir_fila(&fila);

    // Teste 3: rotacao de turno
    Combatente *atual = fila_desenfileirar(&fila);

    assert(atual == &mago);
    assert(fila_enfileirar(&fila, atual));
    assert(fila_frente(&fila) == &assassino);

    printf("\nTeste 3: OK\n");
    exibir_fila(&fila);

    // Teste 4: remocao de combatente derrotado
    goblin.vida = 0;

    assert(fila_remover(&fila, &goblin));
    assert(fila.tamanho == 3);

    printf("\nTeste 4: OK\n");
    exibir_fila(&fila);

    // Teste 5: remover participante inexistente
    assert(fila_remover(&fila, &goblin) == 0);

    printf("\nTeste 5: OK\n");

    // Teste 6: liberar memoria
    fila_liberar(&fila);

    assert(fila_vazia(&fila));
    assert(fila.tamanho == 0);
    assert(fila.inicio == NULL);
    assert(fila.fim == NULL);

    printf("\nTeste 6: OK\n");

    // Teste 7: operacoes em fila vazia
    assert(fila_desenfileirar(&fila) == NULL);
    assert(fila_frente(&fila) == NULL);

    printf("\nTeste 7: OK\n");

    printf("\nTodos os testes passaram!\n");

    return 0;
}
