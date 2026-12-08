# Modelo de relatório — P3 Investigativa

**Identificação:** nome, turma, data e SO/distribuição. Não registre senhas ou informações confidenciais.

## Ambiente experimental

- Computador/VM e distribuição (`cat /etc/os-release`, sem expor dados pessoais)
- Quantidade de CPUs lógicas (`nproc`), memória disponível (`free -h`, opcional)
- Compilador (`gcc --version | head -1`)
- Ferramentas ausentes ou adaptações necessárias

## Para CADA uma das cinco missões

### A. Hipótese anterior aos testes

Uma previsão objetiva que possa ser confrontada com dados. Ex.: "Se eu alterar X mantendo Y fixo, espero observar Z, porque...".

### B. Protocolo reprodutível

Liste os **comandos completos**, parâmetros, o que foi mantido constante e o que variou. Indique quantas repetições fez. Capture somente trechos relevantes das saídas.

### C. Observações

Organize resultados em uma pequena tabela. Registre inclusive saídas surpreendentes, execuções malsucedidas e erros de compilação, se ocorrerem.

### D. Interpretação e limitações

Explique o mecanismo que pode causar o comportamento. Separe o que foi **observado**, o que é **inferência** e o que permanece **incerto**. Uma única execução não prova ausência de erro concorrente.

### E. Teste adicional (obrigatório)

Crie **uma variação não idêntica à sugerida** para colocar sua explicação à prova. Apresente hipótese, comando, observação e conclusão. Modificações nos códigos são bem-vindas, mas não são obrigatórias quando um experimento de parâmetros for suficiente.

### F. Respostas às perguntas do incidente

Responda com argumentos ligados às evidências. Evite transcrever definições dos materiais sem relacioná-las ao seu experimento.

## Síntese final (meia página)

Escolha **um resultado que contrariou sua expectativa**. Explique como sua hipótese mudou. Se nenhum resultado surpreendeu, explique qual seria a observação que refutaria sua hipótese favorita.

## Referências / ajuda utilizada

Liste fontes externas, ferramentas de IA consultadas e o que efetivamente utilizou.

## Critérios (100 pontos)

Cada missão vale 20: hipótese e planejamento (4), execução/evidências (4), interpretação técnica (8), investigação adicional (4). A clareza e a reprodutibilidade serão consideradas nesses critérios.
