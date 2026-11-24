
#include <stdio.h>
#include <assert.h>
#include "../src/campanha/fases.h"

int main(void) {
    Fases fases;

    // Teste 1: inicializacao
    fases_inicializar(&fases);

    assert(fases_atual(&fases) == FASE_1);
    assert(fases.fases_concluidas == 0);
    assert(!fases_finalizadas(&fases));
    assert(!fases_eh_boss(&fases));

    printf("Teste 1: Inicializacao - OK\n");

    // Teste 2: avancar para a segunda fase
    assert(fases_avancar(&fases));
    assert(fases_atual(&fases) == FASE_2);
    assert(fases.fases_concluidas == 1);

    printf("Teste 2: Segunda fase - OK\n");

    // Teste 3: avancar para a terceira fase
    assert(fases_avancar(&fases));
    assert(fases_atual(&fases) == FASE_3);
    assert(fases.fases_concluidas == 2);

    printf("Teste 3: Terceira fase - OK\n");

    // Teste 4: chegada ao Boss
    assert(fases_avancar(&fases));
    assert(fases_atual(&fases) == FASE_BOSS);
    assert(fases_eh_boss(&fases));
    assert(fases.fases_concluidas == 3);

    printf("Teste 4: Fase do Boss - OK\n");

    // Teste 5: derrota do Boss
    assert(fases_avancar(&fases));
    assert(fases_finalizadas(&fases));
    assert(fases.fases_concluidas == TOTAL_FASES);
    assert(!fases_eh_boss(&fases));

    printf("Teste 5: Campanha concluida - OK\n");

    // Teste 6: impedir avancos apos a conclusao
    assert(fases_avancar(&fases) == 0);
    assert(fases.fases_concluidas == TOTAL_FASES);

    printf("Teste 6: Bloqueio de avanco - OK\n");

    // Teste 7: reinicializacao
    fases_reiniciar(&fases);

    assert(fases_atual(&fases) == FASE_1);
    assert(fases.fases_concluidas == 0);
    assert(!fases_finalizadas(&fases));

    printf("Teste 7: Reinicializacao - OK\n");

    // Teste 8: tratamento de ponteiros nulos
    fases_inicializar(NULL);
    fases_reiniciar(NULL);

    assert(fases_avancar(NULL) == 0);
    assert(fases_atual(NULL) == 0);
    assert(fases_eh_boss(NULL) == 0);
    assert(fases_finalizadas(NULL) == 0);

    printf("Teste 8: Ponteiros nulos - OK\n");

    printf("\nTodos os testes passaram!\n");

    return 0;
}
