
#include <stdio.h>
#include <assert.h>
#include "../src/campanha/campanha.h"

int main(void) {
    Campanha campanha;

    // Teste 1: inicializacao da campanha
    campanha_inicializar(&campanha);

    assert(campanha_fase_atual(&campanha) == FASE_1);
    assert(campanha_tentativas(&campanha) == 3);
    assert(campanha.vitorias == 0);
    assert(campanha.derrotas == 0);
    assert(!campanha_concluida(&campanha));

    printf("Teste 1: Inicializacao - OK\n");

    // Teste 2: primeira vitoria
    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_AVANCOU);

    assert(campanha_fase_atual(&campanha) == FASE_2);
    assert(campanha.vitorias == 1);
    assert(campanha_tentativas(&campanha) == 3);

    printf("Teste 2: Primeira vitoria - OK\n");

    // Teste 3: primeira derrota
    assert(campanha_registrar_derrota(&campanha)
           == CAMPANHA_TENTAR_NOVAMENTE);

    assert(campanha_tentativas(&campanha) == 2);
    assert(campanha_fase_atual(&campanha) == FASE_2);
    assert(campanha.derrotas == 1);

    printf("Teste 3: Primeira derrota - OK\n");

    // Teste 4: vitoria nao restaura tentativas
    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_AVANCOU);

    assert(campanha_fase_atual(&campanha) == FASE_3);
    assert(campanha_tentativas(&campanha) == 2);
    assert(campanha.vitorias == 2);

    printf("Teste 4: Preservacao das tentativas - OK\n");

    // Teste 5: segunda derrota
    assert(campanha_registrar_derrota(&campanha)
           == CAMPANHA_TENTAR_NOVAMENTE);

    assert(campanha_tentativas(&campanha) == 1);
    assert(campanha_fase_atual(&campanha) == FASE_3);
    assert(campanha.derrotas == 2);

    printf("Teste 5: Segunda derrota - OK\n");

    // Teste 6: terceira derrota reinicia a campanha
    assert(campanha_registrar_derrota(&campanha)
           == CAMPANHA_REINICIADA);

    assert(campanha_fase_atual(&campanha) == FASE_1);
    assert(campanha_tentativas(&campanha) == 3);
    assert(campanha.vitorias == 0);
    assert(campanha.derrotas == 0);
    assert(campanha.fases.fases_concluidas == 0);

    printf("Teste 6: Reinicio automatico - OK\n");

    // Teste 7: progressao ate o Boss
    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_AVANCOU);

    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_AVANCOU);

    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_AVANCOU);

    assert(campanha_fase_atual(&campanha) == FASE_BOSS);
    assert(campanha.vitorias == 3);

    printf("Teste 7: Chegada ao Boss - OK\n");

    // Teste 8: derrota do Boss
    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_CONCLUIDA);

    assert(campanha_concluida(&campanha));
    assert(campanha.vitorias == 4);
    assert(campanha.fases.fases_concluidas == 4);

    printf("Teste 8: Campanha concluida - OK\n");

    // Teste 9: bloqueio apos conclusao
    assert(campanha_registrar_vitoria(&campanha)
           == CAMPANHA_ERRO);

    assert(campanha_registrar_derrota(&campanha)
           == CAMPANHA_ERRO);

    assert(campanha.vitorias == 4);
    assert(campanha_tentativas(&campanha) == 3);

    printf("Teste 9: Bloqueio apos conclusao - OK\n");

    // Teste 10: reinicio manual
    campanha_reiniciar(&campanha);

    assert(campanha_fase_atual(&campanha) == FASE_1);
    assert(campanha_tentativas(&campanha) == 3);
    assert(campanha.vitorias == 0);
    assert(campanha.derrotas == 0);
    assert(!campanha_concluida(&campanha));

    printf("Teste 10: Reinicio manual - OK\n");

    // Teste 11: tratamento de ponteiros nulos
    campanha_inicializar(NULL);
    campanha_reiniciar(NULL);

    assert(campanha_registrar_vitoria(NULL)
           == CAMPANHA_ERRO);

    assert(campanha_registrar_derrota(NULL)
           == CAMPANHA_ERRO);

    assert(campanha_tentativas(NULL) == 0);
    assert(campanha_fase_atual(NULL) == 0);
    assert(campanha_concluida(NULL) == 0);

    printf("Teste 11: Ponteiros nulos - OK\n");

    printf("\nTodos os testes passaram!\n");

    return 0;
}
