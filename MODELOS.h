#ifndef MODELOS_H

#define MODELOS_H
#define MAX_NOME 30 // tamanho máximo de um nome
#define MAX_PESSOAS 100 // quantidade máxima de pessoas na rede

// nó da lista de vizinhos
typedef struct No {
    int indice; // posição do vizinho no vetor pessoas          
    struct No *prox; // próximo nó da lista
} No;

typedef struct {
    char nome[MAX_NOME]; // nome da pessoa     
    int  dia; // dia em que recebeu a notícia (-1 = não recebeu)         
    int  pai; // quem passou a notícia para ela (-1 = ninguém)         
    int  bloqueado; // 1 = bloqueada pela checagem de fatos, 0 = não    
    No  *vizinhos; // lista de conexões da pessoa      
} Pessoa;

// rede de contatos
typedef struct {
    Pessoa pessoas[MAX_PESSOAS]; // vetor com todas as pessoas
    int total; // quantidade de pessoas inseridas
} Rede;

// fila usada na BFS
typedef struct {
    int itens[MAX_PESSOAS]; // índices das pessoas na fila
    int inicio; // posição de quem sai primeiro
    int fim; // posição onde entra o próximo
} Fila;

#endif