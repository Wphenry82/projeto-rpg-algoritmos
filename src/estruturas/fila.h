
#ifndef FILA_H
#define FILA_H

// Estrutura que sera definida pelo modulo de personagens
typedef struct Combatente Combatente;

// No da fila simplesmente encadeada
typedef struct NoFila {
    Combatente *participante;
    int iniciativa;
    struct NoFila *prox;
} NoFila;

// Estrutura de controle da fila
typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

// Inicializa uma fila vazia
void fila_inicializar(Fila *fila);

// Insere um participante em ordem de iniciativa
int fila_inserir_iniciativa(Fila *fila,
                           Combatente *participante,
                           int valor_iniciativa);

// Insere um participante no final da fila
int fila_enfileirar(Fila *fila,
                   Combatente *participante);

// Remove e retorna o primeiro participante
Combatente *fila_desenfileirar(Fila *fila);

// Consulta o primeiro participante sem remove-lo
Combatente *fila_frente(Fila *fila);

// Remove um participante especifico
int fila_remover(Fila *fila,
                 Combatente *participante);

// Verifica se a fila esta vazia
int fila_vazia(Fila *fila);

// Libera todos os nos da fila
void fila_liberar(Fila *fila);

#endif
