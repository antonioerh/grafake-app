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
	    for (int i = 0; i < MAX_PESSOAS; i++ ) { 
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
    for (int i = 0; i < rede->total; i++ ) {
        if (strcmp(rede->pessoas[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}