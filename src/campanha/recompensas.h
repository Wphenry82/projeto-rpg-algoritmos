
#ifndef RECOMPENSAS_H
#define RECOMPENSAS_H

#include "fases.h"
#include "../estruturas/lista.h"

// Limites provisorios do atributo Sorte
#define SORTE_MINIMA 0
#define SORTE_MAXIMA 100

// Tipos de recompensas disponiveis
typedef enum {
    RECOMPENSA_NENHUMA = 0,
    RECOMPENSA_POCAO,
    RECOMPENSA_EQUIPAMENTO,
    RECOMPENSA_ARMA,
    RECOMPENSA_LENDARIA
} TipoRecompensa;

// Estrutura de uma recompensa
typedef struct {
    TipoRecompensa tipo;
    int quantidade;
} Recompensa;

// Probabilidades de cada tipo de recompensa
typedef struct {
    int pocao;
    int equipamento;
    int arma;
    int lendaria;
} ProbabilidadesRecompensa;

// Calcula as probabilidades com base na Sorte
ProbabilidadesRecompensa recompensas_probabilidades(
    int sorte
);

// Sorteia uma recompensa considerando a fase e a Sorte
Recompensa recompensas_sortear(
    TipoFase fase,
    int sorte
);

// Determina a recompensa a partir de um valor de sorteio
Recompensa recompensas_determinar(
    TipoFase fase,
    int sorte,
    int valor_sorteio
);

// Retorna o nome do tipo de recompensa
const char *recompensas_nome(TipoRecompensa tipo);

// Cria um item concreto a partir do tipo de recompensa
int recompensas_criar_item(TipoRecompensa tipo, Item *item);

#endif
