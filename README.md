# TexDungeon
# 🏰 Simulador de Exploração em Masmorra - Grupo 4 
Trabalho Final da disciplina de Programação Estruturada em C (2026.2). 
## 👥 Integrantes 
* Jhonata Sousa
* Maria Fernanda
* João Pedro
* Raimundo Nonato 
## 📋 Descrição do Projeto 
O projeto consiste em um jogo de exploração em grade (masmorra) em modo textual. 
O jogador navega pelo mapa combatendo obstáculos, coletando itens e acumulando pontos até alcançar a saída da masmorra. 
### Funcionalidades e Regras do Jogo 
* **Mapa em Matriz:** Representação da masmorra contendo paredes, caminhos livres, posição do jogador, itens, obstáculos e a saída. 
* **Menu (M), (ESC) para sair e (F) para poções.
* **Movimentação (W/A/S/D):** Navegação por comandos textuais com validação rigorosa de limites e colisão com paredes. 
* **Garantia de Caminho:** Validação do mapa inicial para assegurar a existência de ao menos um caminho válido até a saída. 
* **Sistema de Inventário e Pontuação:** Coleta de itens, contagem de turnos e sistema de pontos acumulados durante a partida. 
* **Histórico e Ranking:** Registro dos resultados das partidas e consulta ao ranking dos melhores exploradores.
* **Objetivo: Chegar ao final da masmorra com vida.

## 🛠️ Tecnologias e Pré-requisitos 
* **Linguagem:** C (Padrão C11 ou C17)
* **Compilador:** GCC ou Clang (sem extensões de IDE)
* **Interface:** Exclusivamente textual via terminal 
## ⚙️ Compilação e Execução 
### Compilação 
Execute o comando abaixo na pasta raiz do projeto: 
Comando 1: cc -std=c11 -Wall -Wextra -pedantic main.c interface.c entidades.c -o app.exe

Comando 2: ./app.exe