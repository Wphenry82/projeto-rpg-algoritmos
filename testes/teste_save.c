
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>
#include "../src/savegame/save.h"

#define ARQUIVO_TESTE "teste_save_temporario.dat"

// Abre um arquivo para simular dados invalidos
static FILE *abrir_teste(const char *modo) {
    FILE *arquivo = NULL;

#ifdef _MSC_VER
    if (fopen_s(&arquivo, ARQUIVO_TESTE, modo) != 0)
        return NULL;
#else
    arquivo = fopen(ARQUIVO_TESTE, modo);
#endif

    return arquivo;
}

// Compara os dados de duas campanhas
static int campanhas_iguais(
    const Campanha *a,
    const Campanha *b
) {
    return
        a->fases.fase_atual == b->fases.fase_atual &&
        a->fases.fases_concluidas ==
            b->fases.fases_concluidas &&
        a->fases.finalizada == b->fases.finalizada &&
        a->tentativas_restantes ==
            b->tentativas_restantes &&
        a->vitorias == b->vitorias &&
        a->derrotas == b->derrotas;
}

int main(void) {
    Campanha original;
    Campanha carregada;
    Campanha invalida;
    FILE *arquivo;
    int32_t valor;

    // Remove arquivos de testes anteriores
    remove(ARQUIVO_TESTE);

    campanha_inicializar(&original);
    campanha_inicializar(&carregada);

    // Teste 1: arquivo inexistente
    assert(!save_existe(ARQUIVO_TESTE));

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_ERRO_ABERTURA);

    printf("Teste 1: Arquivo inexistente - OK\n");

    // Teste 2: validacao de campanha inicial
    assert(save_validar(&original));

    printf("Teste 2: Validacao inicial - OK\n");

    // Teste 3: salvamento
    assert(save_salvar(&original, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(save_existe(ARQUIVO_TESTE));

    printf("Teste 3: Salvamento - OK\n");

    // Teste 4: carregamento
    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 4: Carregamento - OK\n");

    // Teste 5: preservacao do progresso
    campanha_registrar_vitoria(&original);
    campanha_registrar_vitoria(&original);
    campanha_registrar_derrota(&original);

    assert(save_salvar(&original, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(campanhas_iguais(&original, &carregada));
    assert(campanha_fase_atual(&carregada) == FASE_3);
    assert(campanha_tentativas(&carregada) == 2);

    printf("Teste 5: Preservacao do progresso - OK\n");

    // Teste 6: tamanho do arquivo
    arquivo = abrir_teste("rb");

    assert(arquivo != NULL);
    assert(fseek(arquivo, 0, SEEK_END) == 0);
    assert(ftell(arquivo) == 32L);
    assert(fclose(arquivo) == 0);

    printf("Teste 6: Tamanho do arquivo - OK\n");

    // Teste 7: campanha concluida
    campanha_registrar_vitoria(&original);
    campanha_registrar_vitoria(&original);

    assert(campanha_concluida(&original));

    assert(save_salvar(&original, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(campanhas_iguais(&original, &carregada));
    assert(campanha_concluida(&carregada));

    printf("Teste 7: Campanha concluida - OK\n");

    // Teste 8: rejeicao de dados invalidos
    invalida = original;
    invalida.tentativas_restantes = 99;

    assert(!save_validar(&invalida));

    assert(save_salvar(&invalida, ARQUIVO_TESTE)
           == SAVE_ERRO_DADOS);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 8: Dados invalidos - OK\n");

    // Teste 9: identificador incorreto
    arquivo = abrir_teste("wb");

    assert(arquivo != NULL);
    assert(fwrite("XXXX", 1, 4, arquivo) == 4);
    assert(fclose(arquivo) == 0);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_ERRO_FORMATO);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 9: Identificador invalido - OK\n");

    // Teste 10: arquivo incompleto
    arquivo = abrir_teste("wb");

    assert(arquivo != NULL);
    assert(fwrite("RPGS", 1, 4, arquivo) == 4);
    assert(fclose(arquivo) == 0);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_ERRO_LEITURA);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 10: Arquivo incompleto - OK\n");

    // Teste 11: versao incompativel
    arquivo = abrir_teste("wb");
    valor = 999;

    assert(arquivo != NULL);
    assert(fwrite("RPGS", 1, 4, arquivo) == 4);
    assert(fwrite(&valor, sizeof(valor), 1, arquivo) == 1);
    assert(fclose(arquivo) == 0);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_ERRO_VERSAO);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 11: Versao incompativel - OK\n");

    // Teste 12: dados corrompidos
    assert(save_salvar(&original, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    arquivo = abrir_teste("r+b");
    valor = 99;

    assert(arquivo != NULL);
    assert(fseek(arquivo, 20, SEEK_SET) == 0);
    assert(fwrite(&valor, sizeof(valor), 1, arquivo) == 1);
    assert(fclose(arquivo) == 0);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_ERRO_DADOS);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 12: Dados corrompidos - OK\n");

    // Teste 13: dados excedentes
    assert(save_salvar(&original, ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    arquivo = abrir_teste("ab");

    assert(arquivo != NULL);
    assert(fputc('X', arquivo) != EOF);
    assert(fclose(arquivo) == 0);

    assert(save_carregar(&carregada, ARQUIVO_TESTE)
           == SAVE_ERRO_FORMATO);

    assert(campanhas_iguais(&original, &carregada));

    printf("Teste 13: Dados excedentes - OK\n");

    // Teste 14: parametros invalidos
    assert(!save_validar(NULL));
    assert(!save_existe(NULL));

    assert(save_salvar(NULL, ARQUIVO_TESTE)
           == SAVE_ERRO_PARAMETRO);

    assert(save_salvar(&original, NULL)
           == SAVE_ERRO_PARAMETRO);

    assert(save_carregar(NULL, ARQUIVO_TESTE)
           == SAVE_ERRO_PARAMETRO);

    assert(save_carregar(&carregada, NULL)
           == SAVE_ERRO_PARAMETRO);

    assert(save_salvar(&original, "")
           == SAVE_ERRO_PARAMETRO);

    assert(save_excluir(NULL)
           == SAVE_ERRO_PARAMETRO);

    printf("Teste 14: Parametros invalidos - OK\n");

    // Teste 15: exclusao do salvamento
    assert(save_excluir(ARQUIVO_TESTE)
           == SAVE_SUCESSO);

    assert(!save_existe(ARQUIVO_TESTE));

    printf("Teste 15: Exclusao do salvamento - OK\n");

    printf("\nTodos os testes passaram!\n");

    return 0;
}
