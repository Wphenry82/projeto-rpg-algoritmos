
#ifndef FASES_H
#define FASES_H

// Quantidade de fases da campanha
#define TOTAL_FASES 4

// Identificacao das fases
typedef enum {
    FASE_1 = 1,
    FASE_2,
    FASE_3,
    FASE_BOSS
} TipoFase;

// Estrutura de controle das fases
typedef struct {
    TipoFase fase_atual;
    int fases_concluidas;
    int finalizada;
} Fases;

// Inicializa o sistema de fases
void fases_inicializar(Fases *fases);

// Avanca para a proxima fase apos uma vitoria
int fases_avancar(Fases *fases);

// Retorna a fase atual
int fases_atual(const Fases *fases);

// Verifica se a fase atual possui o Boss
int fases_eh_boss(const Fases *fases);

// Verifica se todas as fases foram concluidas
int fases_finalizadas(const Fases *fases);

// Reinicia o progresso das fases
void fases_reiniciar(Fases *fases);

#endif
