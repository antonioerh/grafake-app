Rede* criaRede(void) {
    // Aloca memória para o grafo.
    Rede* rede = (Rede*)malloc(sizeof(Rede));

    if (rede == NULL) {
  	    printf("Não foi possível alocar memória!\n");
    }
    else {
        // inicializa o campo de número de vértices do grafo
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

int buscarPessoa(Rede *rede, const char *nome) {
    // percorre a rede inteira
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