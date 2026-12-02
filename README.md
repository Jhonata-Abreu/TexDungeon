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
* **Movimentação (W/A/S/D):** Navegação por comandos textuais com validação rigorosa de limites e colisão com paredes. 
* **Garantia de Caminho:** Validação do mapa inicial para assegurar a existência de ao menos um caminho válido até a saída. 
* **Sistema de Inventário e Pontuação:** Coleta de itens, contagem de turnos e sistema de pontos acumulados durante a partida. 
* **Histórico e Ranking:** Registro dos resultados das partidas e consulta ao ranking dos melhores exploradores.
## 🛠️ Tecnologias e Pré-requisitos 
* **Linguagem:** C (Padrão C11 ou C17)
* **Compilador:** GCC ou Clang (sem extensões de IDE)
* **Interface:** Exclusivamente textual via terminal 
## ⚙️ Compilação e Execução 
### Compilação 
Execute o comando abaixo na pasta raiz do projeto:

```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c interface.c entidades.c arquivo.c -o app.exe
```

Execute com `./app.exe` no terminal do Windows.

### Arquivos de dados

- `saves.txt` guarda uma partida em andamento. A primeira linha contém dez inteiros com posição, pontuação, posição do personagem, turnos, vida, poções, sala e último índice do inventário. Depois dele, cada linha guarda a sala, a linha e a coluna de uma entidade já usada, com índices a partir de zero. O valor `-1` encerra a lista. Saves antigos de dez campos podem ser carregados com as entidades do mapa reiniciadas.
- `historico.txt` guarda uma linha por vitória ou derrota, com cinco inteiros na ordem resultado (1 para vitória, 0 para derrota), pontos, turnos, itens e estrelas. A opção 3 exibe os 10 maiores totais de pontos do arquivo, do maior para o menor, com um valor por linha.
