#include <stdio.h>
#include <assert.h>

#include "../historico/log.h"
#include "../historico/replay.h"

int main(void)
{
    LogBatalha historico;
    Replay replay;

    log_inicializar(&historico);
    replay_inicializar(&replay);

    /* Registra acontecimentos de uma batalha ficticia */
    assert(log_registrar(
        &historico, 0, LOG_INICIO_BATALHA,
        NULL, NULL, "Batalha iniciada", 0, 0));

    assert(log_registrar(
        &historico, 1, LOG_ATAQUE,
        "Cavaleiro", "Goblin",
        "Cavaleiro realizou um ataque", 25, 0));

    assert(log_registrar(
        &historico, 1, LOG_DANO,
        "Cavaleiro", "Goblin",
        "Goblin recebeu dano", 25, 0));

    assert(log_registrar(
        &historico, 2, LOG_FIM_BATALHA,
        NULL, NULL, "Batalha encerrada", 0, 0));

    /* Confere a quantidade de registros */
    assert(historico.quantidade == 4);

    /* Confere a busca por sequencia */
    const NoLog *registro = log_buscar(&historico, 2);

    assert(registro != NULL);
    assert(registro->tipo == LOG_ATAQUE);

    /* Inicia a reproducao */
    assert(replay_iniciar(&replay, &historico));

    /* Confere a ordem dos acontecimentos */
    for (int i = 1; i <= 4; i++)
    {
        const NoLog *atual = replay_proximo(&replay);

        assert(atual != NULL);
        assert(atual->sequencia == i);
    }

    /* Confere o encerramento do replay */
    assert(replay_finalizado(&replay));
    assert(replay_proximo(&replay) == NULL);

    /* Confere se o replay pode ser reiniciado */
    replay_reiniciar(&replay);

    registro = replay_proximo(&replay);

    assert(registro != NULL);
    assert(registro->sequencia == 1);

    replay_finalizar(&replay);
    log_liberar(&historico);

    printf("\nTodos os testes de log e replay passaram!\n");

    return 0;
}
