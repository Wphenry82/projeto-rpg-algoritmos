
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/campanha/recompensas.h"

int main(void) {
    ProbabilidadesRecompensa p;
    Recompensa r;

    int sorte;
    int valor;
    int fase;
    int i;
    int contagem[5];

    // Teste 1: Sorte minima
    p = recompensas_probabilidades(0);

    assert(p.pocao == 45);
    assert(p.equipamento == 30);
    assert(p.arma == 20);
    assert(p.lendaria == 5);

    printf("Teste 1: Sorte minima - OK\n");

    // Teste 2: Sorte intermediaria
    p = recompensas_probabilidades(50);

    assert(p.pocao == 30);
    assert(p.equipamento == 30);
    assert(p.arma == 25);
    assert(p.lendaria == 15);

    printf("Teste 2: Sorte intermediaria - OK\n");

    // Teste 3: Sorte maxima
    p = recompensas_probabilidades(100);

    assert(p.pocao == 15);
    assert(p.equipamento == 30);
    assert(p.arma == 30);
    assert(p.lendaria == 25);

    printf("Teste 3: Sorte maxima - OK\n");

    // Teste 4: Sorte abaixo do limite
    p = recompensas_probabilidades(-50);

    assert(p.lendaria == 5);
    assert(p.pocao == 45);

    printf("Teste 4: Limite inferior - OK\n");

    // Teste 5: Sorte acima do limite
    p = recompensas_probabilidades(150);

    assert(p.lendaria == 25);
    assert(p.pocao == 15);

    printf("Teste 5: Limite superior - OK\n");

    // Teste 6: soma das probabilidades
    for (sorte = 0; sorte <= 100; sorte++) {
        p = recompensas_probabilidades(sorte);

        assert(p.pocao >= 0);
        assert(p.equipamento >= 0);
        assert(p.arma >= 0);
        assert(p.lendaria >= 0);

        assert(p.pocao + p.equipamento +
               p.arma + p.lendaria == 100);
    }

    printf("Teste 6: Soma das probabilidades - OK\n");

    // Teste 7: arma lendaria
    r = recompensas_determinar(FASE_1, 0, 5);

    assert(r.tipo == RECOMPENSA_LENDARIA);
    assert(r.quantidade == 1);

    printf("Teste 7: Arma lendaria - OK\n");

    // Teste 8: arma comum
    r = recompensas_determinar(FASE_1, 0, 6);

    assert(r.tipo == RECOMPENSA_ARMA);
    assert(r.quantidade == 1);

    printf("Teste 8: Arma comum - OK\n");

    // Teste 9: equipamento
    r = recompensas_determinar(FASE_1, 0, 26);

    assert(r.tipo == RECOMPENSA_EQUIPAMENTO);
    assert(r.quantidade == 1);

    printf("Teste 9: Equipamento - OK\n");

    // Teste 10: pocao
    r = recompensas_determinar(FASE_1, 0, 56);

    assert(r.tipo == RECOMPENSA_POCAO);
    assert(r.quantidade == 1);

    printf("Teste 10: Pocao - OK\n");

    // Teste 11: fases invalidas
    r = recompensas_determinar((TipoFase)0, 50, 10);

    assert(r.tipo == RECOMPENSA_NENHUMA);
    assert(r.quantidade == 0);

    r = recompensas_determinar((TipoFase)99, 50, 10);

    assert(r.tipo == RECOMPENSA_NENHUMA);
    assert(r.quantidade == 0);

    printf("Teste 11: Fases invalidas - OK\n");

    // Teste 12: valores de sorteio invalidos
    r = recompensas_determinar(FASE_1, 50, 0);

    assert(r.tipo == RECOMPENSA_NENHUMA);
    assert(r.quantidade == 0);

    r = recompensas_determinar(FASE_1, 50, 101);

    assert(r.tipo == RECOMPENSA_NENHUMA);
    assert(r.quantidade == 0);

    printf("Teste 12: Sorteios invalidos - OK\n");

    // Teste 13: todas as combinacoes validas
    for (fase = FASE_1; fase <= FASE_BOSS; fase++) {
        for (sorte = 0; sorte <= 100; sorte++) {

            p = recompensas_probabilidades(sorte);

            for (i = 0; i < 5; i++)
                contagem[i] = 0;

            for (valor = 1; valor <= 100; valor++) {
                r = recompensas_determinar(
                    (TipoFase)fase,
                    sorte,
                    valor
                );

                assert(r.tipo >= RECOMPENSA_POCAO);
                assert(r.tipo <= RECOMPENSA_LENDARIA);
                assert(r.quantidade == 1);

                contagem[r.tipo]++;
            }

            assert(contagem[RECOMPENSA_NENHUMA] == 0);
            assert(contagem[RECOMPENSA_POCAO] == p.pocao);
            assert(contagem[RECOMPENSA_EQUIPAMENTO]
                   == p.equipamento);
            assert(contagem[RECOMPENSA_ARMA] == p.arma);
            assert(contagem[RECOMPENSA_LENDARIA]
                   == p.lendaria);
        }
    }

    printf("Teste 13: 40400 combinacoes validas - OK\n");

    // Teste 14: sorteios aleatorios
    srand(12345);

    for (i = 0; i < 10000; i++) {
        r = recompensas_sortear(FASE_BOSS, 50);

        assert(r.tipo >= RECOMPENSA_POCAO);
        assert(r.tipo <= RECOMPENSA_LENDARIA);
        assert(r.quantidade == 1);
    }

    printf("Teste 14: 10000 sorteios aleatorios - OK\n");

    // Teste 15: nomes das recompensas
    assert(strcmp(
        recompensas_nome(RECOMPENSA_NENHUMA),
        "Nenhuma recompensa"
    ) == 0);

    assert(strcmp(
        recompensas_nome(RECOMPENSA_POCAO),
        "Pocao"
    ) == 0);

    assert(strcmp(
        recompensas_nome(RECOMPENSA_EQUIPAMENTO),
        "Equipamento"
    ) == 0);

    assert(strcmp(
        recompensas_nome(RECOMPENSA_ARMA),
        "Arma comum"
    ) == 0);

    assert(strcmp(
        recompensas_nome(RECOMPENSA_LENDARIA),
        "Arma lendaria"
    ) == 0);

    assert(strcmp(
        recompensas_nome((TipoRecompensa)99),
        "Recompensa desconhecida"
    ) == 0);

    printf("Teste 15: Nomes das recompensas - OK\n");

    printf("\nTodos os testes passaram!\n");

    return 0;
}
