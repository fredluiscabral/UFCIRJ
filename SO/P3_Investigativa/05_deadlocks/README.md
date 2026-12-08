# Missão 5 — O elevador que nunca chega

**Incidente:** duas equipes dependem de duas chaves. Em certas condições, nenhuma consegue terminar. O administrador afirma que basta ter recursos disponíveis para conceder qualquer pedido.

## Rode: duas chaves

```bash
make
./01_duas_chaves ordem

timeout 3s ./01_duas_chaves risco
echo "codigo de saida=$?"
```

**Nunca execute o modo `risco` sem `timeout`.** O objetivo é provocar um deadlock controlado. O código de saída `124` é o encerramento provocado pelo `timeout`, não um diagnóstico automático de deadlock. Use as mensagens e o código-fonte para explicar a espera circular.

## Rode: pedidos de recursos

```bash
./02_banqueiro 0 2
./02_banqueiro 1 1
./02_banqueiro 2 1
```

O simulador informa alocação atual, demanda máxima e recursos disponíveis. Para cada pedido, simula a concessão e tenta encontrar uma ordem na qual todos os processos consigam terminar.

## Investigação

1. No incidente das chaves, reconstrua uma **linha do tempo** das duas threads. Por que cada uma fica bloqueada?
2. Quais condições clássicas de deadlock estão presentes no modo `risco`? Qual delas a estratégia `ordem` elimina?
3. Um programa sem saída durante 3 segundos estaria necessariamente em deadlock? Que evidências adicionais você precisa?
4. Por que dois pedidos que cabem nos recursos disponíveis podem receber decisões diferentes?
5. Projete e teste uma estratégia alternativa para reduzir o risco de bloqueio (sem simplesmente remover a necessidade das duas chaves).

**Nota:** um estado *inseguro* no algoritmo do banqueiro não é a afirmação de que o sistema está, necessariamente, em deadlock naquele instante.
