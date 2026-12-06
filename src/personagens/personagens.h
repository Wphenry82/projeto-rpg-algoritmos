#ifndef PERSONAGENS_H
#define PERSONAGENS_H

#include "../classesPerson/classes.h"
#include "../estruturas/fila.h"
#include "../estruturas/lista.h"
#include "../estruturas/pilha.h"

#define MAX_EQUIPE 5
#define MAX_NOME_PERSONAGEM 50

typedef enum {
    TIME_ALIADO = 0,
    TIME_INIMIGO
} TimeCombatente;

typedef enum {
    ATRIB_HP = 0,
    ATRIB_MP,
    ATRIB_ATAQUE,
    ATRIB_DEFESA,
    ATRIB_VELOCIDADE,
    ATRIB_INTELIGENCIA,
    ATRIB_SORTE
} TipoAtributo;

/* Definicao da struct declarada em fila.h */
struct Combatente {
    int id;
    char nome[MAX_NOME_PERSONAGEM];
    ClassePersonagem classe;
    TimeCombatente time;
    Atributos atributos;

    Habilidade habilidades[MAX_HABILIDADES];
    int qtd_habilidades;

    Item arma;
    int tem_arma;
    Item armadura;
    int tem_armadura;
    Item acessorio;
    int tem_acessorio;

    int defendendo;
    int vivo;
    PilhaEfeitos efeitos;
};

typedef struct {
    Combatente membros[MAX_EQUIPE];
    int quantidade;
    int pontos_atributo;
} Equipe;

/* Ciclo de vida */
void combatente_inicializar(Combatente *c, int id, const char *nome,
                            ClassePersonagem classe, TimeCombatente time);
void combatente_criar_inimigo(Combatente *c, int id, const char *nome,
                              int eh_boss, int fase);
int combatente_clonar(const Combatente *origem, Combatente *destino);
void combatente_liberar(Combatente *c);

/* Estado e atributos com equipamentos */
int combatente_esta_vivo(const Combatente *c);
int combatente_hp_max(const Combatente *c);
int combatente_mp_max(const Combatente *c);
int combatente_velocidade(const Combatente *c);
int combatente_inteligencia(const Combatente *c);
int combatente_sorte(const Combatente *c);

int combatente_alterar_hp(Combatente *c, int delta);
int combatente_alterar_mp(Combatente *c, int delta);

int combatente_ataque(const Combatente *c);
int combatente_defesa(const Combatente *c);

/* Equipamentos e progressao */
int combatente_equipar(Combatente *c, const Item *item,
                       Item *anterior, int *tinha_anterior);
int combatente_distribuir_atributo(Combatente *c, TipoAtributo atributo, int pontos);
int combatente_desbloquear_habilidade(Combatente *c, int indice);

/* Equipe */
void equipe_inicializar(Equipe *equipe);
int equipe_adicionar(Equipe *equipe, const char *nome, ClassePersonagem classe);
int equipe_todos_derrotados(const Equipe *equipe);
void equipe_restaurar(Equipe *equipe);
void equipe_liberar(Equipe *equipe);

const char *personagem_nome_classe(ClassePersonagem classe);

#endif