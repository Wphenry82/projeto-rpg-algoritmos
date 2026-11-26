
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>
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

    // Teste 8: calculo da iniciativa
    assert(fila_calcular_iniciativa(20, 15) == 35);
    assert(fila_calcular_iniciativa(10, 5) == 15);

    printf("\nTeste 8: Calculo da iniciativa - OK\n");

    // Teste 9: limites validos do dado
    assert(fila_calcular_iniciativa(10, 1) == 11);
    assert(fila_calcular_iniciativa(10, 20) == 30);

    printf("Teste 9: Limites do dado - OK\n");

    // Teste 10: velocidade zero
    assert(fila_calcular_iniciativa(0, 1) == 1);
    assert(fila_calcular_iniciativa(0, 20) == 20);

    printf("Teste 10: Velocidade zero - OK\n");

    // Teste 11: velocidade negativa
    assert(fila_calcular_iniciativa(-1, 10) == -1);
    assert(fila_sortear_iniciativa(-10) == -1);

    printf("Teste 11: Velocidade negativa - OK\n");

    // Teste 12: valores invalidos do dado
    assert(fila_calcular_iniciativa(10, 0) == -1);
    assert(fila_calcular_iniciativa(10, -1) == -1);
    assert(fila_calcular_iniciativa(10, 21) == -1);

    printf("Teste 12: Dados invalidos - OK\n");

    // Teste 13: protecao contra overflow
    assert(fila_calcular_iniciativa(INT_MAX, 1) == -1);
    assert(fila_calcular_iniciativa(INT_MAX - 1, 1)
           == INT_MAX);
    assert(fila_calcular_iniciativa(INT_MAX - 20, 20)
           == INT_MAX);
    assert(fila_sortear_iniciativa(INT_MAX) == -1);

    printf("Teste 13: Protecao contra overflow - OK\n");

    // Teste 14: sorteios aleatorios
    {
        int i;
        int iniciativa;

        srand(12345);

        for (i = 0; i < 10000; i++) {
            iniciativa = fila_sortear_iniciativa(20);

            assert(iniciativa >= 21);
            assert(iniciativa <= 40);
        }
    }

    printf("Teste 14: 10000 sorteios - OK\n");

    // Teste 15: insercao automatica
    goblin.vida = 80;

    assert(fila_inserir_automatico(
        &fila, &mago, mago.velocidade));

    assert(fila_inserir_automatico(
        &fila, &tank, tank.velocidade));

    assert(fila_inserir_automatico(
        &fila, &goblin, goblin.velocidade));

    assert(fila_inserir_automatico(
        &fila, &assassino, assassino.velocidade));

    assert(fila.tamanho == 4);

    printf("Teste 15: Insercao automatica - OK\n");

    // Teste 16: verifica toda a ordenacao
    {
        NoFila *no = fila.inicio;

        while (no != NULL && no->prox != NULL) {
            assert(no->iniciativa >=
                   no->prox->iniciativa);

            no = no->prox;
        }

        assert(no == fila.fim);
        assert(fila.fim->prox == NULL);
    }

    printf("Teste 16: Ordenacao automatica - OK\n");
    exibir_fila(&fila);

    // Teste 17: verifica a iniciativa de cada combatente
    {
        NoFila *no = fila.inicio;

        while (no != NULL) {
            assert(no->iniciativa >=
                   no->participante->velocidade + 1);

            assert(no->iniciativa <=
                   no->participante->velocidade + 20);

            no = no->prox;
        }
    }

    printf("Teste 17: Iniciativas individuais - OK\n");

    // Teste 18: parametros invalidos
    assert(fila_inserir_automatico(
        NULL, &mago, 20) == 0);

    assert(fila_inserir_automatico(
        &fila, NULL, 20) == 0);

    assert(fila_inserir_automatico(
        &fila, &mago, -1) == 0);

    assert(fila_inserir_automatico(
        &fila, &mago, INT_MAX) == 0);

    assert(fila.tamanho == 4);

    printf("Teste 18: Parametros invalidos - OK\n");

    fila_liberar(&fila);

    // Teste 19: desempate por ordem de insercao
    assert(fila_inserir_iniciativa(&fila, &mago, 30));
    assert(fila_inserir_iniciativa(&fila, &tank, 30));
    assert(fila_inserir_iniciativa(&fila, &goblin, 30));

    assert(fila_desenfileirar(&fila) == &mago);
    assert(fila_desenfileirar(&fila) == &tank);
    assert(fila_desenfileirar(&fila) == &goblin);
    assert(fila_vazia(&fila));

    printf("Teste 19: Desempate de iniciativa - OK\n");

    // Teste 20: rotacao apos insercao automatica
    assert(fila_inserir_automatico(&fila, &mago, 20));
    assert(fila_inserir_automatico(&fila, &tank, 10));
    assert(fila_inserir_automatico(&fila, &goblin, 15));

    {
        Combatente *primeiro = fila_frente(&fila);

        assert(fila_desenfileirar(&fila) == primeiro);
        assert(fila_enfileirar(&fila, primeiro));
        assert(fila.fim->participante == primeiro);
        assert(fila.tamanho == 3);
    }

    fila_liberar(&fila);

    assert(fila_vazia(&fila));
    assert(fila.tamanho == 0);
    assert(fila.inicio == NULL);
    assert(fila.fim == NULL);

    printf("Teste 20: Rotacao automatica - OK\n");

    printf("\nTodos os testes passaram!\n");

    return 0;
}
