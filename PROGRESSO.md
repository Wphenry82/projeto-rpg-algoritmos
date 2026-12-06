# Progresso da finalização

Base `5c9e1dbbacf59bb6d70b8291713eb40974aba819` da `main`. Desenvolvimento em `codex/finalizacao-rpg` no fork de Henry. A revisão integra as mudanças à `main` do repositório do grupo.

- [x] Inspecionar a árvore da base e comparar as branches.
- [x] Reproduzir a compilação limpa de referência e executar o menu.
- [x] Registrar achados e decisões em `docs/AUDITORIA.md`.
- [x] Unificar a definição de combatente e separar as operações da formação da equipe.
- [x] Preservar IDs em clones da pilha e corrigir o nome da poção no log após consumir a última unidade.
- [x] Ignorar e retirar da árvore remota objetos e executáveis de compilação.
- [x] Centralizar campanha, geração de inimigos, rotação de turno e progressão na sessão de jogo.
- [x] Testar estruturas, classes, equipamento, combate e as quatro transições de fase.
- [x] Desfazer ações aliadas por alterações e marcar os registros correspondentes.
- [ ] Navegar pelo histórico e replay na interface.
- [ ] Persistir o estado da equipe e do inventário entre batalhas.
- [ ] Construir e executar a interface Raylib.
- [ ] Validar a campanha, atualizar o README, capturar telas e preparar a entrega.

A compilação forçada dos 16 módulos passou com as flags rigorosas. O menu responde ao fim de arquivo. Esta etapa altera `combatente`, `personagens`, `batalha`, `lista`, `pilha`, `main.c` e o Makefile.

O teste do motor executou 15 casos e todos passaram. Os casos de desfazer incluem ação inimiga posterior, mana, poção, posturas, ressurreição, área e dano de um efeito expirado. A integração de quatro fases usou dano elevado para testar as transições de forma previsível. A campanha com atributos normais será verificada com a interface.

A sessão está em `src/campanha/jogo.*`. O motor ganhou esquiva, progressão de nível, dois pontos por vitória, provisões iniciais e descanso após vitória. Isso mantém as quatro composições originais e dá recursos para jogar a campanha inteira. A próxima etapa publica save completo e replay navegável, seguidos da interface Raylib.
