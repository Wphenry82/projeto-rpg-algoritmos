#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#include "personagens/personagens.h"
#include "campanha/campanha.h"
#include "batalha/batalha.h"
#include "historico/desfazer.h"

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

            while (getchar() != '\n')
            {
            }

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

int main(void)
{
    setlocale(LC_ALL, ".UTF8");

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
            printf("\nEntrada invalida!\n");

            while (getchar() != '\n')
            {
            }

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
