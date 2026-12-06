#ifndef DESFAZER_H
#define DESFAZER_H

#include "../batalha/batalha.h"
/*
    Para guardar estados anteriores da batalha e permitir restaurá-los.
*/

// Estado completo de uma batalha. 
typedef struct EstadoBatalha{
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


/* Tipos de ações que podem ser desfeitas */
typedef enum {
    ACAO_DESFAZER_ATAQUE,
    ACAO_DESFAZER_DEFESA,
    ACAO_DESFAZER_HABILIDADE,
    ACAO_DESFAZER_ITEM
} TipoAcaoDesfazer;


/* Alteracoes causadas pela acao em um combatente */
typedef struct {
    Combatente *combatente;

    int variacao_hp;
    int variacao_mp;

    int hp_anterior;
    int mp_anterior;
    int vivo_anterior;
    int defendendo_anterior;

    int morreu_pela_acao;
    unsigned long efeito_id_criado;

    Efeito *efeitos_anteriores;
} AlteracaoAlvoDesfazer;

/* Registro de uma acao realizada por um aliado */
typedef struct {
    TipoAcaoDesfazer tipo;
    Combatente *usuario;

    AlteracaoAlvoDesfazer alvos[MAX_EQUIPE + MAX_INIMIGOS];
    int quantidade_alvos;

    Item item_consumido;
    int consumiu_item;
} RegistroAcaoDesfazer;


/* Nó da pilha de ações */
typedef struct NoAcaoDesfazer {
    RegistroAcaoDesfazer registro;
    struct NoAcaoDesfazer *prox;
} NoAcaoDesfazer;

/* Pilha de ações que podem ser desfeitas */
typedef struct PilhaAcoesDesfazer {
    NoAcaoDesfazer *topo;
    int quantidade;
    int usos;
} PilhaAcoesDesfazer;

/* Controle da pilha de ações */
void desfazer_acoes_inicializar(PilhaAcoesDesfazer *pilha);

int desfazer_acoes_registrar(
    PilhaAcoesDesfazer *pilha,
    const RegistroAcaoDesfazer *registro
);

int desfazer_acoes_pode_usar(const PilhaAcoesDesfazer *pilha);

int desfazer_acoes_aplicar(PilhaAcoesDesfazer *pilha, Batalha *batalha);

void desfazer_acoes_liberar(PilhaAcoesDesfazer *pilha);

#endif