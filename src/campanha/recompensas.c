#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "recompensas.h"

// Mantem o atributo Sorte dentro dos limites
static int limitar_sorte(int sorte) {
    if (sorte < SORTE_MINIMA)
        return SORTE_MINIMA;

    if (sorte > SORTE_MAXIMA)
        return SORTE_MAXIMA;

    return sorte;
}

// Calcula as probabilidades das recompensas
ProbabilidadesRecompensa recompensas_probabilidades(
    int sorte
) {
    ProbabilidadesRecompensa probabilidades;

    sorte = limitar_sorte(sorte);

    probabilidades.lendaria = 5 + sorte / 5;
    probabilidades.arma = 20 + sorte / 10;
    probabilidades.equipamento = 30;

    probabilidades.pocao =
        100 - probabilidades.lendaria
            - probabilidades.arma
            - probabilidades.equipamento;

    return probabilidades;
}

// Determina a recompensa usando um valor de 1 a 100
Recompensa recompensas_determinar(
    TipoFase fase,
    int sorte,
    int valor_sorteio
) {
    Recompensa recompensa;
    ProbabilidadesRecompensa probabilidades;

    recompensa.tipo = RECOMPENSA_NENHUMA;
    recompensa.quantidade = 0;

    // Valida a fase
    if (fase < FASE_1 || fase > FASE_BOSS)
        return recompensa;

    // Valida o valor do sorteio
    if (valor_sorteio < 1 || valor_sorteio > 100)
        return recompensa;

    probabilidades = recompensas_probabilidades(sorte);

    // Determina o tipo de recompensa
    if (valor_sorteio <= probabilidades.lendaria) {
        recompensa.tipo = RECOMPENSA_LENDARIA;

    } else if (valor_sorteio <=
               probabilidades.lendaria +
               probabilidades.arma) {
        recompensa.tipo = RECOMPENSA_ARMA;

    } else if (valor_sorteio <=
               probabilidades.lendaria +
               probabilidades.arma +
               probabilidades.equipamento) {
        recompensa.tipo = RECOMPENSA_EQUIPAMENTO;

    } else {
        recompensa.tipo = RECOMPENSA_POCAO;
    }

    recompensa.quantidade = 1;

    return recompensa;
}

// Realiza um sorteio aleatorio
Recompensa recompensas_sortear(
    TipoFase fase,
    int sorte
) {
    int valor_sorteio;
    int limite;

    // Evita o vies causado pelo operador modulo
    limite = RAND_MAX - (RAND_MAX % 100);

    do {
        valor_sorteio = rand();
    } while (valor_sorteio >= limite);

    valor_sorteio = (valor_sorteio % 100) + 1;

    return recompensas_determinar(
        fase,
        sorte,
        valor_sorteio
    );
}

// Retorna o nome da recompensa
const char *recompensas_nome(TipoRecompensa tipo) {
    switch (tipo) {
        case RECOMPENSA_NENHUMA:
            return "Nenhuma recompensa";

        case RECOMPENSA_POCAO:
            return "Pocao";

        case RECOMPENSA_EQUIPAMENTO:
            return "Equipamento";

        case RECOMPENSA_ARMA:
            return "Arma comum";

        case RECOMPENSA_LENDARIA:
            return "Arma lendaria";

        default:
            return "Recompensa desconhecida";
    }
}

// Cria um item concreto a partir do tipo de recompensa
int recompensas_criar_item(TipoRecompensa tipo, Item *item)
{
    if (item == NULL)
        return 0;

    memset(item, 0, sizeof(Item));

    item->quantidade = 1;

    switch (tipo)
    {
    case RECOMPENSA_POCAO:
        item->id = 1;
        snprintf(item->nome, sizeof(item->nome), "Pocao de Cura");
        item->tipo = POCAO;
        item->recupera_hp = 50;
        item->recupera_mana = 20;
        break;

    case RECOMPENSA_EQUIPAMENTO:
        item->id = 2;
        snprintf(item->nome, sizeof(item->nome), "Amuleto do Viajante");
        item->tipo = EQUIPAMENTO;
        item->bonus_vida = 20;
        item->bonus_mana = 10;
        item->bonus_velocidade = 2;
        item->bonus_sorte = 5;
        break;

    case RECOMPENSA_ARMA:
        item->id = 3;
        snprintf(item->nome, sizeof(item->nome), "Espada de Ferro");
        item->tipo = ARMA;
        item->bonus_ataque = 8;
        break;

    case RECOMPENSA_LENDARIA:
        item->id = 4;
        snprintf(item->nome, sizeof(item->nome), "Espada Lendaria");
        item->tipo = ARMA;
        item->bonus_ataque = 20;
        item->bonus_defesa = 5;
        item->bonus_sorte = 5;
        break;

    default:
        return 0;
    }

    return 1;
}