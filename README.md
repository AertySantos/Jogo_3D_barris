# TRABALHO 3D - Computação Gráfica

**Autor:** Aerty Pinto dos Santos

<p align="center">
  <img src="img/modo_diurno.png" alt="Modo diurno" width="32%">
  <img src="img/jogador_morto.png" alt="Jogador morto" width="32%">
  <img src="img/modo_noturno.png" alt="Modo noturno" width="32%">
</p>

## Compilação e execução

- `make all` : compila, gera o executável
- `make clean` : remove os arquivos compilados
- `./trabalhocg` : inicia o jogo

## Controles

- **W e S** : para frente e para trás
- **A e D** : gira para esquerda, direita
- **Mouse** : move a mira com limite de 30 graus em cada direção (cone de 60 graus)
- **Botão esquerdo do mouse** : dispara
- **Botão direito** : gira a câmera em torno do jogador
- **Tecla 1** : câmera no olho do jogador
- **Tecla 2** : câmera no cano da arma
- **Tecla 3** : câmera em terceira pessoa
- **+/-** : zoom
- **N** : modo noturno/dia
- **P** : pausa barris
- **R** : reinicia
- **T** : desativa/ativa o tiro dos inimigos
- **I** : 50% ou 100% de chance de aparecer inimigos

## Mecânica do Jogo

Barris aparecem em posições aleatórias horizontalmente no topo e rolam para baixo, passando pela área onde o jogador fica. Cada barril tem uma quantidade de vida estipulada no arquivo `configuracoes.xml`, que pode ser alterada conforme desejar o jogador.

Quando o inimigo é atingido ele morre e o barril continua seu caminho; caso o barril perca todas as suas vidas, o inimigo em cima também morre. Caso o jogador colida com um barril ou tome um tiro do inimigo, ele morre.
Com o jogador morto, o resultado e o progresso são apresentados em uma mensagem na parte superior direita da tela.

## Iluminação e textura

O jogo possui o modo diurno e noturno (luz pontual), que podem ser alternados pela tecla N. No modo noturno, a iluminação da arena é desligada e uma lanterna posicionada na arma (luz spot) é ligada, conforme a direção da arma. Os personagens, os barris, as armas e o chão utilizam textura.

Os personagens (jogador e inimigo) utilizam uma bazuca apoiada no ombro, que é movimentada pelo mouse; seus disparos saem pela ponta do cano, seguindo sua orientação horizontal e vertical.

## Minimapa

O minimapa está localizado no canto inferior direito:

- 🟩 Verde: jogador
- 🟥 Vermelho: inimigo
- 🟦 Azul: barril

## Bônus

- Visão do inimigo
- Modelos avançados: jogador, barril e arma são modelos `.obj`
- Animações: andando, parado, morrendo, girando e dançando

## Configuração

É possível alterar algumas configurações do jogo em `configuracoes.xml`:

- **Arena:** largura e altura
- **Jogador:** tamanho, velocidade, sensibilidade da mira
- **Inimigo:** tamanho, frequência do tiro, velocidade e velocidade dos tiros
- **Barril:** altura, largura, velocidade, quantidade de vida
