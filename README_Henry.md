
# Módulos de fila de iniciativa, campanha e salvamento (Henry)

Parte do Grupo 3 – RPG de batalha por turnos.

## Responsabilidade

Conforme a divisão atual das responsabilidades do grupo, referente à seção 7.4 da RevBib3:

- `fila.h` / `fila.c` — fila de iniciativa, ordenação inicial e rotação dos turnos dos combatentes
- `fases.h` / `fases.c` — progressão das fases e controle da quantidade de inimigos
- `campanha.h` / `campanha.c` — gerenciamento de vitórias, derrotas, tentativas e reinicialização da campanha
- `save.h` / `save.c` — salvamento, carregamento e validação do progresso da campanha
- `recompensas.h` / `recompensas.c` — sorteio de recompensas influenciado pelo atributo Sorte

## Funcionalidades implementadas

- Fila simplesmente encadeada com controle de início, fim e tamanho.
- Cálculo automático da iniciativa utilizando Velocidade e um valor aleatório de 1 a 20.
- Ordenação inicial decrescente por iniciativa.
- Rotação dos turnos seguindo o princípio FIFO.
- Remoção de combatentes derrotados.
- Controle das três fases principais e da fase final do Boss.
- Cinco inimigos na primeira fase, seis na segunda e sete na terceira.
- Boss acompanhado de três inimigos na fase final.
- Controle de três tentativas por campanha.
- Reinicialização automática após a terceira derrota.
- Salvamento e carregamento do progresso em arquivo binário.
- Validação da versão, formato e consistência dos dados salvos.
- Sorteio de poções, equipamentos, armas comuns e armas lendárias.

## O que **não** foi alterado

Os módulos dos outros integrantes permanecem intactos:

- Personagens e atributos.
- Inimigos e regras de combate.
- Inventário.
- Pilha de efeitos temporários.
- Sistema de desfazer ações.
- Histórico, log e replay.
- Interface gráfica e `main.c`.

A `fila.h` declara apenas `typedef struct Combatente Combatente;`, permitindo a integração com a definição completa de `struct Combatente` presente no módulo de combate.

## Integração futura

- Integrar a fila de iniciativa com a estrutura definitiva de `Combatente`.
- Utilizar os atributos reais de Velocidade e Sorte dos personagens.
- Integrar a quantidade de inimigos de cada fase com o módulo responsável pela criação dos inimigos.
- Conectar os resultados das batalhas ao gerenciamento da campanha.
- Integrar as recompensas ao inventário dos personagens.
- Implementar o desbloqueio de habilidades durante a progressão.
- Expandir o salvamento para preservar personagens, atributos, habilidades, inventários, equipamentos e efeitos temporários.
- Integrar os módulos à interface gráfica desenvolvida com Raylib.
- Realizar testes de integração com os demais módulos.

O intervalo aleatório da iniciativa (D20), a escala do atributo Sorte e as probabilidades das recompensas são provisórios e poderão ser ajustados conforme o balanceamento definido pelo grupo.

## Como compilar os testes isolados

Os testes não precisam de Raylib nem dos módulos dos outros integrantes.

### GCC

Fila de iniciativa:

```bash
gcc -Wall -Wextra -Werror src/estruturas/fila.c testes/teste_fila.c -o teste_fila
```

Gerenciamento de fases:

```bash
gcc -Wall -Wextra -Werror src/campanha/fases.c testes/teste_fases.c -o teste_fases
```

Gerenciamento da campanha:

```bash
gcc -Wall -Wextra -Werror src/campanha/fases.c src/campanha/campanha.c testes/teste_campanha.c -o teste_campanha
```

Salvamento e carregamento:

```bash
gcc -Wall -Wextra -Werror src/campanha/fases.c src/campanha/campanha.c src/savegame/save.c testes/teste_save.c -o teste_save
```

Sistema de recompensas:

```bash
gcc -Wall -Wextra -Werror src/campanha/recompensas.c testes/teste_recompensas.c -o teste_recompensas
```

### MSVC (Windows)

Fila de iniciativa:

```cmd
cl /nologo /W4 /WX /TC src\estruturas\fila.c testes\teste_fila.c /Fe:teste_fila.exe
```

Gerenciamento de fases:

```cmd
cl /nologo /W4 /WX /TC src\campanha\fases.c testes\teste_fases.c /Fe:teste_fases.exe
```

Gerenciamento da campanha:

```cmd
cl /nologo /W4 /WX /TC src\campanha\fases.c src\campanha\campanha.c testes\teste_campanha.c /Fe:teste_campanha.exe
```

Salvamento e carregamento:

```cmd
cl /nologo /W4 /WX /TC src\campanha\fases.c src\campanha\campanha.c src\savegame\save.c testes\teste_save.c /Fe:teste_save.exe
```

Sistema de recompensas:

```cmd
cl /nologo /W4 /WX /TC src\campanha\recompensas.c testes\teste_recompensas.c /Fe:teste_recompensas.exe
```

Após a compilação, execute o programa de teste correspondente.

## Testes unitários

| **Módulo** | **Testes aprovados** |
| --- | ---: |
| Fila de iniciativa | 20/20 |
| Gerenciamento de fases | 15/15 |
| Gerenciamento da campanha | 11/11 |
| Salvamento e carregamento | 15/15 |
| Sistema de recompensas | 15/15 |
| **Total** | **76/76** |

Todos os testes foram executados com MSVC, utilizando `/W4` e `/WX`, sem erros ou warnings.

Além dos testes convencionais, foram verificadas:

- 40.400 combinações determinísticas de recompensas.
- 10.000 sorteios pseudoaleatórios de recompensas.
- 10.000 sorteios pseudoaleatórios de iniciativa.
- Operações com ponteiros nulos.
- Proteção contra estouro de inteiros.
- Arquivos de salvamento inválidos, incompletos e corrompidos.
- Liberação da memória alocada pela fila.

Os comandos para GCC foram disponibilizados para portabilidade, mas ainda não foram executados neste ambiente.

## Arquivos

| **Arquivo** | **Função** |
| --- | --- |
| fila.h/c | Fila encadeada, iniciativa e rotação dos turnos |
| fases.h/c | Progressão das fases e quantidade de inimigos |
| campanha.h/c | Vitórias, derrotas, tentativas e reinicialização |
| save.h/c | Salvamento, carregamento e validação de dados |
| recompensas.h/c | Probabilidades e sorteio de recompensas |
| teste_fila.c | Testes unitários da fila de iniciativa |
| teste_fases.c | Testes unitários das fases |
| teste_campanha.c | Testes unitários da campanha |
| teste_save.c | Testes unitários do salvamento |
| teste_recompensas.c | Testes unitários das recompensas |

## Complexidade algorítmica

| **Operação** | **Complexidade temporal** |
| --- | --- |
| Inicialização da fila | O(1) |
| Inserção ordenada por iniciativa | O(n) |
| Inserção no final da fila | O(1) |
| Remoção do primeiro combatente | O(1) |
| Remoção de combatente específico | O(n) |
| Liberação da fila | O(n) |
| Cálculo da iniciativa | O(1) |
| Sorteio da iniciativa | O(1) esperado |
| Inserção automática por iniciativa | O(n) esperado |
| Gerenciamento das fases | O(1) |
| Gerenciamento da campanha | O(1) |
| Salvamento básico | O(1) |
| Carregamento básico | O(1) |
| Cálculo das probabilidades | O(1) |
| Sorteio de recompensas | O(1) esperado |

Considera-se `n` como a quantidade de combatentes na fila.

O salvamento atual possui tamanho fixo de 32 bytes. Sua complexidade deverá ser reavaliada após a implementação do salvamento completo.

## Status do desenvolvimento

Os cinco módulos estão implementados e validados isoladamente.

A integração com os demais módulos do RPG permanece pendente.
