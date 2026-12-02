
#include <stdio.h>
#include <string.h>

#include "../estruturas/pilha.h"

int main(void)
{
       PilhaEfeitos pilha;
       pilha_inicializar(&pilha);

       Efeito veneno = {0};

       strcpy(veneno.nome, "Veneno");
       veneno.duracao = 3;
       veneno.tipo = VENENO;
       veneno.valor = 10;

       printf("=== TESTE DE INSERCAO ===\n");

       printf("Inserir veneno: %d\n",
              pilha_push(&pilha, &veneno));

       Efeito queimadura = {0};

       strcpy(queimadura.nome, "Queimadura");
       queimadura.duracao = 2;
       queimadura.tipo = QUEIMADURA;
       queimadura.valor = 15;

       printf("Inserir queimadura: %d\n",
              pilha_push(&pilha, &queimadura));

       printf("\n=== TESTE DO TOPO ===\n");

       Efeito *topo = pilha_topo(&pilha);

       if (topo != NULL)
       {
              printf("Efeito no topo: %s\n", topo->nome);
       }

       printf("\n=== TESTE DE DURACAO INVALIDA ===\n");

       Efeito invalido = {0};

       strcpy(invalido.nome, "Regeneracao");
       invalido.duracao = 0;
       invalido.tipo = REGENERACAO;

       printf("Inserir efeito invalido: %d\n",
              pilha_push(&pilha, &invalido));

       printf("\n=== TESTE DE NOME VAZIO ===\n");

       Efeito sem_nome = {0};

       sem_nome.duracao = 3;
       sem_nome.tipo = VENENO;

       printf("Inserir efeito sem nome: %d\n",
              pilha_push(&pilha, &sem_nome));

       printf("\n=== TESTE DE REMOCAO ===\n");

       Efeito removido;

       printf("Remocao: %d\n", pilha_pop(&pilha, &removido));
       printf("Efeito removido: %s\n", removido.nome);

       topo = pilha_topo(&pilha);

       if (topo != NULL)
       {
              printf("Novo topo: %s\n", topo->nome);
       }

       printf("\n=== TESTE DE REMOCAO POR TIPO ===\n");

       // Limpa os efeitos restantes do teste anterior
       pilha_liberar(&pilha);
       pilha_inicializar(&pilha);

       // Insere novamente os efeitos
       pilha_push(&pilha, &veneno);
       pilha_push(&pilha, &queimadura);
       pilha_push(&pilha, &veneno);

       // Remove todos os efeitos de veneno
       int quantidade_removida = pilha_remover_tipo(&pilha, VENENO);

       printf("Efeitos removidos: %d\n", quantidade_removida);

       // Verifica o novo topo
       topo = pilha_topo(&pilha);

       if (topo != NULL)
       {
              printf("Novo topo: %s\n", topo->nome);
       }

       printf("\n=== TESTE DE ATUALIZACAO ===\n");

       // Limpa a pilha antes do teste
       pilha_liberar(&pilha);
       pilha_inicializar(&pilha);

       // Insere efeitos com duracoes diferentes
       veneno.duracao = 3;
       queimadura.duracao = 2;

       pilha_push(&pilha, &veneno);
       pilha_push(&pilha, &queimadura);

       // Atualiza uma rodada
       pilha_atualizar(&pilha);

       // Consulta os efeitos restantes
       topo = pilha_topo(&pilha);

       while (topo != NULL)
       {
              printf("%s - Duracao: %d\n",
                     topo->nome, topo->duracao);

              topo = topo->prox;
       }

       printf("\n=== SEGUNDA ATUALIZACAO ===\n");

       pilha_atualizar(&pilha);

       topo = pilha_topo(&pilha);

       while (topo != NULL)
       {
              printf("%s - Duracao: %d\n",
                     topo->nome, topo->duracao);

              topo = topo->prox;
       }

       printf("\n=== TESTE DE REDUCAO DE DURACAO ===\n");

       // Limpa a pilha
       pilha_liberar(&pilha);
       pilha_inicializar(&pilha);

       // Define a duracao dos efeitos
       veneno.duracao = 4;
       queimadura.duracao = 3;

       // Insere os efeitos na pilha
       pilha_push(&pilha, &veneno);
       pilha_push(&pilha, &queimadura);

       // Reduz a duracao do veneno em 2
       int alterados = pilha_reduzir_duracao(&pilha, VENENO, 2);

       printf("Efeitos alterados: %d\n", alterados);

       // Mostra os efeitos restantes
       topo = pilha_topo(&pilha);

       while (topo != NULL)
       {
              printf("%s - Duracao: %d\n", topo->nome, topo->duracao);
              topo = topo->prox;
       }

       printf("\n=== TESTE DO EFEITO MAIS FORTE ===\n");

       // Limpa a pilha antes do teste
       pilha_liberar(&pilha);
       pilha_inicializar(&pilha);

       // Define os efeitos
       veneno.valor = 10;
       veneno.duracao = 4;

       queimadura.valor = 25;
       queimadura.duracao = 3;

       // Insere os efeitos
       pilha_push(&pilha, &veneno);
       pilha_push(&pilha, &queimadura);

       // Busca o efeito mais forte do tipo VENENO
       Efeito *forte = pilha_efeito_mais_forte(&pilha, VENENO);

       if (forte != NULL)
       {
              printf("Efeito mais forte: %s\n", forte->nome);
              printf("Valor: %d\n", forte->valor);
       }
       else
       {
              printf("Nenhum efeito encontrado.\n");
       }

       // Libera a memoria da pilha
       pilha_liberar(&pilha);

       return 0;
}
