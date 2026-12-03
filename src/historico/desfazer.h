#ifndef DESFAZER_H
#define DESFAZER_H

#include "../batalha/batalha.h"
/*
    Para guardar estados anteriores da batalha e permitir restaurá-los.
*/

// Estado completo de uma batalha. 
typedef struct EstadoBatalha {
    Batalha batalha;
    Equipe aliados;
    ListaInventario inventario;
} EstadoBatalha;

EstadoBatalha *estado_batalha_criar_copia(const Batalha *origem);
int estado_batalha_restaurar(Batalha *destino, const EstadoBatalha *origem);
void estado_batalha_liberar(EstadoBatalha *estado);

/* No da pilha de estados anteriores */
typedef struct NoDesfazer {
    EstadoBatalha *estado;
    struct NoDesfazer *prox;
} NoDesfazer;

/* Funcoes que serao fornecidas durante a integracao */
typedef EstadoBatalha *(*DesfazerCopiarEstado)(
    const Batalha *batalha
);

typedef int (*DesfazerRestaurarEstado)(
    Batalha *destino,
    const EstadoBatalha *origem
);

typedef void (*DesfazerLiberarEstado)(
    EstadoBatalha *estado
);

/* Estrutura principal da pilha */
typedef struct {
    NoDesfazer *topo;
    int quantidade;
    int usos;

    DesfazerCopiarEstado copiar;
    DesfazerRestaurarEstado restaurar;
    DesfazerLiberarEstado liberar;
} PilhaDesfazer;

/* Inicializacao e configuracao */
void desfazer_inicializar(PilhaDesfazer *pilha);

void desfazer_configurar(
    PilhaDesfazer *pilha,
    DesfazerCopiarEstado copiar,
    DesfazerRestaurarEstado restaurar,
    DesfazerLiberarEstado liberar
);

/* Registro e restauracao */
int desfazer_registrar(
    PilhaDesfazer *pilha,
    const Batalha *estado
);

int desfazer_aplicar(
    PilhaDesfazer *pilha,
    Batalha *estado
);

/* Verificacoes */
int desfazer_pode_usar(PilhaDesfazer *pilha);
int desfazer_vazio(PilhaDesfazer *pilha);

/* Liberacao de memoria */
void desfazer_liberar(PilhaDesfazer *pilha);

#endif