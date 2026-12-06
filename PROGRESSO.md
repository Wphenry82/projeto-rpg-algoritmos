# Progresso da finalização

Base `5c9e1dbbacf59bb6d70b8291713eb40974aba819` da `main`. Desenvolvimento em `codex/finalizacao-rpg` no fork de Henry. A revisão integra as mudanças à `main` do repositório do grupo.

- [x] Inspecionar a árvore da base e comparar as branches.
- [x] Reproduzir a compilação limpa de referência e executar o menu.
- [x] Registrar achados e decisões em `docs/AUDITORIA.md`.
- [x] Unificar a definição de combatente e separar as operações da formação da equipe.
- [x] Preservar IDs em clones da pilha e corrigir o nome da poção no log após consumir a última unidade.
- [x] Ignorar e retirar da árvore remota objetos e executáveis de compilação.
- [ ] Consolidar combatentes, campanha e regras de turno.
- [ ] Testar as estruturas e as transições de combate.
- [ ] Integrar desfazer e histórico navegável.
- [ ] Persistir o estado da equipe e do inventário entre batalhas.
- [ ] Construir e executar a interface Raylib.
- [ ] Validar a campanha, atualizar o README, capturar telas e preparar a entrega.

A compilação forçada dos 16 módulos passou com as flags rigorosas. O menu responde ao fim de arquivo. Esta etapa altera `combatente`, `personagens`, `batalha`, `lista`, `pilha`, `main.c` e o Makefile.

A próxima etapa é separar a sessão da campanha da interface, incluindo geração de inimigos e turnos. Os testes de turnos e estruturas são a referência para o desfazer. As telas dependem da sessão de campanha e das APIs de ação, histórico e save.
