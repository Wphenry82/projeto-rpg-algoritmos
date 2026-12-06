#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#include "personagens/personagens.h"
#include "campanha/campanha.h"
#include "batalha/batalha.h"
#include "historico/desfazer.h"
#include "inimigos/inimigo.h"
#include "campanha/recompensas.h"
#include "historico/replay.h"

static void limpar_entrada(void)
{
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
    }
}

static void oferecer_replay_batalha(Batalha *batalha)
{
    int opcao;

    printf("\nDeseja visualizar o replay da batalha?\n");
    printf("1 - Sim\n");
    printf("2 - Nao\n");
    printf("Escolha: ");

    if (scanf("%d", &opcao) != 1)
    {
        printf("Entrada invalida!\n");
        limpar_entrada();
        return;
    }

    if (opcao != 1)
        return;

    Replay replay;

    replay_inicializar(&replay);

    if (!replay_iniciar(&replay, &batalha->historico))
    {
        printf("\nNao foi possivel iniciar o replay!\n");
        return;
    }

    limpar_entrada();

    while (!replay_finalizado(&replay))
    {
        replay_exibir_proximo(&replay);

        if (!replay_finalizado(&replay))
        {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }
    }

    printf("\nReplay concluido!\n");

    replay_finalizar(&replay);
}

void selecionar_equipe(Equipe *equipe)
{
    int opcao;
    int escolhidos[6] = {0};

    equipe_inicializar(equipe);

    while (equipe->quantidade < MAX_EQUIPE)
    {
        printf("\n====================================\n");
        printf("        ESCOLHA SEU PERSONAGEM\n");
        printf("====================================\n");

        printf("Personagens escolhidos: %d/%d\n\n",
               equipe->quantidade, MAX_EQUIPE);

        printf("1 - Tank       (%s)\n", personagem_nome_classe(CLASSE_TANK));
        printf("2 - Cavaleiro  (%s)\n", personagem_nome_classe(CLASSE_CAVALEIRO));
        printf("3 - Healer     (%s)\n", personagem_nome_classe(CLASSE_HEALER));
        printf("4 - Arqueiro   (%s)\n", personagem_nome_classe(CLASSE_ARQUEIRO));
        printf("5 - Mago       (%s)\n", personagem_nome_classe(CLASSE_MAGO));
        printf("6 - Assassino  (%s)\n", personagem_nome_classe(CLASSE_ASSASSINO));

        printf("\nEscolha uma classe: ");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");

            limpar_entrada();

            continue;
        }

        if (opcao < 1 || opcao > 6)
        {
            printf("Classe invalida! Tente novamente.\n");
            continue;
        }

        if (escolhidos[opcao - 1])
        {
            printf("Esse personagem ja foi escolhido!\n");
            continue;
        }

        ClassePersonagem classe = (ClassePersonagem)(opcao - 1);
        const char *nome = personagem_nome_classe(classe);

        if (!equipe_adicionar(equipe, nome, classe))
        {
            printf("Nao foi possivel adicionar o personagem.\n");
            continue;
        }

        escolhidos[opcao - 1] = 1;

        printf("\n%s foi adicionado a equipe!\n", nome);
    }

    printf("\nEquipe completa!\n");
}

int gerar_inimigos_fase(TipoFase fase, Inimigo inimigos[MAX_INIMIGOS])
{
    int quantidade = 0;
    int nivel = (int)fase;

    switch (fase)
    {
    case FASE_1:
        for (int i = 0; i < 5; i++)
        {
            inimigo_criar(&inimigos[quantidade], INIM_GOBLIN, nivel);

            snprintf(inimigos[quantidade].nome, INIMIGO_NOME_MAX,
                     "%s Nv.%d #%d",
                     inimigo_nome_tipo(INIM_GOBLIN), nivel, i + 1);

            quantidade++;
        }
        break;

    case FASE_2:
        for (int i = 0; i < 3; i++)
        {
            inimigo_criar(&inimigos[quantidade], INIM_ORC, nivel);

            snprintf(inimigos[quantidade].nome, INIMIGO_NOME_MAX,
                     "%s Nv.%d #%d",
                     inimigo_nome_tipo(INIM_ORC), nivel, i + 1);

            quantidade++;
        }

        for (int i = 0; i < 3; i++)
        {
            inimigo_criar(&inimigos[quantidade], INIM_ESQUELETO, nivel);

            snprintf(inimigos[quantidade].nome, INIMIGO_NOME_MAX,
                     "%s Nv.%d #%d",
                     inimigo_nome_tipo(INIM_ESQUELETO), nivel, i + 1);

            quantidade++;
        }
        break;

    case FASE_3:
        for (int i = 0; i < 4; i++)
        {
            inimigo_criar(&inimigos[quantidade], INIM_LOBISOMEM, nivel);

            snprintf(inimigos[quantidade].nome, INIMIGO_NOME_MAX,
                     "%s Nv.%d #%d",
                     inimigo_nome_tipo(INIM_LOBISOMEM), nivel, i + 1);

            quantidade++;
        }

        for (int i = 0; i < 3; i++)
        {
            inimigo_criar(&inimigos[quantidade], INIM_MAGO_SOMBRIO, nivel);

            snprintf(inimigos[quantidade].nome, INIMIGO_NOME_MAX,
                     "%s Nv.%d #%d",
                     inimigo_nome_tipo(INIM_MAGO_SOMBRIO), nivel, i + 1);

            quantidade++;
        }
        break;

    case FASE_BOSS:
        inimigo_criar(&inimigos[quantidade++], INIM_ORC, nivel);
        inimigo_criar(&inimigos[quantidade++], INIM_ESQUELETO, nivel);
        inimigo_criar(&inimigos[quantidade++], INIM_LOBISOMEM, nivel);
        inimigo_criar(&inimigos[quantidade++], INIM_BOSS, nivel);
        break;

    default:
        return 0;
    }

    return quantidade;
}

int preparar_batalha(
    Batalha *batalha,
    Equipe *equipe,
    Campanha *campanha,
    ListaInventario *inventario)
{
    if (batalha == NULL || equipe == NULL || campanha == NULL)
        return 0;

    TipoFase fase = (TipoFase)campanha_fase_atual(campanha);

    Inimigo inimigos[MAX_INIMIGOS];
    Combatente combatentes[MAX_INIMIGOS] = {0};

    int quantidade = gerar_inimigos_fase(fase, inimigos);

    if (quantidade <= 0)
        return 0;

    for (int i = 0; i < quantidade; i++)
    {
        inimigo_para_combatente(&inimigos[i], &combatentes[i]);
    }

    batalha_iniciar(
        batalha,
        equipe,
        combatentes,
        quantidade,
        inventario);

    for (int i = 0; i < quantidade; i++)
    {
        combatente_liberar(&combatentes[i]);
    }

    return 1;
}

void entregar_recompensa(Equipe *equipe, ListaInventario *inventario,
                         TipoFase fase)
{
    if (equipe == NULL || inventario == NULL || equipe->quantidade == 0)
        return;

    int sorte_total = 0;

    for (int i = 0; i < equipe->quantidade; i++)
    {
        sorte_total += combatente_sorte(&equipe->membros[i]);
    }

    int sorte_media = sorte_total / equipe->quantidade;

    Recompensa recompensa = recompensas_sortear(fase, sorte_media);

    Item item;

    if (!recompensas_criar_item(recompensa.tipo, &item))
    {
        printf("\nNao foi possivel criar a recompensa!\n");
        return;
    }

    if (!lista_inserir(inventario, &item))
    {
        printf("\nNao foi possivel adicionar a recompensa ao inventario!\n");
        return;
    }

    printf("\n========== RECOMPENSA ==========\n");
    printf("Voce recebeu: %s\n", item.nome);
    printf("Categoria: %s\n", recompensas_nome(recompensa.tipo));

    lista_exibir(inventario);
}

static int mostrar_equipamentos_disponiveis(ListaInventario *inventario)
{
    NoItem *atual = inventario->inicio;
    int quantidade = 0;

    printf("\n--- ITENS DISPONIVEIS ---\n");

    while (atual != NULL)
    {
        if (atual->item.tipo != POCAO)
        {
            quantidade++;

            printf("%d - %s | Quantidade: %d | Tipo: %d\n",
                   quantidade,
                   atual->item.nome,
                   atual->item.quantidade,
                   atual->item.tipo);
        }

        atual = atual->prox;
    }

    return quantidade;
}

static NoItem *buscar_equipamento_por_indice(
    ListaInventario *inventario,
    int opcao)
{
    NoItem *atual = inventario->inicio;
    int indice = 0;

    while (atual != NULL)
    {
        if (atual->item.tipo != POCAO)
        {
            indice++;

            if (indice == opcao)
                return atual;
        }

        atual = atual->prox;
    }

    return NULL;
}

static void equipar_item_selecionado(
    Combatente *personagem,
    ListaInventario *inventario,
    NoItem *atual)
{
    Item novo = atual->item;
    Item anterior;
    int tinha_anterior = 0;

    char nome_item[50];

    snprintf(nome_item, sizeof(nome_item), "%s", novo.nome);

    if (!combatente_equipar(personagem, &novo,
                            &anterior, &tinha_anterior))
    {
        printf("Nao foi possivel equipar esse item!\n");
        return;
    }

    lista_consumir(inventario, nome_item);

    if (tinha_anterior)
    {
        if (!lista_inserir(inventario, &anterior))
        {
            printf("Aviso: nao foi possivel devolver o equipamento anterior!\n");
        }
    }

    printf("\n%s equipou %s!\n", personagem->nome, novo.nome);
}

void menu_equipamentos(Equipe *equipe, ListaInventario *inventario)
{
    if (equipe == NULL || inventario == NULL)
        return;

    int opcao;

    printf("\n========== EQUIPAMENTOS ==========\n");

    printf("\n--- PERSONAGENS ---\n");

    for (int i = 0; i < equipe->quantidade; i++)
    {
        printf("%d - %s\n", i + 1, equipe->membros[i].nome);
    }

    printf("\nEscolha um personagem: ");

    if (scanf("%d", &opcao) != 1)
    {
        printf("Entrada invalida!\n");

        limpar_entrada();

        return;
    }

    if (opcao < 1 || opcao > equipe->quantidade)
    {
        printf("Personagem invalido!\n");
        return;
    }

    Combatente *personagem = &equipe->membros[opcao - 1];

    int quantidade = mostrar_equipamentos_disponiveis(inventario);

    if (quantidade == 0)
    {
        printf("Nenhum equipamento disponivel!\n");
        return;
    }

    printf("\nEscolha um equipamento: ");

    if (scanf("%d", &opcao) != 1)
    {
        printf("Entrada invalida!\n");

        limpar_entrada();

        return;
    }

    if (opcao < 1 || opcao > quantidade)
    {
        printf("Equipamento invalido!\n");
        return;
    }

    NoItem *atual = buscar_equipamento_por_indice(inventario, opcao);

    if (atual == NULL)
        return;

    equipar_item_selecionado(personagem, inventario, atual);
}

void mostrar_habilidades(const Combatente *combatente)
{
    printf("\n========== HABILIDADES ==========\n");

    for (int i = 0; i < combatente->qtd_habilidades; i++)
    {
        Habilidade habilidade = combatente->habilidades[i];

        printf("%d - %s | Mana: %d | Poder: %d",
               i + 1,
               habilidade.nome,
               habilidade.custo_mp,
               habilidade.poder);

        if (habilidade.desbloqueada)
        {
            printf(" [DESBLOQUEADA]");

            if (combatente->atributos.mp < habilidade.custo_mp)
                printf(" [MANA INSUFICIENTE]");
        }
        else
        {
            printf(" [BLOQUEADA]");
        }

        printf("\n");
    }
}

void mostrar_efeitos(const Combatente *combatente)
{
    const Efeito *atual = combatente->efeitos.topo;

    if (atual == NULL)
    {
        printf("Efeitos: Nenhum\n");
        return;
    }

    printf("Efeitos ativos:\n");

    while (atual != NULL)
    {
        printf("- %s | Valor: %d | Duracao: %d turnos\n",
               atual->nome,
               atual->valor,
               atual->duracao);

        atual = atual->prox;
    }
}

int menu_acoes_combate(void)
{
    int opcao;

    do
    {
        printf("\n========== SEU TURNO ==========\n");
        printf("1 - Atacar\n");
        printf("2 - Defender\n");
        printf("3 - Usar habilidade\n");
        printf("4 - Usar item\n");
        printf("Escolha sua acao: ");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");

            limpar_entrada();

            opcao = 0;
        }

        if (opcao < 1 || opcao > 4)
        {
            printf("Opcao invalida! Escolha entre 1 e 4.\n");
        }

    } while (opcao < 1 || opcao > 4);

    return opcao;
}

Combatente *selecionar_alvo(Combatente combatentes[], int quantidade)
{
    int opcao;

    while (1)
    {
        printf("\n========== ESCOLHA O ALVO ==========\n");

        int alvos_vivos = 0;

        for (int i = 0; i < quantidade; i++)
        {
            if (combatente_esta_vivo(&combatentes[i]))
            {
                printf("%d - %s | HP: %d/%d\n",
                       i + 1,
                       combatentes[i].nome,
                       combatentes[i].atributos.hp,
                       combatentes[i].atributos.hp_max);

                alvos_vivos++;
            }
        }

        if (alvos_vivos == 0)
        {
            printf("Nao existem alvos vivos!\n");
            return NULL;
        }

        printf("Escolha um alvo: ");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");

            limpar_entrada();

            continue;
        }

        if (opcao < 1 || opcao > quantidade)
        {
            printf("Opcao invalida!\n");
            continue;
        }

        if (!combatente_esta_vivo(&combatentes[opcao - 1]))
        {
            printf("Esse alvo ja foi derrotado!\n");
            continue;
        }

        return &combatentes[opcao - 1];
    }
}

int executar_habilidade_aliado(Batalha *batalha, Combatente *atual);
int executar_item_aliado(Batalha *batalha, Combatente *atual);

void executar_acao_aliado(Batalha *batalha, Combatente *atual)
{
    while (1)
    {
        int opcao = menu_acoes_combate();

        if (opcao == 1)
        {
            Combatente *alvo = selecionar_alvo(
                batalha->inimigos,
                batalha->qtd_inimigos);

            if (alvo == NULL)
                continue;

            int critico = 0;

            int dano = batalha_atacar(
                batalha,
                atual,
                alvo,
                &critico);

            printf("\n%s atacou %s!\n", atual->nome, alvo->nome);
            printf("Dano causado: %d\n", dano);

            if (critico)
                printf("ATAQUE CRITICO!\n");

            if (!combatente_esta_vivo(alvo))
                printf("%s foi derrotado!\n", alvo->nome);

            return;
        }
        else if (opcao == 2)
        {
            batalha_defender(atual);

            printf("\n%s assumiu uma postura defensiva!\n", atual->nome);

            return;
        }
        else if (opcao == 3)
        {
            if (executar_habilidade_aliado(batalha, atual))
                return;
        }
        else if (opcao == 4)
        {
            if (executar_item_aliado(batalha, atual))
                return;
        }

        printf("\nEscolha outra acao. Seu turno ainda nao terminou!\n");
    }
}

static Habilidade *selecionar_habilidade_disponivel(
    Combatente *atual,
    int *indice)
{
    if (atual == NULL || indice == NULL)
        return NULL;

    if (atual->qtd_habilidades <= 0)
    {
        printf("\nEsse personagem nao possui habilidades!\n");
        return NULL;
    }

    mostrar_habilidades(atual);

    int opcao;

    while (1)
    {
        printf("\nEscolha uma habilidade: ");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");
            limpar_entrada();
            continue;
        }

        if (opcao < 1 || opcao > atual->qtd_habilidades)
        {
            printf("Habilidade invalida!\n");
            continue;
        }

        break;
    }

    *indice = opcao - 1;

    Habilidade *habilidade = &atual->habilidades[*indice];

    if (!habilidade->desbloqueada)
    {
        printf("\nEssa habilidade esta bloqueada!\n");
        return NULL;
    }

    if (atual->atributos.mp < habilidade->custo_mp)
    {
        printf("\nMana insuficiente!\n");
        return NULL;
    }

    return habilidade;
}

int executar_habilidade_aliado(Batalha *batalha, Combatente *atual)
{
    int indice;

    Habilidade *habilidade = selecionar_habilidade_disponivel(
        atual,
        &indice);

    if (habilidade == NULL)
        return 0;

    Combatente *alvo = NULL;

    if (!habilidade->alvo_em_area)
    {
        if (habilidade->tipo == HAB_CURA ||
            habilidade->tipo == HAB_BUFF)
        {
            alvo = selecionar_alvo(
                batalha->aliados->membros,
                batalha->aliados->quantidade);
        }
        else
        {
            alvo = selecionar_alvo(
                batalha->inimigos,
                batalha->qtd_inimigos);
        }

        if (alvo == NULL)
            return 0;
    }

    int critico = 0;

    int resultado = batalha_usar_habilidade(
        batalha,
        atual,
        indice,
        alvo,
        &critico);

    if (resultado < 0)
    {
        printf("\nNao foi possivel utilizar a habilidade!\n");
        return 0;
    }

    printf("\n%s utilizou %s!\n", atual->nome, habilidade->nome);
    printf("Efeito aplicado: %d\n", resultado);

    if (critico)
        printf("ATAQUE CRITICO!\n");

    return 1;
}

static int mostrar_pocoes_disponiveis(ListaInventario *inventario)
{
    NoItem *item = inventario->inicio;
    int quantidade = 0;

    printf("\n========== POCOES DISPONIVEIS ==========\n");

    while (item != NULL)
    {
        if (item->item.tipo == POCAO && item->item.quantidade > 0)
        {
            quantidade++;

            printf("%d - %s | Quantidade: %d | HP: +%d | MP: +%d\n",
                   quantidade,
                   item->item.nome,
                   item->item.quantidade,
                   item->item.recupera_hp,
                   item->item.recupera_mana);
        }

        item = item->prox;
    }

    return quantidade;
}

static NoItem *buscar_pocao_por_indice(
    ListaInventario *inventario,
    int opcao)
{
    NoItem *item = inventario->inicio;
    int indice = 0;

    while (item != NULL)
    {
        if (item->item.tipo == POCAO && item->item.quantidade > 0)
        {
            indice++;

            if (indice == opcao)
                return item;
        }

        item = item->prox;
    }

    return NULL;
}

int executar_item_aliado(Batalha *batalha, Combatente *atual)
{
    if (batalha->inventario == NULL)
    {
        printf("\nInventario indisponivel!\n");
        return 0;
    }

    int quantidade = mostrar_pocoes_disponiveis(batalha->inventario);

    if (quantidade == 0)
    {
        printf("Nenhuma pocao disponivel!\n");
        return 0;
    }

    int opcao;

    while (1)
    {
        printf("\nEscolha uma pocao: ");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");

            limpar_entrada();

            continue;
        }

        if (opcao < 1 || opcao > quantidade)
        {
            printf("Opcao invalida!\n");
            continue;
        }

        break;
    }

    NoItem *item = buscar_pocao_por_indice(
        batalha->inventario,
        opcao);

    if (item == NULL)
        return 0;

    char nome_item[50];

    snprintf(nome_item, sizeof(nome_item), "%s", item->item.nome);

    if (batalha_usar_item(batalha, atual, nome_item))
    {
        printf("\n%s utilizou %s!\n", atual->nome, nome_item);
        return 1;
    }
    else
    {
        printf("\nNao foi possivel utilizar essa pocao!\n");
        return 0;
    }
}

void executar_acao_inimigo(Batalha *batalha, Combatente *atual)
{
    int aliados_vivos[MAX_EQUIPE];
    int quantidade = 0;

    for (int i = 0; i < batalha->aliados->quantidade; i++)
    {
        if (combatente_esta_vivo(&batalha->aliados->membros[i]))
        {
            aliados_vivos[quantidade] = i;
            quantidade++;
        }
    }

    if (quantidade == 0)
        return;

    // 20% de chance de defender.
    if (rand() % 100 < 20)
    {
        batalha_defender(atual);

        printf("\n%s assumiu uma postura defensiva!\n", atual->nome);
        return;
    }

    // Escolhe aleatoriamente um aliado vivo.
    int indice = aliados_vivos[rand() % quantidade];

    Combatente *alvo = &batalha->aliados->membros[indice];

    int critico = 0;

    int dano = batalha_atacar(
        batalha,
        atual,
        alvo,
        &critico);

    printf("\n%s atacou %s!\n", atual->nome, alvo->nome);
    printf("Dano causado: %d\n", dano);

    if (critico)
        printf("ATAQUE CRITICO!\n");

    if (!combatente_esta_vivo(alvo))
        printf("%s foi derrotado!\n", alvo->nome);
}

void mostrar_iniciativa_inicial(const Batalha *batalha)
{
    printf("\n========== SORTEIO DE INICIATIVA ==========\n");

    NoFila *atual = batalha->ordem_turnos.inicio;
    int posicao = 1;

    while (atual != NULL)
    {
        Combatente *c = atual->participante;

        printf("%d. %-20s | Velocidade: %d | Dado: %d | Iniciativa: %d\n",
               posicao,
               c->nome,
               c->atributos.velocidade,
               atual->valor_dado,
               atual->iniciativa);

        atual = atual->prox;
        posicao++;
    }
}

void mostrar_ordem_turnos(const Batalha *batalha)
{
    printf("\n========== PROXIMA ORDEM DE TURNOS ==========\n");

    NoFila *atual = batalha->ordem_turnos.inicio;
    int posicao = 1;

    while (atual != NULL)
    {
        printf("%d. %s\n", posicao, atual->participante->nome);

        atual = atual->prox;
        posicao++;
    }
}

void mostrar_status_batalha(const Batalha *batalha)
{
    printf("\n========== STATUS DA BATALHA ==========\n");

    printf("\n--- ALIADOS ---\n");

    for (int i = 0; i < batalha->aliados->quantidade; i++)
    {
        Combatente *c = &batalha->aliados->membros[i];

        printf("%-15s | HP: %d/%d | Mana: %d/%d | %s\n",
               c->nome,
               c->atributos.hp,
               c->atributos.hp_max,
               c->atributos.mp,
               c->atributos.mp_max,
               combatente_esta_vivo(c) ? "VIVO" : "DERROTADO");

        mostrar_efeitos(c);
    }

    printf("\n--- INIMIGOS ---\n");

    for (int i = 0; i < batalha->qtd_inimigos; i++)
    {
        const Combatente *c = &batalha->inimigos[i];

        printf("%-20s | HP: %d/%d | Mana: %d/%d | %s\n",
               c->nome,
               c->atributos.hp,
               c->atributos.hp_max,
               c->atributos.mp,
               c->atributos.mp_max,
               combatente_esta_vivo(c) ? "VIVO" : "DERROTADO");

        mostrar_efeitos(c);
    }
}

void executar_turnos_batalha(Batalha *batalha)
{
    while (batalha_verificar_estado(batalha) == BATALHA_EM_ANDAMENTO)
    {

        mostrar_status_batalha(batalha);
        mostrar_ordem_turnos(batalha);

        Combatente *atual = batalha_proximo_turno(batalha);

        if (atual == NULL)
        {
            printf("\nErro: fila de turnos vazia!\n");
            break;
        }

        printf("\n====================================\n");
        printf("           TURNO DE %s\n", atual->nome);
        printf("====================================\n");

        int dano_veneno = 0;
        int dano_queimadura = 0;
        int cura = 0;

        batalha_processar_efeitos(
            atual,
            &dano_veneno,
            &dano_queimadura,
            &cura);
        if (dano_veneno > 0)
        {
            log_registrar(
                &batalha->historico,
                batalha->turno_atual,
                LOG_DANO,
                "Veneno",
                atual->nome,
                "Dano causado por veneno",
                dano_veneno,
                0);
        }

        if (dano_queimadura > 0)
        {
            log_registrar(
                &batalha->historico,
                batalha->turno_atual,
                LOG_DANO,
                "Queimadura",
                atual->nome,
                "Dano causado por queimadura",
                dano_queimadura,
                0);
        }

        if (cura > 0)
        {
            log_registrar(
                &batalha->historico,
                batalha->turno_atual,
                LOG_CURA,
                "Regeneracao",
                atual->nome,
                "Vida recuperada por regeneracao",
                cura,
                0);
        }

        if (dano_veneno > 0)
        {
            printf("%s sofreu %d de dano por Veneno!\n",
                   atual->nome, dano_veneno);
        }

        if (dano_queimadura > 0)
        {
            printf("%s sofreu %d de dano por Queimadura!\n",
                   atual->nome, dano_queimadura);
        }

        if (cura > 0)
        {
            printf("%s recuperou %d de vida por Regeneracao!\n",
                   atual->nome, cura);
        }

        if (dano_veneno > 0 || dano_queimadura > 0 || cura > 0)
        {
            printf("HP restante: %d/%d\n",
                   atual->atributos.hp,
                   atual->atributos.hp_max);
        }

        if (!combatente_esta_vivo(atual))
        {
            if (dano_queimadura > 0)
                printf("%s foi derrotado pela Queimadura!\n", atual->nome);
            else if (dano_veneno > 0)
                printf("%s foi derrotado pelo Veneno!\n", atual->nome);
        }

        if (batalha_verificar_estado(batalha) == BATALHA_EM_ANDAMENTO &&
            combatente_esta_vivo(atual))
        {
            if (batalha_esta_atordoado(atual))
            {
                printf("%s esta atordoado e perdeu o turno!\n", atual->nome);
            }
            else if (atual->time == TIME_ALIADO)
            {
                executar_acao_aliado(batalha, atual);
            }
            else
            {
                executar_acao_inimigo(batalha, atual);
            }
        }

        batalha_finalizar_turno(batalha, atual);
    }

    SituacaoBatalha resultado = batalha_verificar_estado(batalha);

    if (resultado == BATALHA_VITORIA)
        printf("\nTODOS OS INIMIGOS FORAM DERROTADOS! VITORIA!\n");
    else if (resultado == BATALHA_DERROTA)
        printf("\nSUA EQUIPE FOI DERROTADA!\n");
}

int main(void)
{
    setlocale(LC_ALL, ".UTF8");
    srand((unsigned int)time(NULL));

    int opcao = 0;

    Equipe equipe;
    equipe_inicializar(&equipe);
    Campanha campanha;
    campanha_inicializar(&campanha);
    ListaInventario inventario;
    lista_inicializar(&inventario);

    do
    {
        printf("\n====================================\n");
        printf("       RPG - AVENTURA MEDIEVAL\n");
        printf("====================================\n");
        printf("1 - Iniciar jogo\n");
        printf("2 - Sair\n");
        printf("Bem-vindo à aventura! Escolha uma opção.\n");

        if (scanf("%d", &opcao) != 1)
        {
            if (feof(stdin))
                break;
            printf("\nEntrada invalida!\n");

            limpar_entrada();

            opcao = 0;
            continue;
        }

        switch (opcao)
        {
        case 1:
            if (equipe.quantidade == 0)
            {
                printf("\nIniciando aventura...\n");
                selecionar_equipe(&equipe);
            }
            else
            {
                printf("\nSua equipe ja foi criada!\n");
            }

            Atributos atributos_antes_batalha[MAX_EQUIPE];

            for (int i = 0; i < equipe.quantidade; i++)
            {
                atributos_antes_batalha[i] = equipe.membros[i].atributos;
            }

            if (campanha_concluida(&campanha))
            {
                printf("\n====================================\n");
                printf("       CAMPANHA CONCLUIDA!\n");
                printf("====================================\n");
                printf("Voce ja derrotou o Boss e concluiu a aventura!\n");
                printf("Obrigado por jogar!\n");

                break;
            }

            Batalha batalha;

            if (!preparar_batalha(&batalha, &equipe, &campanha, &inventario))
            {
                printf("\nErro ao preparar a batalha!\n");
                break;
            }

            printf("\n====================================\n");
            printf("          BATALHA INICIADA\n");
            printf("====================================\n");

            printf("Fase atual: %d\n", campanha_fase_atual(&campanha));
            printf("Adversarios: %d\n", batalha.qtd_inimigos);

            for (int i = 0; i < batalha.qtd_inimigos; i++)
            {
                printf("- %s\n", batalha.inimigos[i].nome);
            }

            mostrar_iniciativa_inicial(&batalha);

            executar_turnos_batalha(&batalha);

            if (batalha_verificar_estado(&batalha) == BATALHA_DERROTA)
            {
                printf("\nRestaurando os atributos da equipe...\n");

                for (int i = 0; i < equipe.quantidade; i++)
                {
                    equipe.membros[i].atributos = atributos_antes_batalha[i];
                    equipe.membros[i].vivo = 1;
                    equipe.membros[i].defendendo = 0;

                    pilha_liberar(&equipe.membros[i].efeitos);
                    pilha_inicializar(&equipe.membros[i].efeitos);
                }

                printf("A equipe foi restaurada!\n");

                ResultadoCampanha resultado = campanha_registrar_derrota(&campanha);

                if (resultado == CAMPANHA_TENTAR_NOVAMENTE)
                {
                    printf("\nVoce perdeu a batalha!\n");
                    printf("Tentativas restantes: %d\n",
                           campanha_tentativas(&campanha));
                }
                else if (resultado == CAMPANHA_REINICIADA)
                {
                    printf("\nVoce esgotou suas tentativas!\n");
                    printf("A campanha foi reiniciada.\n");
                }
            }

            else if (batalha_verificar_estado(&batalha) == BATALHA_VITORIA)
            {
                TipoFase fase_vencida = (TipoFase)campanha_fase_atual(&campanha);

                entregar_recompensa(&equipe, &inventario, fase_vencida);
                menu_equipamentos(&equipe, &inventario);

                ResultadoCampanha resultado = campanha_registrar_vitoria(&campanha);

                if (resultado == CAMPANHA_AVANCOU)
                {
                    printf("\nParabens! Voce venceu a batalha!\n");
                    printf("Avancando para a proxima fase...\n");
                    printf("Proxima fase: %d\n", campanha_fase_atual(&campanha));
                }
                else if (resultado == CAMPANHA_CONCLUIDA)
                {
                    printf("\nPARABENS! VOCE CONCLUIU A CAMPANHA!\n");
                }
            }

            log_registrar(
                &batalha.historico,
                batalha.turno_atual,
                LOG_FIM_BATALHA,
                NULL,
                NULL,
                "Batalha encerrada",
                0,
                0);

            oferecer_replay_batalha(&batalha);
            batalha_encerrar(&batalha);

            break;

        case 2:
            printf("\nObrigado por jogar!\n");
            break;

        default:
            printf("\nOpcao invalida! Tente novamente.\n");
            break;
        }

    } while (opcao != 2);

    equipe_liberar(&equipe);
    lista_liberar(&inventario);

    return 0;
}
