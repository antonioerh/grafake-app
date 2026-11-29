Rede* criaGrafo(void) {
    // Aloca memória para o grafo.
    Rede* grafo = (Rede*)malloc(sizeof(Rede));

    if (grafo == NULL) {
  	    printf("\nNão foi possível alocar memória!");
    }
    else {
        // Inicializa o campo de número de vértices do grafo.
        grafo->total = 0;

        // Inicializa todos os vértices com NULL.
	    for (int i = 0; i < MAX_PESSOAS; i++ ) { 
	        grafo->pessoas[i].vizinhos = NULL; 
	        grafo->pessoas[i].dia = -1;
            grafo->pessoas[i].pai = -1;
            grafo->pessoas[i].recebeu = 0;
            grafo->pessoas[i].bloqueado = 0;
	    }
    }

    return grafo;
}
