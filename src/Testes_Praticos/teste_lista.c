
#include <stdio.h>
#include <string.h>

#include "../estruturas/lista.h"

int main(void) {
    ListaInventario inventario;
    lista_inicializar(&inventario);

    // Primeiro item
    Item pocao_vida = {0};
    pocao_vida.id = 1;
    strcpy(pocao_vida.nome, "Pocao de Vida");
    pocao_vida.quantidade = 2;
    pocao_vida.tipo = POCAO;
    pocao_vida.recupera_hp = 50;

    // Segundo item
    Item armadura = {0};
    armadura.id = 2;
    strcpy(armadura.nome, "Armadura");
    armadura.quantidade = 1;
    armadura.tipo = ARMADURA;

    // Terceiro item
    Item pocao_mana = {0};
    pocao_mana.id = 3;
    strcpy(pocao_mana.nome, "Pocao de Mana");
    pocao_mana.quantidade = 3;
    pocao_mana.tipo = POCAO;
    pocao_mana.recupera_mana = 40;

    printf("=== TESTE DE INSERCAO ===\n");

    lista_inserir(&inventario, &pocao_vida);
    lista_inserir(&inventario, &armadura);
    lista_inserir(&inventario, &pocao_mana);

    // Exibe a lista para verificar a ordem alfabetica
    lista_exibir(&inventario);

    printf("\n=== TESTE DE ITEM DUPLICADO ===\n");

    // Adiciona mais duas pocoes de vida
    pocao_vida.quantidade = 2;

    printf("Insercao de item igual: %d\n",
           lista_inserir(&inventario, &pocao_vida));

    Item *item = lista_buscar(&inventario, "Pocao de Vida");

    if (item != NULL) {
        printf("Quantidade esperada: 4 | Quantidade atual: %d\n",
               item->quantidade);
    }

    printf("\n=== TESTE DE ITEM DIFERENTE ===\n");

    // Mesmo nome, mas recuperacao diferente
    pocao_vida.recupera_hp = 100;

    printf("Insercao de item diferente: %d\n",
           lista_inserir(&inventario, &pocao_vida));

    printf("\n=== TESTE DE ITEM INEXISTENTE ===\n");

    printf("Consumo de item inexistente: %d\n",
           lista_consumir(&inventario, "Item Inexistente"));

    printf("\n=== INVENTARIO FINAL ===\n");

    lista_exibir(&inventario);

    lista_liberar(&inventario);

    return 0;
}
