#include "batalha.h"
#include <stdio.h>
#include <stdlib.h>

static int testar_critico(const Combatente *atacante)
{
    int chance = 5 + combatente_sorte(atacante) / 2;
    if (chance > 50)
        chance = 50;
    return (rand() % 100) < chance;
}

static int aplicar_dano_bruto(Batalha *b, Combatente *alvo, int dano)
{
    if (!combatente_esta_vivo(alvo) || dano <= 0)
        return 0;

    int delta = combatente_alterar_hp(alvo, -dano);
    if (!combatente_esta_vivo(alvo))
    {
        fila_remover(&b->ordem_turnos, alvo);
    }
    return -delta;
}

static void aplicar_efeito_habilidade(Combatente *alvo, const Habilidade *h)
{
    if (!combatente_esta_vivo(alvo) || h->tipo_efeito == 0)
        return;

    Efeito e = {0};
    snprintf(e.nome, sizeof(e.nome), "%s", h->nome);
    e.tipo = h->tipo_efeito;
    e.valor = h->valor_efeito;
    e.duracao = h->duracao_efeito;
    pilha_push(&alvo->efeitos, &e);
}

void batalha_iniciar(Batalha *b, Equipe *aliados,
                     const Combatente *inimigos, int qtd_inimigos,
                     ListaInventario *inventario)
{
    if (b == NULL || aliados == NULL)
        return;

    b->aliados = aliados;
    b->inventario = inventario;
    b->qtd_inimigos = (qtd_inimigos > MAX_INIMIGOS) ? MAX_INIMIGOS : qtd_inimigos;
    b->turno_atual = 1;
    b->estado = BATALHA_EM_ANDAMENTO;
    fila_inicializar(&b->ordem_turnos);

    log_inicializar(&b->historico);

    log_registrar(
        &b->historico,
        1,
        LOG_INICIO_BATALHA,
        NULL,
        NULL,
        "Batalha iniciada",
        0,
        0);

    for (int i = 0; i < aliados->quantidade; i++)
    {
        Combatente *a = &aliados->membros[i];
        a->defendendo = 0;
        if (combatente_esta_vivo(a))
        {
            fila_inserir_automatico(&b->ordem_turnos, a, combatente_velocidade(a));
        }
    }

    for (int i = 0; i < b->qtd_inimigos; i++)
    {
        combatente_clonar(&inimigos[i], &b->inimigos[i]);
        b->inimigos[i].defendendo = 0;
        if (combatente_esta_vivo(&b->inimigos[i]))
        {
            fila_inserir_automatico(&b->ordem_turnos, &b->inimigos[i],
                                    combatente_velocidade(&b->inimigos[i]));
        }
    }
}

void batalha_encerrar(Batalha *b)
{
    if (b == NULL)
        return;

    fila_liberar(&b->ordem_turnos);

    for (int i = 0; i < b->qtd_inimigos; i++)
    {
        combatente_liberar(&b->inimigos[i]);
    }
    b->qtd_inimigos = 0;
    
    log_liberar(&b->historico);
}

SituacaoBatalha batalha_verificar_estado(Batalha *b)
{
    if (b == NULL)
        return BATALHA_DERROTA;

    if (equipe_todos_derrotados(b->aliados))
    {
        b->estado = BATALHA_DERROTA;
        return b->estado;
    }

    int inimigos_vivos = 0;
    for (int i = 0; i < b->qtd_inimigos; i++)
    {
        if (combatente_esta_vivo(&b->inimigos[i]))
        {
            inimigos_vivos = 1;
            break;
        }
    }

    b->estado = inimigos_vivos ? BATALHA_EM_ANDAMENTO : BATALHA_VITORIA;
    return b->estado;
}

Combatente *batalha_proximo_turno(Batalha *b)
{
    if (b == NULL)
        return NULL;

    while (!fila_vazia(&b->ordem_turnos))
    {
        Combatente *c = fila_desenfileirar(&b->ordem_turnos);
        if (combatente_esta_vivo(c))
        {
            c->defendendo = 0;
            return c;
        }
    }
    return NULL;
}

void batalha_finalizar_turno(Batalha *b, Combatente *atual)
{
    if (b == NULL)
        return;

    log_registrar(
        &b->historico,
        b->turno_atual,
        LOG_OUTRO,
        atual->nome,
        NULL,
        "Turno do personagem finalizado",
        0,
        0);

    if (combatente_esta_vivo(atual))
    {
        fila_enfileirar(&b->ordem_turnos, atual);
    }

    b->turno_atual++;
    batalha_verificar_estado(b);
}

int batalha_ataque_efetivo(Combatente *c)
{
    if (c == NULL)
        return 0;

    int valor = combatente_ataque(c);
    Efeito *buff = pilha_efeito_mais_forte(&c->efeitos, FORTALECIMENTO);
    Efeito *debuff = pilha_efeito_mais_forte(&c->efeitos, ENFRAQUECIMENTO);

    if (buff != NULL)
        valor += buff->valor;
    if (debuff != NULL)
        valor -= debuff->valor;
    return (valor > 1) ? valor : 1;
}

int batalha_defesa_efetiva(Combatente *c)
{
    if (c == NULL)
        return 0;

    int valor = combatente_defesa(c);
    Efeito *buff = pilha_efeito_mais_forte(&c->efeitos, FORTALECIMENTO);
    Efeito *debuff = pilha_efeito_mais_forte(&c->efeitos, ENFRAQUECIMENTO);

    if (buff != NULL)
        valor += buff->valor;
    if (debuff != NULL)
        valor -= debuff->valor;
    if (c->defendendo)
        valor = (valor * 3) / 2;
    return (valor > 0) ? valor : 0;
}

int batalha_esta_atordoado(Combatente *c)
{
    if (c == NULL)
        return 0;
    return pilha_efeito_mais_forte(&c->efeitos, ATORDOAMENTO) != NULL;
}

void batalha_processar_efeitos(
    Combatente *c,
    int *dano_veneno,
    int *dano_queimadura,
    int *cura_recebida)
{
    int veneno = 0;
    int queimadura = 0;
    int cura = 0;

    if (combatente_esta_vivo(c))
    {
        Efeito *efeito_veneno =
            pilha_efeito_mais_forte(&c->efeitos, VENENO);

        Efeito *efeito_queimadura =
            pilha_efeito_mais_forte(&c->efeitos, QUEIMADURA);

        Efeito *regen =
            pilha_efeito_mais_forte(&c->efeitos, REGENERACAO);

        if (efeito_veneno != NULL)
        {
            veneno = -combatente_alterar_hp(c, -efeito_veneno->valor);
        }

        if (efeito_queimadura != NULL && combatente_esta_vivo(c))
        {
            queimadura =
                -combatente_alterar_hp(c, -efeito_queimadura->valor);
        }

        if (regen != NULL && combatente_esta_vivo(c))
        {
            cura = combatente_alterar_hp(c, regen->valor);
        }

        pilha_atualizar(&c->efeitos);
    }

    if (dano_veneno != NULL)
        *dano_veneno = veneno;

    if (dano_queimadura != NULL)
        *dano_queimadura = queimadura;

    if (cura_recebida != NULL)
        *cura_recebida = cura;
}

int batalha_atacar(Batalha *b, Combatente *atacante, Combatente *alvo, int *critico)
{
    if (b == NULL || !combatente_esta_vivo(atacante) || !combatente_esta_vivo(alvo))
    {
        return 0;
    }

    int atk = batalha_ataque_efetivo(atacante);
    int def = batalha_defesa_efetiva(alvo);
    int dano = atk - (def / 2);
    if (dano < 1)
        dano = 1;

    int eh_crit = testar_critico(atacante);
    if (eh_crit)
        dano = (dano * 3) / 2;
    if (critico != NULL)
        *critico = eh_crit;

    int dano_aplicado = aplicar_dano_bruto(b, alvo, dano);

    log_registrar(
        &b->historico,
        b->turno_atual,
        LOG_ATAQUE,
        atacante->nome,
        alvo->nome,
        "Ataque realizado",
        dano_aplicado,
        0);

    return dano_aplicado;
}

void batalha_defender(Combatente *c)
{
    if (combatente_esta_vivo(c))
    {
        c->defendendo = 1;
    }
}

static int executar_habilidade_alvo(Batalha *b, Combatente *usuario,
                                    const Habilidade *h, Combatente *alvo,
                                    int *critico)
{
    if (!combatente_esta_vivo(alvo))
        return 0;

    int resultado = 0;

    if (h->tipo == HAB_DANO_FISICO || h->tipo == HAB_DANO_MAGICO)
    {
        int base = (h->tipo == HAB_DANO_MAGICO)
                       ? combatente_inteligencia(usuario)
                       : batalha_ataque_efetivo(usuario);
        int def = batalha_defesa_efetiva(alvo);
        int dano = (base + h->poder) - (def / 2);
        if (dano < 1)
            dano = 1;

        if (testar_critico(usuario))
        {
            dano = (dano * 3) / 2;
            if (critico != NULL)
                *critico = 1;
        }
        resultado = aplicar_dano_bruto(b, alvo, dano);
    }
    else if (h->tipo == HAB_CURA)
    {
        int cura = h->poder + (combatente_inteligencia(usuario) / 2);
        resultado = combatente_alterar_hp(alvo, cura);
    }

    aplicar_efeito_habilidade(alvo, h);
    return resultado;
}

int batalha_usar_habilidade(Batalha *b, Combatente *usuario, int idx_hab,
                            Combatente *alvo, int *critico)
{
    if (b == NULL || !combatente_esta_vivo(usuario))
        return -1;

    if (idx_hab < 0 || idx_hab >= usuario->qtd_habilidades)
        return -1;

    Habilidade *h = &usuario->habilidades[idx_hab];

    if (!h->desbloqueada || usuario->atributos.mp < h->custo_mp)
        return -1;

    // Determina qual equipe pode ser atingida.
    int afeta_aliados;

    switch (h->tipo)
    {
    case HAB_CURA:
    case HAB_BUFF:
        afeta_aliados = 1;
        break;

    case HAB_DANO_FISICO:
    case HAB_DANO_MAGICO:
    case HAB_DEBUFF:
        afeta_aliados = 0;
        break;

    default:
        return -1;
    }

    TimeCombatente time_alvo = afeta_aliados
                                   ? usuario->time
                                   : (usuario->time == TIME_ALIADO ? TIME_INIMIGO : TIME_ALIADO);

    // Valida o alvo antes de gastar mana.
    if (!h->alvo_em_area)
    {
        if (!combatente_esta_vivo(alvo))
            return -1;

        if (alvo->time != time_alvo)
            return -1;

        if (alvo == usuario && !h->pode_autousar)
            return -1;
    }

    // A partir daqui, a habilidade é válida.
    combatente_alterar_mp(usuario, -h->custo_mp);

    if (critico != NULL)
        *critico = 0;

    // Habilidade de alvo individual.
    if (!h->alvo_em_area)
    {
        int resultado = executar_habilidade_alvo(
            b, usuario, h, alvo, critico);

        int tipo_registro;

        switch (h->tipo)
        {
        case HAB_DANO_FISICO:
        case HAB_DANO_MAGICO:
            tipo_registro = LOG_ATAQUE;
            break;

        case HAB_CURA:
            tipo_registro = LOG_CURA;
            break;

        default:
            tipo_registro = LOG_EFEITO_APLICADO;
            break;
        }

        log_registrar(
            &b->historico,
            b->turno_atual,
            tipo_registro,
            usuario->nome,
            alvo->nome,
            h->nome,
            resultado,
            0);

        return resultado;
    }

    // Habilidade em área.
    int total = 0;
    int tipo_registro;

    switch (h->tipo)
    {
    case HAB_DANO_FISICO:
    case HAB_DANO_MAGICO:
        tipo_registro = LOG_ATAQUE;
        break;

    case HAB_CURA:
        tipo_registro = LOG_CURA;
        break;

    default:
        tipo_registro = LOG_EFEITO_APLICADO;
        break;
    }

    if (time_alvo == TIME_ALIADO)
    {
        for (int i = 0; i < b->aliados->quantidade; i++)
        {
            Combatente *c = &b->aliados->membros[i];

            if (!combatente_esta_vivo(c))
                continue;

            if (c == usuario && !h->pode_autousar)
                continue;

            int resultado = executar_habilidade_alvo(
                b, usuario, h, c, critico);

            total += resultado;

            log_registrar(
                &b->historico,
                b->turno_atual,
                tipo_registro,
                usuario->nome,
                c->nome,
                h->nome,
                resultado,
                0);
        }
    }
    else
    {
        for (int i = 0; i < b->qtd_inimigos; i++)
        {
            Combatente *c = &b->inimigos[i];

            if (!combatente_esta_vivo(c))
                continue;

            int resultado = executar_habilidade_alvo(
                b, usuario, h, c, critico);

            total += resultado;

            log_registrar(
                &b->historico,
                b->turno_atual,
                tipo_registro,
                usuario->nome,
                c->nome,
                h->nome,
                resultado,
                0);
        }
    }

    return total;
}

int batalha_usar_item(Batalha *b, Combatente *usuario, const char *nome_item)
{
    if (b == NULL || b->inventario == NULL || !combatente_esta_vivo(usuario) || nome_item == NULL)
    {
        return 0;
    }

    Item *item = lista_buscar(b->inventario, nome_item);
    if (item == NULL || item->tipo != POCAO)
        return 0;

    int efeito = 0;
    if (item->recupera_hp > 0)
    {
        efeito += combatente_alterar_hp(usuario, item->recupera_hp);
    }
    if (item->recupera_mana > 0)
    {
        efeito += combatente_alterar_mp(usuario, item->recupera_mana);
    }

    if (efeito > 0)
    {
        lista_consumir(b->inventario, nome_item);

        log_registrar(
            &b->historico,
            b->turno_atual,
            LOG_USO_ITEM,
            usuario->nome,
            usuario->nome,
            nome_item,
            efeito,
            0);

        return 1;
    }
    return 0;
}