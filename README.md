# 2048 - SSC0140 - Sistemas Operacionais

Esse é jogo para o trabalho pratico de sistemas operacionais que tem como regra implementar conceitos da aula.

Conceitos implementados: threads e semaforos.
- Threads foi usado no movimento, para mover cada linha em pararelo.
- Semaforo foi usado dentro da função de movimento na parte de somar os pontos, para evitar condição de corrida.

## Como jogar ?

### Objetivo:
O objetivo é juntar peças de valores iguais de forma a dobrar seu valor, até chegar em 2048.

### Comandos:
É um jogo de terminal, o jogador deve digitar uma letra e em seguida dar enter para confirmar.


- W: move as peças para cima. 
- S: move as peças para baixo.
- A: move as peças para a esquerda.
- D: move as peças para a direita.

- Z: desfaz a ultima jogada.

- Q: sai do jogo.

## Como compilar?

Na pasta com o arquivo main.cpp rode o comando no terminal:
```
g++ -std=c++20 -pthread main.cpp -o 2048
```
Após rodar deve aparecer um arquivo chamdo 2048

Para rodar use o comando:

```
./2048
```
