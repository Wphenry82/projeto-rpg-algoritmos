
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

// Novos testes de quantidade de inimigos
{
    Fases teste_inimigos;

    fases_inicializar(&teste_inimigos);

    // Teste 9: inimigos da primeira fase
    assert(fases_quantidade_inimigos(&teste_inimigos) == 5);
    assert(fases_quantidade_boss(&teste_inimigos) == 0);
    assert(fases_total_adversarios(&teste_inimigos) == 5);

    printf("Teste 9: Inimigos da fase 1 - OK\n");

    // Teste 10: inimigos da segunda fase
    fases_avancar(&teste_inimigos);

    assert(fases_quantidade_inimigos(&teste_inimigos) == 6);
    assert(fases_quantidade_boss(&teste_inimigos) == 0);
    assert(fases_total_adversarios(&teste_inimigos) == 6);

    printf("Teste 10: Inimigos da fase 2 - OK\n");

    // Teste 11: inimigos da terceira fase
    fases_avancar(&teste_inimigos);

    assert(fases_quantidade_inimigos(&teste_inimigos) == 7);
    assert(fases_quantidade_boss(&teste_inimigos) == 0);
    assert(fases_total_adversarios(&teste_inimigos) == 7);

    printf("Teste 11: Inimigos da fase 3 - OK\n");

    // Teste 12: inimigos da batalha final
    fases_avancar(&teste_inimigos);

    assert(fases_quantidade_inimigos(&teste_inimigos) == 3);
    assert(fases_quantidade_boss(&teste_inimigos) == 1);
    assert(fases_total_adversarios(&teste_inimigos) == 4);

    printf("Teste 12: Inimigos e Boss - OK\n");

    // Teste 13: campanha concluida
    fases_avancar(&teste_inimigos);

    assert(fases_quantidade_inimigos(&teste_inimigos) == 0);
    assert(fases_quantidade_boss(&teste_inimigos) == 0);
    assert(fases_total_adversarios(&teste_inimigos) == 0);

    printf("Teste 13: Ausencia de inimigos apos conclusao - OK\n");

    // Teste 14: reinicio da campanha
    fases_reiniciar(&teste_inimigos);

    assert(fases_quantidade_inimigos(&teste_inimigos) == 5);
    assert(fases_quantidade_boss(&teste_inimigos) == 0);
    assert(fases_total_adversarios(&teste_inimigos) == 5);

    printf("Teste 14: Inimigos apos reinicio - OK\n");

    // Teste 15: ponteiros nulos e fase invalida
    assert(fases_quantidade_inimigos(NULL) == 0);
    assert(fases_quantidade_boss(NULL) == 0);
    assert(fases_total_adversarios(NULL) == 0);

    teste_inimigos.fase_atual = (TipoFase)99;

    assert(fases_quantidade_inimigos(&teste_inimigos) == 0);
    assert(fases_quantidade_boss(&teste_inimigos) == 0);
    assert(fases_total_adversarios(&teste_inimigos) == 0);

    printf("Teste 15: Dados invalidos - OK\n");
}

    printf("\nTodos os testes passaram!\n");

    return 0;
}
