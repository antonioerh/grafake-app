#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MODELOS.h"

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
    // verifica se as pessoas passadas na função são inválidas ou uma igual a outra
    if (a < 0 || a >= rede->total || b < 0 || b >= rede->total || a == b) {
        // retorna 0 que significa falso, ou seja, não foi possível conectar
        return 0;
    }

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

// função que simula a fake news se espalhando a partir da origem, preenche dia e pai de cada pessoa e retorna o maior dia, ou seja, em quantos dias a notícia parou de se espalhar
// a função retorna -1 se a origem for inválida
int propagarNoticia(Rede *rede, int origem) {
    // verifica se a origem é inválida
    if (origem < 0 || origem >= rede->total) {
        return -1;
    }

    // limpa os resultados de simulações anteriores, para que cada chamada comece do zero
    for (int i = 0; i < rede->total; i++) {
        // define o dia de todas as pessoas com um que não existe, para representar "ainda não recebeu"
        rede->pessoas[i].dia = -1;
        // define o pai de todas as pessoas com um que não existe, para representar "ainda não tem pai"
        rede->pessoas[i].pai = -1;

    }

    // cria uma fila
    Fila fila;
    // inicializa a fila
    inicializarFila(&fila);
    // marca o dia como 0 para a pessoa que é a origem da notícia
    rede->pessoas[origem].dia = 0;
    // adiciona essa pessoa na fila
    enfileirarFila(&fila, origem);
    // determina o maior dia como 0, pois a notícia ainda não se espalhou
    int maiorDia = 0;

    // roda um loop que só acaba quando a fila estiver vazia
    while (!filaVazia(&fila)) {
        // tira a primeira pessoa da fila e a guarda em uma variável
        int u = desenfileirarFila(&fila);

        // cria um ponteiro que aponta para a lista de vizinhos dessa pessoa
        No *atual = rede->pessoas[u].vizinhos;

        // roda um loop até percorrer por todos os vizinhos da pessoa
        while (atual != NULL) {
            // guarda em uma variável o índice do vizinho atual
            int v = atual->indice;

            // verifica se o vizinho não recebeu a notícia e não está bloqueado de receber a notícia
            if (rede->pessoas[v].dia == -1 && !rede->pessoas[v].bloqueado) {
                // declara que o dia do vizinho é o dia da pessoa que passou a notícia + um dia
                rede->pessoas[v].dia = rede->pessoas[u].dia + 1;
                // declara o pai do vizinho como a pessoa que passou a notícia para ela
                rede->pessoas[v].pai = u;

                // verifica se o dia do vizinho é maior do que a variável maiorDia
                if (rede->pessoas[v].dia > maiorDia) {
                    // declara a variável maiorDia como o dia do vizinho atual
                    maiorDia = rede->pessoas[v].dia;
                }

                // coloca o vizinho na fila para repassar a notícia nos próximos dias
                enfileirarFila(&fila, v);
            }
            // aponta para o próximo vizinho da pessoa
            atual = atual->prox;
        }
    }
    // retorna o valor da variável maiorDia
    return maiorDia;
}

// função que imprime quem recebeu a notícia em cada dia e se a rede inteira foi atingida ou quantos ficaram de fora
void imprimirDias(Rede *rede, int maiorDia) {
    // verifica se a origem é inválida, porque se for, não há simulação para mostrar
    if (maiorDia == -1) {
        printf("A pessoa da origem não existe.\n");
        return;
    }

    // percorre todos os dias em que a notícia se espalhou
    for (int dia = 0; dia <= maiorDia; dia++) {
        // imprime o dia atual
        printf("Dia %d: ", dia);

        // cria uma variável que vai guardar a quantidade de pessoas que receberam a notícia no dia atual, para saber quem é o penúltimo e o último do dia
        int quantidadePessoas = 0;
        // percorre todas as posições ocupadas da rede
        for (int i = 0; i < rede->total; i++) {
            // verifica se o dia da pessoa atual é igual ao dia atual
            if (rede->pessoas[i].dia == dia) {
                // incrementa um na variável quantidadePessoas
                quantidadePessoas++;
            }
        }

        // cria uma variável que vai guardar quantas pessoas do dia atual já foram impressas, para saber quem é o penúltimo e o último do dia
        int impressas = 0;

        // percorre todas as posições ocupadas da rede
        for (int i = 0; i < rede->total; i++) {
            // verifica se o dia da pessoa atual é igual ao dia atual
            if (rede->pessoas[i].dia == dia) {
                // verifica se existe só uma pessoa no dia atual
                if (quantidadePessoas == 1) {
                    printf("%s.", rede->pessoas[i].nome);
                }
                // verifica se é a última pessoa do dia
                else if (impressas == quantidadePessoas - 1) {
                    printf("e %s.", rede->pessoas[i].nome);
                }
                // verifica se é a penúltima pessoa do dia
                else if (impressas == quantidadePessoas - 2) {
                    printf("%s ", rede->pessoas[i].nome);
                }
                // verifica se a pessoa não é a única, penúltima ou última do dia
                else {
                    printf("%s, ", rede->pessoas[i].nome);
                }
                // incrementa um na variável impressas
                impressas++;
            }
        }
        // quebra de linha depois que imprimir tudo do dia atual
        printf("\n");
    }

    // cria uma variável que vai guardar a quantidade de pessoas que não receberam a notícia
    int naoRecebeu = 0;

    // percorre todas as posições ocupadas da rede
    for (int i = 0; i < rede->total; i++) {
        // verifica se a pessoa atual não recebeu a notícia
        if (rede->pessoas[i].dia == -1) {
            // incrementa em um a variável naoRecebeu
            naoRecebeu++;
        }
    }

    // verifica se todo mundo recebeu a notícia
    if (naoRecebeu == 0 && maiorDia > 0) {
        printf("\nRede inteira atingida em %d dias.\n", maiorDia);    
    }
    // verifica se alguém não recebeu a notícia
    else {
        printf("\nA notícia se espalhou por %d dias.\n%d pessoa(s) não recebeu(ram) a notícia.\n", maiorDia, naoRecebeu);  
    }
}

// função que retorna a quantidade de pessoas que foram alcançadas pela notícia
int contarAlcancados(Rede *rede) {
    // cria uma variável que vai guardar a quantidade de pessoas alcançadas pela notícia
    int alcancados = 0;

    // percorre todas as posições ocupadas na rede
    for (int i = 0; i < rede->total; i++) {
        // verifica se a pessoa atual recebeu a notícia
        if (rede->pessoas[i].dia != -1) {
            // incrementa em um a variável alcancados
            alcancados++;
        }
    }

    // retorna o valor da variável alcancados
    return alcancados;
}

// função que compara a propagação da notícia sem bloqueio e com uma pessoa bloqueada pela checagem de fatos
void checarFatos(Rede *rede, int origem, int bloqueada) {
    // verifica se os dados passados para a função são inválidos
    if (origem < 0 || origem >= rede->total || bloqueada < 0 || bloqueada >= rede->total || origem == bloqueada) {
        printf("Dados inválidos\n");
        return;
    }

    // guarda a quantidade de dias que a notícia se espalhou antes de fazer a checagem dos fatos
    int diasAntes = propagarNoticia(rede, origem);
    // guarda a quantidade de pessoas alcançadas antes de fazer a checagem dos fatos
    int alcancadosAntes = contarAlcancados(rede);

    // bloqueia a pessoa escolhida pela checagem de fatos, assim ela não recebe nem repassa a notícia
    rede->pessoas[bloqueada].bloqueado = 1;

    // guarda a quantidade de dias que a notícia se espalhou depois de fazer a checagem dos fatos
    int diasDepois = propagarNoticia(rede, origem);
    // guarda a quantidade de pessoas alcançadas depois de fazer a checagem dos fatos
    int alcancadosDepois = contarAlcancados(rede);

    // imprime a quantidade de dias que a notícia se espalhou e a quantidade de pessoas alcançadas antes da checagem dos fatos
    printf("Sem checagem: %d dia(s), %d pessoa(s) alcançada(s).\n", diasAntes, alcancadosAntes);
    // imprime a pessoa bloqueada, a quantidade de dias que a notícia se espalhou e a quantidade de pessoas alcançadas pela notícia depois da checagem dos fatos
    printf("Bloqueando %s: %d dia(s), %d pessoa(s) alcançada(s).\n", rede->pessoas[bloqueada].nome, diasDepois, alcancadosDepois);
    // imprime a quantidade de pessoas protegidas depois de fazer a checagem dos fatos
    printf("Pessoas protegidas: %d\n", alcancadosAntes - alcancadosDepois);

    // desbloqueia a pessoa bloqueada para deixar a rede da mesma forma antes da checagem
    rede->pessoas[bloqueada].bloqueado = 0;
}

// função que retorna a pessoa mais provável de ser a origem da notícia
int pacienteZero(Rede *rede, int infectados[], int quantidade) {
    // verifica se a lista de pessoas infectadas está vazia
    if (quantidade <= 0) {
        // retorna um candidato que não existe, para representar nulo
        return -1;
    }

    // declara o melhor candidato por um que não existe, para representar nulo
    int melhor = -1;
    // declara a menor distância por uma que não existe, para representar nulo
    int menorDistancia = -1;

    // percorre pela lista de pessoas supostamente infectadas
    for (int i = 0; i < quantidade; i++) {
        // pega o índice da pessoa supostamente infectada na posição i, que será testada como possível origem da notícia
        int candidato = infectados[i];

        // verifica se o candidato é inválido
        if (candidato < 0 || candidato >= rede->total) {
            // retorna um candidato que não existe, para representar nulo
            return -1;
        }

        // propaga a notícia partindo do candidato atual
        propagarNoticia(rede, candidato);

        // declara a variável que guarda o maior dia entre os infectados a partir do candidato atual, começando em 0 porque o próprio candidato tem dia 0
        int maiorDistancia = 0;
        // supõe que foi possível alcançar todos
        int alcancouTodos = 1;

        // percorre pela lista de pessoas supostamente infectadas
        for (int j = 0; j < quantidade; j++) {
            // guarda o campo dia da pessoa em uma variável
            int dia = rede->pessoas[infectados[j]].dia;

            // verifica se a pessoa não recebeu a notícia
            if (dia == -1) {
                // marca que a notícia não alcançou todos
                alcancouTodos = 0;
                // interrompe o loop pelas pessoas supostamente infectadas, pois o candidato atual não serve mais, porque a notícia não chegou em todos os infectados a partir dele
                break;
            }

            // verifica se o dia da pessoa atual é maior do que o já registrado na variável maiorDistancia
            if (dia > maiorDistancia) {
                // marca maiorDistancia com o valor do campo dia da pessoa atual
                maiorDistancia = dia;
            }
        }

        // verifica se o candidato atual alcançou todos a partir dele e se o melhor candidato ainda não existe ou se é mais rápido que o melhor candidato até agora
        if (alcancouTodos && (melhor == -1 || maiorDistancia < menorDistancia)) {
            // marca como melhor candidato o candidato atual
            melhor = candidato;
            // marca a menor distância com o valor da maior distância
            menorDistancia = maiorDistancia;
        }
    }
    // retorna o valor do melhor candidato
    return melhor;
}

// função que visita e imprime todas as pessoas da mesma bolha a partir de uma pessoa
void dfs(Rede *rede, int pessoa, int visitado[]) {
    // marca a pessoa como visitada antes de olhar os vizinhos, para que nenhum deles visite ela de novo
    visitado[pessoa] = 1;
    // imprime o nome da pessoa visitada
    printf("%s ", rede->pessoas[pessoa].nome);

    // cria um ponteiro que aponta para a lista de vizinhos da pessoa
    No *atual = rede->pessoas[pessoa].vizinhos;

    // roda um loop por todos os vizinhos da pessoa
    while (atual != NULL) {
        // cria uma variável que guarda o índice do vizinho atual
        int v = atual->indice;

        // verifica se o vizinho não foi visitado
        if (!visitado[v]) {
            // visita o resto da bolha a partir do vizinho por meio de uma recursão
            dfs(rede, v, visitado);
        }

        // aponta para o próximo vizinho da pessoa
        atual = atual->prox;
    }
}

// função que imprime cada bolha e devolve quantas bolhas existem
int imprimirBolhas(Rede *rede) {
    // cria vetor que marca quem já foi visitado
    int visitado[MAX_PESSOAS];

    // percorre todas as pessoas da rede
    for (int i = 0; i < rede->total; i++) {
        // marca cada pessoa como não visitado
        visitado[i] = 0;
    }

    // declara uma variável que vai guardar a quantidade de bolhas na rede
    int bolhas = 0;

    // percorre todas as pessoas da rede
    for (int i = 0; i < rede->total; i++) {
        // verifica se a pessoa atual não foi visitada
        if (!visitado[i]) {
            // incrementa em um a variável bolhas
            bolhas++;
            // imprime o valor da bolha atual
            printf("Bolha %d: ", bolhas);
            // visita e imprime todas as pessoas da bolha a partir da pessoa atual, marcando elas para não serem contadas de novo
            dfs(rede, i, visitado);
            // quebra de linha para começar a próxima bolha
            printf("\n");
        }
    }

    // retorna o número de bolhas na rede
    return bolhas;
}

// função que libera a memória da rede, junto com as listas de vizinhos
void liberarRede(Rede *rede) {
    // verifica se a rede não existe
    if (rede == NULL) {
        // sai da função sem fazer nada
        return;
    }

    // percorre todas as pessoas da rede
    for (int i = 0; i < rede->total; i++) {
        // cria um ponteiro que aponta para os vizinhos da pessoa atual
        No *atual = rede->pessoas[i].vizinhos;

        // roda um loop que percorre todos os vizinhos da pessoa atual
        while (atual != NULL) {
            // guarda o próximo vizinho em uma variável auxiliar antes de liberar a memória do atual, porque senão se perderia a informação do próximo
            No *proximo = atual->prox;
            // libera a memória do vizinho atual
            free(atual);
            // aponta o ponteiro principal para o próximo nó da lista, que foi guardado antes do free
            atual = proximo;
        }
    }
    // libera a memória da rede por último, porque as listas dependem dela
    free(rede);
}

// função que retorna o índice da pessoa passada na função, inserindo ela na rede se ainda não existir
int obterPessoa(Rede *rede, const char *nome) {
    // procura a pessoa na rede e guarda o índice dela
    int indice = buscarPessoa(rede, nome);

    // verifica se a pessoa não foi encontrada na rede
    if (indice == -1) {
        // insere a pessoa na rede e guarda o índice dela
        indice = inserirPessoa(rede, nome);
    }

    // retorna o índice da pessoa
    return indice;
}