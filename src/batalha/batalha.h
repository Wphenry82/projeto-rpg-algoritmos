#ifndef BATALHA_H
#define BATALHA_H

#include "../constantes.h"
#include "../estruturas/fila.h"
#include "../estruturas/lista.h"
#include "../personagens/personagens.h"
#include "../historico/log.h"


typedef enum
{
    BATALHA_EM_ANDAMENTO = 0,
    BATALHA_VITORIA,
    BATALHA_DERROTA
} SituacaoBatalha;

struct PilhaAcoesDesfazer;

typedef struct
{
    Equipe *aliados;
    Combatente inimigos[MAX_INIMIGOS];
    int qtd_inimigos;
    ListaInventario *inventario;
    Fila ordem_turnos;
    int turno_atual;
    SituacaoBatalha estado;

    LogBatalha historico;
    struct PilhaAcoesDesfazer *acoes_desfazer;
} Batalha;

/* Controle da batalha */
void batalha_iniciar(Batalha *b, Equipe *aliados,
                     const Combatente *inimigos, int qtd_inimigos,
                     ListaInventario *inventario);
void batalha_encerrar(Batalha *b);
SituacaoBatalha batalha_verificar_estado(Batalha *b);
Combatente *batalha_proximo_turno(Batalha *b);
void batalha_finalizar_turno(Batalha *b, Combatente *atual);

/* Regras de calculo e efeitos */
int batalha_ataque_efetivo(Combatente *c);
int batalha_defesa_efetiva(Combatente *c);
int batalha_esta_atordoado(Combatente *c);
void batalha_processar_efeitos(
    Combatente *c,
    int *dano_veneno,
    int *dano_queimadura,
    int *cura_recebida
);

/* Acoes de turno */
int batalha_atacar(Batalha *b, Combatente *atacante, Combatente *alvo, int *critico);
void batalha_defender(Combatente *c);
int batalha_usar_habilidade(Batalha *b, Combatente *usuario, int idx_hab,
                            Combatente *alvo, int *critico);
int batalha_usar_item(Batalha *b, Combatente *usuario, const char *nome_item);

#endif