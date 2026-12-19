TRABALHO 3D - Computação Gráfica

Autor:Aerty Pinto dos Santos

Compilação e execução
  make all : compila, gera o executavel
  make clean : remove os arquivos compilados
  ./trabalhocg : inicia o jogo

Controles 
    w e s : Para frente e para trás
    a e d : gira para esquerda, direita
    mouse : move a mira com limite de 30 graus em cada direção (cone de 60 graus)
    botão esquerdo mouse : dispara
    botão direito: gira a camera em torno do jogador
    tecla 1 : camera no olho do jogador
    tecla 2 : camera no cano da arma
    tecla 3 : camera em terceira pessoa
    +/-: zoom
    N : modo noturno/dia
    P : pausa barris
    R : reinicia 
    T : desativa/ativa o tiro dos inimigos
    I : 50% ou 100% de chance de aparecer inimigos

Mecanica do Jogo 
    Barris aparecem em posições aleatorias horizontalmente no topo e rolam 
    para baixo, passando pela area onde o jogador fica, cada barril tem uma quantidade de 
    vida estipulada no arquivo configurações.xml que pode ser alterada, conforme desejar o jogador 

    Quando o inimigo é atingido ele morre e o barril continua seu caminho, caso o
    barril perca todas as suas vidas o inimigo em cima tambem morre. Caso o jogador
    colidir com barril ou tomar um tiro do inimigo, ele morre.
    Com o jogador morto é apresentado, o resultado e o progresso em uma mensagem na tela, na
    parte superior direita da tela.

Iluminação e textura
    O jogo possui o modo diurno e noturno (luz pontual), que podem ser ativados pela tecla N, no modo noturno , 
    a iluminação da arena é desligada e uma lanterna posicionada na arma (luz spot) é ligada, conforme a 
    direção da arma. Os personagens, os barris,as armas e o chão utilizam textura.

    Os personagens(jogador e inimigo) utilizam uma bazuca apoiada no ombro, que é movimentada pelo mouse, seus
    disparos saem pela ponta do cano, seguindo sua orientação horizontal e vertical

Minimapa
    O minimapa esta localizado no canto inferior direito
    Verde Jogador
    Vermelho inimigo
    Azul barril

Bonus
    Visão do inimigo
    Modelos avançados jogador, barril, arma sao modelos .obj
    animacoes andando,parado, morrendo,girando e dançando

Configuração 
    É possivel esta alterando algumas configurações do jogo em configuracoes.xml
    Arena: largura e altura
    Jogador: tamanho,velocidade, sensibilidade da mira
    Inimigo: tamanho, frequencia do tiro, velocidade e velocidade dos tiros
    Barril: altura, largura, velocidade, quantidade de vida


