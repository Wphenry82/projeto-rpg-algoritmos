
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "../historico/desfazer.h"
#include "../batalha/batalha.h"
#include "../personagens/personagens.h"
#include "../estruturas/lista.h"
#include "../estruturas/fila.h"

int main(void)
{
    printf("=== TESTE COMPLETO DO SISTEMA DE DESFAZER ===\n\n");

    /* 1. Inicializa a equipe */
    Equipe aliados;
    equipe_inicializar(&aliados);

    aliados.quantidade = 1;
    aliados.membros[0].id = 10;
    aliados.membros[0].vivo = 1;

    /* 2. Inicializa o inventario */
    ListaInventario inventario;
    lista_inicializar(&inventario);

    Item pocao = {
        .id = 1,
        .nome = "Pocao de Vida",
        .quantidade = 2,
        .tipo = POCAO,
        .recupera_hp = 20
    };

    assert(lista_inserir(&inventario, &pocao));

    /* 3. Inicializa a batalha */
    Batalha batalha = {0};

    batalha.aliados = &aliados;
    batalha.inventario = &inventario;
    batalha.qtd_inimigos = 1;
    batalha.turno_atual = 1;
    batalha.estado = BATALHA_EM_ANDAMENTO;

    batalha.inimigos[0].id = 20;
    batalha.inimigos[0].vivo = 1;

    fila_inicializar(&batalha.ordem_turnos);

    assert(fila_enfileirar(
        &batalha.ordem_turnos,
        &aliados.membros[0]));

    assert(fila_enfileirar(
        &batalha.ordem_turnos,
        &batalha.inimigos[0]));

    /* 4. Configura o sistema de desfazer */
    PilhaDesfazer desfazer;
    desfazer_inicializar(&desfazer);

    desfazer_configurar(
        &desfazer,
        estado_batalha_criar_copia,
        estado_batalha_restaurar,
        estado_batalha_liberar
    );

    /* 5. Registra o estado inicial */
    printf("1. Registrando estado inicial...\n");

    assert(desfazer_registrar(&desfazer, &batalha));

    printf("Estado registrado!\n\n");

    /* 6. Modifica os dados */
    printf("2. Modificando a batalha...\n");

    aliados.membros[0].id = 99;
    aliados.membros[0].vivo = 0;

    batalha.inimigos[0].id = 77;
    batalha.inimigos[0].vivo = 0;

    batalha.turno_atual = 5;
    batalha.estado = BATALHA_DERROTA;

    assert(lista_atualizar_quantidade(
        &inventario,
        "Pocao de Vida",
        7));

    /* Altera a fila original */
    fila_liberar(&batalha.ordem_turnos);

    assert(fila_enfileirar(
        &batalha.ordem_turnos,
        &batalha.inimigos[0]));

    printf("Aliado modificado: ID 99\n");
    printf("Inimigo modificado: ID 77\n");
    printf("Pocoes modificadas: 7\n");
    printf("Turno modificado: 5\n\n");

    /* 7. Aplica o desfazer */
    printf("3. Aplicando desfazer...\n");

    assert(desfazer_aplicar(&desfazer, &batalha));

    printf("Desfazer aplicado!\n\n");

    /* 8. Verifica os aliados */
    printf("4. Verificando aliados...\n");

    assert(aliados.membros[0].id == 10);
    assert(aliados.membros[0].vivo == 1);

    printf("Aliado restaurado corretamente!\n");

    /* 9. Verifica os inimigos */
    printf("\n5. Verificando inimigos...\n");

    assert(batalha.inimigos[0].id == 20);
    assert(batalha.inimigos[0].vivo == 1);

    printf("Inimigo restaurado corretamente!\n");

    /* 10. Verifica o inventario */
    printf("\n6. Verificando inventario...\n");

    Item *item = lista_buscar(
        &inventario,
        "Pocao de Vida");

    assert(item != NULL);
    assert(item->quantidade == 2);

    printf("Quantidade de pocoes restaurada: %d\n",
           item->quantidade);

    /* 11. Verifica os dados gerais */
    printf("\n7. Verificando dados da batalha...\n");

    assert(batalha.turno_atual == 1);
    assert(batalha.estado == BATALHA_EM_ANDAMENTO);

    printf("Turno restaurado: %d\n",
           batalha.turno_atual);

    printf("Estado da batalha restaurado!\n");

    /* 12. Verifica a fila */
    printf("\n8. Verificando fila de turnos...\n");

    assert(batalha.ordem_turnos.tamanho == 2);

    assert(fila_frente(&batalha.ordem_turnos) ==
           &aliados.membros[0]);

    assert(fila_desenfileirar(&batalha.ordem_turnos) ==
           &aliados.membros[0]);

    assert(fila_frente(&batalha.ordem_turnos) ==
           &batalha.inimigos[0]);

    printf("Fila restaurada na ordem correta!\n");

    /* 13. Verifica a pilha de desfazer */
    printf("\n9. Verificando pilha de desfazer...\n");

    assert(desfazer_vazio(&desfazer));
    assert(desfazer_pode_usar(&desfazer) == 0);

    printf("Pilha vazia apos utilizar o estado salvo!\n");

    /* 14. Libera a memoria */
    desfazer_liberar(&desfazer);
    equipe_liberar(&aliados);
    lista_liberar(&inventario);
    fila_liberar(&batalha.ordem_turnos);

    printf("\n=== TODOS OS TESTES PASSARAM! ===\n");

    return 0;
}