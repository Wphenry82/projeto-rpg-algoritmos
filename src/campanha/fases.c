
#include <stddef.h>
#include "fases.h"

// Inicializa o progresso das fases
void fases_inicializar(Fases *fases) {
    if (fases == NULL)
        return;

    fases->fase_atual = FASE_1;
    fases->fases_concluidas = 0;
    fases->finalizada = 0;
}

// Registra uma vitoria e avanca para a proxima fase
int fases_avancar(Fases *fases) {
    if (fases == NULL || fases->finalizada)
        return 0;

    // Registra a conclusao da fase atual
    fases->fases_concluidas++;

    // Se o Boss foi derrotado, encerra a campanha
    if (fases->fase_atual == FASE_BOSS) {
        fases->finalizada = 1;
        return 1;
    }

    // Avanca para a proxima fase
    fases->fase_atual++;

    return 1;
}

// Retorna o numero da fase atual
int fases_atual(const Fases *fases) {
    if (fases == NULL)
        return 0;

    return fases->fase_atual;
}

// Verifica se a fase atual e a batalha contra o Boss
int fases_eh_boss(const Fases *fases) {
    if (fases == NULL)
        return 0;

    return fases->fase_atual == FASE_BOSS
           && !fases->finalizada;
}

// Verifica se todas as fases foram concluidas
int fases_finalizadas(const Fases *fases) {
    if (fases == NULL)
        return 0;

    return fases->finalizada;
}

// Reinicia todo o progresso das fases
void fases_reiniciar(Fases *fases) {
    fases_inicializar(fases);
}
