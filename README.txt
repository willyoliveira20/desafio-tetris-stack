Desafio Tetris Stack

Aluno: Willyamen Oliveira de Souza Menezes  
Disciplina: Estrutura de Dados  
Semestre/Ano: 2025.3  


Descrição do Projeto

Este projeto implementa uma simulação do gerenciamento das peças do jogo Tetris usando estruturas de dados em C, com foco em filas circulares e pilhas.  
O sistema permite controlar a fila das próximas peças, a pilha de peças reservadas e a troca dinâmica entre elas, simulando a lógica do Tetris Stack.


Funcionalidades

Nível Novato  
- Fila circular para o controle das peças disponíveis.  
- Inserção e remoção de peças de forma circular, mantendo sequência fixa.  
- Exibição clara do estado da fila.

Nível Intermediário  
- Pilha para reserva de peças, com operações de empilhar e desempilhar.  
- Comandos para mover peças entre fila e pilha (reservar, usar).  
- Exibição do estado da pilha.

Nível Avançado  
- Troca entre a frente da fila e o topo da pilha para maior estratégia no jogo.  
- Validação de operações com mensagens informativas.  
- Sistema modular e comentado para fácil manutenção.

Como Compilar e Executar

1. Salve o código no arquivo `tetris_stack.c`.  
2. Compile usando o compilador C:  
gcc tetris_stack.c -o tetris_stack

3. Execute o programa no terminal:  
./tetris_stack

4. Use o menu de opções para interagir com o jogo.


Tecnologias e Conceitos Aplicados

- Linguagem C padrão  
- Estrutura de dados fila circular (vetor fixo circular)  
- Estrutura de dados pilha (lista encadeada)  
- Manipulação dinâmica de memória (malloc/free)  
- Modularização em funções específicas  
- Uso de structs com identificadores e tipos  


Exemplo de Uso

--- Jogo Tetris Stack ---
1 - Exibir fila de pecas
2 - Exibir pilha de reserva
3 - Jogar uma peca (remover da fila)
4 - Inserir nova peca na fila
5 - Reservar peca (mover da fila para pilha)
6 - Usar peca da pilha (remover do topo da pilha)
7 - Trocar pecas (topo da pilha <-> frente da fila)
0 - Sair
Escolha: 1
Fila atual: [I1] [T2] [O3] [L4] [J5]