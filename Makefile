CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -finput-charset=UTF-8 -fexec-charset=UTF-8

INCLUDES = -Isrc -Isrc/estruturas -Isrc/personagens -Isrc/classesPerson -Isrc/campanha -Isrc/batalha -Isrc/historico -Isrc/inimigos -Isrc/savegame

SRC = src/main.c \
      src/batalha/batalha.c \
      src/campanha/campanha.c \
      src/campanha/fases.c \
      src/campanha/jogo.c \
      src/campanha/recompensas.c \
      src/classesPerson/classes.c \
      src/combatente/combatente.c \
      src/estruturas/fila.c \
      src/estruturas/lista.c \
      src/estruturas/pilha.c \
      src/historico/desfazer.c \
      src/historico/log.c \
      src/historico/replay.c \
      src/inimigos/inimigo.c \
      src/personagens/personagens.c \
      src/savegame/save.c \
      src/savegame/sessao.c

OBJ = $(SRC:.c=.o)

EXEC = rpg.exe

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)
