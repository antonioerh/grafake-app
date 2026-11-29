// função que cria a rede
Rede* criaRede(void) {
    // aloca memória para a rede
    Rede* rede = (Rede*)malloc(sizeof(Rede));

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