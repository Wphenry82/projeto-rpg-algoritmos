#include <stdlib.h>
#include "desfazer.h"

/*
    Para guardar estados anteriores da batalha e permitir restaurá-los.
*/

/* Inicializa a pilha de desfazer */
void desfazer_inicializar(PilhaDesfazer *pilha)
{
    if (pilha == NULL)
        return;

    pilha->topo = NULL;
    pilha->quantidade = 0;
    pilha->usos = 0;

    pilha->copiar = NULL;
    pilha->restaurar = NULL;
    pilha->liberar = NULL;
}

/* Configura as funcoes de manipulacao do estado */
void desfazer_configurar(
    PilhaDesfazer *pilha,
    DesfazerCopiarEstado copiar,
    DesfazerRestaurarEstado restaurar,
    DesfazerLiberarEstado liberar)
{
    if (pilha == NULL)
        return;

    pilha->copiar = copiar;
    pilha->restaurar = restaurar;
    pilha->liberar = liberar;
}

/* Registra uma copia do estado atual da batalha */
int desfazer_registrar(PilhaDesfazer *pilha, const Batalha *estado)
{

    if (pilha == NULL || estado == NULL)
        return 0;

    if (pilha->copiar == NULL ||
        pilha->restaurar == NULL ||
        pilha->liberar == NULL)
    {
        return 0;
    }

    /* Cria uma copia independente do estado */
    EstadoBatalha *copia = pilha->copiar(estado);

    if (copia == NULL)
        return 0;

    /* Cria um novo no para armazenar a copia */
    NoDesfazer *novo = malloc(sizeof(NoDesfazer));

    if (novo == NULL)
    {
        pilha->liberar(copia);
        return 0;
    }

    novo->estado = copia;
    novo->prox = pilha->topo;

    pilha->topo = novo;
    pilha->quantidade++;

    return 1;
}

/* Restaura o estado anterior da batalha */
int desfazer_aplicar(
    PilhaDesfazer *pilha,
    Batalha *estado)
{
    if (pilha == NULL || estado == NULL)
        return 0;

    if (!desfazer_pode_usar(pilha))
        return 0;

    if (pilha->restaurar == NULL || pilha->liberar == NULL)
        return 0;

    /* Obtém o estado salvo no topo */
    NoDesfazer *removido = pilha->topo;

    /* Tenta restaurar o estado da batalha */
    if (!pilha->restaurar(estado, removido->estado))
        return 0;

    /* Remove o estado utilizado da pilha */
    pilha->topo = removido->prox;
    pilha->quantidade--;

    /* Libera a copia que foi utilizada */
    pilha->liberar(removido->estado);
    free(removido);

    /* Contabiliza a utilizacao do desfazer */
    pilha->usos++;

    return 1;
}

/* Verifica se ainda existem utilizacoes disponiveis */
int desfazer_pode_usar(PilhaDesfazer *pilha)
{
    if (pilha == NULL)
        return 0;

    if (pilha->usos >= 3)
        return 0;

    if (pilha->topo == NULL)
        return 0;

    return 1;
}

/* Verifica se a pilha esta vazia */
int desfazer_vazio(PilhaDesfazer *pilha)
{
    if (pilha == NULL || pilha->topo == NULL)
        return 1;

    return 0;
}

/* Libera todos os estados armazenados */
void desfazer_liberar(PilhaDesfazer *pilha)
{
    if (pilha == NULL)
        return;

    NoDesfazer *atual = pilha->topo;

    while (atual != NULL)
    {
        NoDesfazer *proximo = atual->prox;

        /* Libera a copia do estado, se possivel */
        if (pilha->liberar != NULL && atual->estado != NULL)
            pilha->liberar(atual->estado);

        free(atual);

        atual = proximo;
    }

    pilha->topo = NULL;
    pilha->quantidade = 0;
    pilha->usos = 0;
}

/* Copia todos os membros da equipe */
static int estado_clonar_equipe(const Equipe *origem, Equipe *destino)
{
    if (origem == NULL || destino == NULL ||
        origem->quantidade < 0 || origem->quantidade > MAX_EQUIPE)
    {
        return 0;
    }

    equipe_inicializar(destino);

    destino->quantidade = origem->quantidade;
    destino->pontos_atributo = origem->pontos_atributo;

    for (int i = 0; i < origem->quantidade; i++)
    {
        if (!combatente_clonar(&origem->membros[i],
                               &destino->membros[i]))
        {
            equipe_liberar(destino);
            return 0;
        }
    }

    return 1;
}

/* Copia todos os itens do inventario */
static int estado_clonar_inventario(
    const ListaInventario *origem,
    ListaInventario *destino)
{
    if (origem == NULL || destino == NULL)
        return 0;

    lista_inicializar(destino);

    const NoItem *atual = origem->inicio;

    while (atual != NULL)
    {
        if (!lista_inserir(destino, &atual->item))
        {
            lista_liberar(destino);
            return 0;
        }

        atual = atual->prox;
    }

    return 1;
}

/* Localiza o combatente correspondente na copia */
static Combatente *estado_mapear_combatente(
    const Batalha *origem,
    EstadoBatalha *destino,
    const Combatente *participante)
{
    if (origem == NULL || destino == NULL || participante == NULL ||
        origem->aliados == NULL ||
        origem->aliados->quantidade < 0 ||
        origem->aliados->quantidade > MAX_EQUIPE ||
        origem->qtd_inimigos < 0 ||
        origem->qtd_inimigos > MAX_INIMIGOS)
    {
        return NULL;
    }

    /* Procura entre os aliados */
    for (int i = 0; i < origem->aliados->quantidade; i++)
    {
        if (participante == &origem->aliados->membros[i])
            return &destino->aliados.membros[i];
    }

    /* Procura entre os inimigos */
    for (int i = 0; i < origem->qtd_inimigos; i++)
    {
        if (participante == &origem->inimigos[i])
            return &destino->batalha.inimigos[i];
    }

    return NULL;
}

/* Localiza o combatente correspondente na batalha original */
static Combatente *estado_mapear_restauracao(
    const EstadoBatalha *origem,
    Batalha *destino,
    const Combatente *participante)
{
    if (origem == NULL || destino == NULL || participante == NULL ||
        destino->aliados == NULL ||
        origem->aliados.quantidade < 0 ||
        origem->aliados.quantidade > MAX_EQUIPE ||
        destino->aliados->quantidade != origem->aliados.quantidade ||
        origem->batalha.qtd_inimigos < 0 ||
        origem->batalha.qtd_inimigos > MAX_INIMIGOS ||
        destino->qtd_inimigos != origem->batalha.qtd_inimigos)
    {
        return NULL;
    }

    /* Procura entre os aliados salvos */
    for (int i = 0; i < origem->aliados.quantidade; i++)
    {
        if (participante == &origem->aliados.membros[i])
            return &destino->aliados->membros[i];
    }

    /* Procura entre os inimigos salvos */
    for (int i = 0; i < origem->batalha.qtd_inimigos; i++)
    {
        if (participante == &origem->batalha.inimigos[i])
            return &destino->inimigos[i];
    }

    return NULL;
}

/* Reconstrói a fila usando os combatentes da batalha original */
static int estado_restaurar_fila(
    const EstadoBatalha *origem,
    Batalha *destino,
    Fila *fila_nova)
{
    if (origem == NULL || destino == NULL || fila_nova == NULL)
        return 0;

    fila_inicializar(fila_nova);

    const NoFila *atual = origem->batalha.ordem_turnos.inicio;

    while (atual != NULL)
    {
        Combatente *participante = estado_mapear_restauracao(
            origem, destino, atual->participante);

        if (participante == NULL)
        {
            fila_liberar(fila_nova);
            return 0;
        }

        NoFila *novo = malloc(sizeof(NoFila));

        if (novo == NULL)
        {
            fila_liberar(fila_nova);
            return 0;
        }

        novo->participante = participante;
        novo->iniciativa = atual->iniciativa;
        novo->prox = NULL;

        if (fila_nova->fim == NULL)
            fila_nova->inicio = novo;
        else
            fila_nova->fim->prox = novo;

        fila_nova->fim = novo;
        fila_nova->tamanho++;

        atual = atual->prox;
    }

    return 1;
}

/* Recria a fila apontando para os combatentes clonados */
static int estado_clonar_fila(
    const Batalha *origem,
    EstadoBatalha *destino)
{
    if (origem == NULL || destino == NULL)
        return 0;

    fila_inicializar(&destino->batalha.ordem_turnos);

    const NoFila *atual = origem->ordem_turnos.inicio;

    while (atual != NULL)
    {
        Combatente *participante = estado_mapear_combatente(
            origem, destino, atual->participante);

        if (participante == NULL)
        {
            fila_liberar(&destino->batalha.ordem_turnos);
            return 0;
        }

        NoFila *novo = malloc(sizeof(NoFila));

        if (novo == NULL)
        {
            fila_liberar(&destino->batalha.ordem_turnos);
            return 0;
        }

        novo->participante = participante;
        novo->iniciativa = atual->iniciativa;
        novo->prox = NULL;

        Fila *fila = &destino->batalha.ordem_turnos;

        if (fila->fim == NULL)
            fila->inicio = novo;
        else
            fila->fim->prox = novo;

        fila->fim = novo;
        fila->tamanho++;

        atual = atual->prox;
    }

    return 1;
}

/* Cria uma copia independente do estado completo da batalha */
EstadoBatalha *estado_batalha_criar_copia(const Batalha *origem)
{
    if (origem == NULL ||
        origem->aliados == NULL ||
        origem->inventario == NULL ||
        origem->qtd_inimigos < 0 ||
        origem->qtd_inimigos > MAX_INIMIGOS)
    {
        return NULL;
    }

    EstadoBatalha *copia = calloc(1, sizeof(EstadoBatalha));

    if (copia == NULL)
        return NULL;

    /* Copia a equipe */
    if (!estado_clonar_equipe(origem->aliados, &copia->aliados))
    {
        free(copia);
        return NULL;
    }

    /* Copia o inventario */
    if (!estado_clonar_inventario(origem->inventario, &copia->inventario))
    {
        equipe_liberar(&copia->aliados);
        free(copia);
        return NULL;
    }

    /* Copia os dados gerais da batalha */
    copia->batalha = *origem;

    /* O historico pertence a batalha original */
    log_inicializar(&copia->batalha.historico);

    /* Redireciona os ponteiros para as copias independentes */
    copia->batalha.aliados = &copia->aliados;
    copia->batalha.inventario = &copia->inventario;

    /* Reinicia a fila para reconstruir seus nos */
    fila_inicializar(&copia->batalha.ordem_turnos);

    /* Controla quantos inimigos foram clonados */
    copia->batalha.qtd_inimigos = 0;

    for (int i = 0; i < origem->qtd_inimigos; i++)
    {
        if (!combatente_clonar(&origem->inimigos[i],
                               &copia->batalha.inimigos[i]))
        {
            estado_batalha_liberar(copia);
            return NULL;
        }

        copia->batalha.qtd_inimigos++;
    }

    /* Reconstrói a fila com os novos ponteiros */
    if (!estado_clonar_fila(origem, copia))
    {
        estado_batalha_liberar(copia);
        return NULL;
    }

    return copia;
}

/* Restaura o estado salvo na batalha original */
int estado_batalha_restaurar(
    Batalha *destino,
    const EstadoBatalha *origem)
{
    if (destino == NULL || origem == NULL ||
        destino->aliados == NULL ||
        destino->inventario == NULL ||
        origem->batalha.aliados != &origem->aliados ||
        origem->batalha.inventario != &origem->inventario ||
        origem->aliados.quantidade < 0 ||
        origem->aliados.quantidade > MAX_EQUIPE ||
        destino->aliados->quantidade != origem->aliados.quantidade ||
        origem->batalha.qtd_inimigos < 0 ||
        origem->batalha.qtd_inimigos > MAX_INIMIGOS ||
        destino->qtd_inimigos != origem->batalha.qtd_inimigos)
    {
        return 0;
    }

    /* Estruturas temporarias para preparar a restauracao */
    Equipe aliados_novos;
    ListaInventario inventario_novo;
    Fila fila_nova;
    Combatente inimigos_novos[MAX_INIMIGOS] = {0};

    equipe_inicializar(&aliados_novos);
    lista_inicializar(&inventario_novo);
    fila_inicializar(&fila_nova);

    int inimigos_clonados = 0;

    /* Clona os aliados salvos */
    if (!estado_clonar_equipe(&origem->aliados, &aliados_novos))
        goto erro;

    /* Clona o inventario salvo */
    if (!estado_clonar_inventario(
            &origem->inventario, &inventario_novo))
    {
        goto erro;
    }

    /* Clona os inimigos salvos */
    for (int i = 0; i < origem->batalha.qtd_inimigos; i++)
    {
        if (!combatente_clonar(
                &origem->batalha.inimigos[i],
                &inimigos_novos[i]))
        {
            goto erro;
        }

        inimigos_clonados++;
    }

    /* Reconstrói a fila apontando para os combatentes originais */
    if (!estado_restaurar_fila(origem, destino, &fila_nova))
        goto erro;

    /*
       A partir daqui, todas as copias foram preparadas.
       Podemos substituir os dados atuais com seguranca.
    */

    /* Restaura os aliados sem alterar seus enderecos de memoria */
    destino->aliados->pontos_atributo = aliados_novos.pontos_atributo;

    for (int i = 0; i < aliados_novos.quantidade; i++)
    {
        combatente_liberar(&destino->aliados->membros[i]);

        destino->aliados->membros[i] = aliados_novos.membros[i];

        pilha_inicializar(&aliados_novos.membros[i].efeitos);
    }

    destino->aliados->quantidade = aliados_novos.quantidade;
    aliados_novos.quantidade = 0;

    /* Restaura os inimigos */
    for (int i = 0; i < inimigos_clonados; i++)
    {
        combatente_liberar(&destino->inimigos[i]);

        destino->inimigos[i] = inimigos_novos[i];

        pilha_inicializar(&inimigos_novos[i].efeitos);
    }

    /* Substitui o inventario atual pelo inventario salvo */
    lista_liberar(destino->inventario);
    *destino->inventario = inventario_novo;
    lista_inicializar(&inventario_novo);

    /* Substitui a fila de turnos */
    fila_liberar(&destino->ordem_turnos);
    destino->ordem_turnos = fila_nova;
    fila_inicializar(&fila_nova);

    /* Restaura os dados gerais da batalha */
    destino->turno_atual = origem->batalha.turno_atual;
    destino->estado = origem->batalha.estado;

    /* Libera as estruturas temporarias restantes */
    equipe_liberar(&aliados_novos);

    return 1;

erro:
    /* Em caso de falha, libera somente as copias temporarias */
    equipe_liberar(&aliados_novos);
    lista_liberar(&inventario_novo);
    fila_liberar(&fila_nova);

    for (int i = 0; i < inimigos_clonados; i++)
        combatente_liberar(&inimigos_novos[i]);

    return 0;
}

/* Libera toda a memoria de um estado salvo */
void estado_batalha_liberar(EstadoBatalha *estado)
{
    if (estado == NULL)
        return;

    /* Libera os nos da fila de turnos */
    fila_liberar(&estado->batalha.ordem_turnos);

    /* Libera os efeitos dos aliados */
    equipe_liberar(&estado->aliados);

    /* Libera os efeitos dos inimigos */
    for (int i = 0; i < estado->batalha.qtd_inimigos; i++)
    {
        combatente_liberar(&estado->batalha.inimigos[i]);
    }

    /* Libera os itens do inventario */
    lista_liberar(&estado->inventario);

    /* Libera a estrutura do estado */
    free(estado);
}

static void efeitos_liberar(Efeito *efeitos);

/* Cria uma copia independente de uma lista de efeitos */
static int efeitos_clonar(const Efeito *origem, Efeito **destino)
{
    if (destino == NULL)
        return 0;

    *destino = NULL;

    Efeito **fim = destino;

    while (origem != NULL)
    {
        Efeito *novo = malloc(sizeof(Efeito));

        if (novo == NULL)
        {
            efeitos_liberar(*destino);
            *destino = NULL;
            return 0;
        }

        *novo = *origem;
        novo->prox = NULL;

        *fim = novo;
        fim = &novo->prox;

        origem = origem->prox;
    }

    return 1;
}

/* Libera uma lista de efeitos */
static void efeitos_liberar(Efeito *efeitos)
{
    while (efeitos != NULL)
    {
        Efeito *proximo = efeitos->prox;
        free(efeitos);
        efeitos = proximo;
    }
}

/* Inicializa a pilha de registros de ações */
void desfazer_acoes_inicializar(PilhaAcoesDesfazer *pilha)
{
    if (pilha == NULL)
        return;

    pilha->topo = NULL;
    pilha->quantidade = 0;
    pilha->usos = 0;
}

/* Registra uma ação realizada pelo jogador */
int desfazer_acoes_registrar(
    PilhaAcoesDesfazer *pilha,
    const RegistroAcaoDesfazer *registro)
{
    if (pilha == NULL || registro == NULL ||
        registro->usuario == NULL ||
        registro->quantidade_alvos < 0 ||
        registro->quantidade_alvos > MAX_EQUIPE + MAX_INIMIGOS)
    {
        return 0;
    }

    NoAcaoDesfazer *novo = malloc(sizeof(NoAcaoDesfazer));

    if (novo == NULL)
        return 0;

    novo->registro = *registro;

    /* Cria copias independentes dos efeitos anteriores */
    for (int i = 0; i < registro->quantidade_alvos; i++)
    {
        Efeito *efeitos = registro->alvos[i].efeitos_anteriores;

        novo->registro.alvos[i].efeitos_anteriores = NULL;

        if (efeitos != NULL)
        {
            if (!efeitos_clonar(
                    efeitos,
                    &novo->registro.alvos[i].efeitos_anteriores))
            {
                for (int j = 0; j < i; j++)
                {
                    efeitos_liberar(
                        novo->registro.alvos[j].efeitos_anteriores);
                }

                free(novo);
                return 0;
            }
        }
    }

    novo->prox = pilha->topo;
    pilha->topo = novo;
    pilha->quantidade++;

    return 1;
}

/* Verifica se ainda e possivel desfazer uma acao */
int desfazer_acoes_pode_usar(const PilhaAcoesDesfazer *pilha)
{
    return pilha != NULL &&
           pilha->topo != NULL &&
           pilha->usos < 3;
}

/* Libera todos os registros de acoes */
void desfazer_acoes_liberar(PilhaAcoesDesfazer *pilha)
{
    if (pilha == NULL)
        return;

    NoAcaoDesfazer *atual = pilha->topo;

    while (atual != NULL)
    {
        NoAcaoDesfazer *proximo = atual->prox;

        /* Libera os efeitos armazenados em cada alvo */
        for (int i = 0; i < atual->registro.quantidade_alvos; i++)
        {
            efeitos_liberar(
                atual->registro.alvos[i].efeitos_anteriores);
        }

        free(atual);
        atual = proximo;
    }

    pilha->topo = NULL;
    pilha->quantidade = 0;
    pilha->usos = 0;
}
