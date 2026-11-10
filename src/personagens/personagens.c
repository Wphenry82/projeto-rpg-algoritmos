#include <string.h>     // Manipulação de strings e nomes dos itens.
#include "personagens.h"    // Estrutura e funções relacionadas aos personagens.

Personagem criarPersonagem(const char* nome, int hp, int ataque, int defesa, float velocidade) {
    Personagem p;
    strncpy(p.nome, nome, sizeof(p.nome) - 1);
    p.nome[sizeof(p.nome) - 1] = '\0'; // Garantir terminação nula
    p.hp = hp;
    p.ataque = ataque;
    p.defesa = defesa;
    p.velocidade = velocidade;
    return p;
}