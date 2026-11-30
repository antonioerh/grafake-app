// função que cria a rede
Rede* criaRede(void) {
    // aloca memória para a rede
    Rede* rede = (Rede*)malloc(sizeof(Rede));

    // verifica se foi possível alocar memória para a nova rede
    if (rede == NULL) {
  	    printf("Não foi possível alocar memória!\n");
    }
    else {
        // inicializa o campo de número de vértices da rede
        rede->total = 0;

        // inicializa todas as pessoas no estado inicial
	    for (int i = 0; i < MAX_PESSOAS; i++) { 
	        rede->pessoas[i].vizinhos = NULL; 
	        rede->pessoas[i].dia = -1;
            rede->pessoas[i].pai = -1;
            rede->pessoas[i].recebeu = 0;
            rede->pessoas[i].bloqueado = 0;
	    }
    }

    return rede;
}

// função que procura a pessoa pelo nome e retorna a posição em que foi encontrada
int buscarPessoa(Rede *rede, const char *nome) {
    // percorre todas as posições ocupadas da rede
    for (int i = 0; i < rede->total; i++) {
        // verifica se o nome da pessoa do índice atual é igual ao nome passado no parâmetro da função
        if (strcmp(rede->pessoas[i].nome, nome) == 0) {
            // retorna a posição em que a pessoa foi encontrada na rede
            return i;
        }
    }
    // retorna uma posição que não existe, caso a pessoa não for encontrada na rede
    return -1;
}

// função que insere a pessoa na rede e retorna a posição em que foi inserida
int inserirPessoa(Rede *rede, const char *nome) {
    // verifica se a rede já está cheia
    if (rede->total >= MAX_PESSOAS) {
        printf("A rede já está cheia.\n");
        // retorna uma posição que não existe
        return -1;
    }

    // insere a pessoa na rede na primeira posição livre
    strcpy(rede->pessoas[rede->total].nome, nome);

    // guarda a posição em que a pessoa foi inserida numa variável para não retornar a posição seguinte
    int posicao = rede->total;
    
    // aumenta em um o tamanho da rede
    rede->total++;

    // retorna a posição em que a pessoa foi inserida
    return posicao;
}

// função que faz a conexão nos dois sentidos de duas pessoas e retorna se foi possível conectar ou não
int conectarPessoas(Rede *rede, int a, int b) {
    // aloca memória para o nó que coloca o b nos vizinhos de a
    No* novoA = (No*)malloc(sizeof(No));

    // verifica se foi possível alocar memória para o nó
    if (novoA == NULL) {
        printf("Não foi possível alocar memória.\n");
        // retorna 0 que significa falso, ou seja, não foi possível conectar
        return 0;
    }

    // guarda o valor de b no índice do novo nó
    novoA->indice = b;
    // aponta o prox do nó para os vizinhos da pessoa
    novoA->prox = rede->pessoas[a].vizinhos;
    // a lista de vizinhos de a passa a apontar para o novo nó
    rede->pessoas[a].vizinhos = novoA;

    // aloca memória para o nó que coloca o a nos vizinhos de b
    No* novoB = (No*)malloc(sizeof(No));

    // verifica se foi possível alocar memória para o nó
    if (novoB == NULL) {
        printf("Não foi possível alocar memória.\n");
        // retorna 0 que significa falso, ou seja, não foi possível conectar
        return 0;
    }

    // guarda o valor de a no índice do novo nó
    novoB->indice = a;
    // aponta o prox do nó para os vizinhos da pessoa
    novoB->prox = rede->pessoas[b].vizinhos;
    // a lista de vizinhos de b passa a apontar para o novo nó
    rede->pessoas[b].vizinhos = novoB;

    // retorna verdadeiro, ou seja, foi possível conectar as duas pessoas
    return 1;
}

// função que imprime a rede inteira, com o nome de cada pessoa e os vizinhos de cada um
void imprimirRede(Rede *rede) {
    // percorre todas as posições ocupadas da rede
    for (int i = 0; i < rede->total; i++) {
        // imprime o nome da pessoa do índice atual
        printf("%s: ", rede->pessoas[i].nome);

        // cria uma variável que guarda o número de vizinhos da pessoa do índice atual
        int quantidadeVizinhos = 0;

        // cria um ponteiro que começa no primeiro vizinho da pessoa para percorrer todos os vizinhos de cada pessoa, sem alterar o ínicio da lista
        No* atual = rede->pessoas[i].vizinhos;

        // percorre todos os vizinhos da pessoa
        while (atual != NULL) {
            // incrementa um na variável quantidadeVizinhos
            quantidadeVizinhos++;
            // aponta para o próximo vizinho
            atual = atual->prox;
        }

        // aponta de volta para o primeiro vizinho
        atual = rede->pessoas[i].vizinhos;

        // verifica se a pessoa não tem vizinhos
        if (quantidadeVizinhos == 0) {
            printf("Sem conexões.\n");
        }
        // verifica se a pessoa tem só um vizinho
        else if (quantidadeVizinhos == 1) {
            printf("%s.\n", rede->pessoas[atual->indice].nome);
        }
        // verifica se a pessoa tem mais de um vizinho
        else {
            // percorre a quantidade vizinhos
            for (int j = 0; j < quantidadeVizinhos; j++) {
                // verifica se o índice atual é o último vizinho
                if (j == quantidadeVizinhos - 1) {
                    printf("e %s.\n", rede->pessoas[atual->indice].nome);
                }
                // verifica se o índice atual é o penúltimo vizinho
                else if (j == quantidadeVizinhos - 2) {
                    printf("%s ", rede->pessoas[atual->indice].nome);
                }
                // verifica se o índice atual não é o penúltimo ou último vizinho
                else {
                    printf("%s, ", rede->pessoas[atual->indice].nome);
                } 
                // avança para o próximo vizinho da pessoa
                atual = atual->prox;
            }    
        }
        
    }
}

// função que deixa a fila vazia
void inicializarFila(Fila *fila) {
    // inicializa o início e fim da fila na posição 0
    fila->inicio = 0;
    fila->fim = 0;
}

// função que verifica se a fila está vazia
int filaVazia(Fila *fila) {
    // retorna 1 se estiver ou 0 se não estiver, quando os dois são iguais, não sobrou ninguém na fila
    return fila->inicio == fila->fim;
}

// função que coloca o índice  de uma pessoa no fim da fila
void enfileirarFila(Fila *fila, int pessoa) {
    // grava a pessoa na posição fim, que é sempre a primeira posição livre da fila
    fila->itens[fila->fim] = pessoa;

    // avança o fim para a próxima posição livre, onde o próximo vai entrar
    fila->fim++;
}

// função que tira a primeira pessoa da fila e retorna o índice dela
int desenfileirarFila(Fila *fila) {
    // guarda a primeira pessoa da fila em uma variável
    int pessoa = fila->itens[fila->inicio];

    // avança o início da fila
    fila->inicio++;

    // retorna o índice da antiga primeira pessoa da fila
    return pessoa;
}