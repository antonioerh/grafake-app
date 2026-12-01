#include <stdio.h>
#include "MODELOS.h"
#include "FUNCOES.h"

int main(void) {
    // cria uma rede vazia onde pessoas e suas conexões vão ser guardadas
    Rede *rede = criaRede();

    // verifica se foi possível alocar memória para uma nova rede
    if (rede == NULL) {
        // encerra o programa, pois sem a rede, o programa não funciona
        return 1;
    }

    // cria duas variáveis que guardam a quantidade de pessoas e quantidade de conexões passadas pelo usuário
    int quantidadePessoas, quantidadeConexoes;

    // solicita e lê a entrada da quantidade de pessoas 
    printf("Quantidade de pessoas: ");
    scanf("%d", &quantidadePessoas);

    // solicita e lê a entrada da quantidade de conexões
    printf("Quantidade de conexões: ");
    scanf("%d", &quantidadeConexoes);

    // percorre cada conexão passada pelo usuário
    for (int i = 0; i < quantidadeConexoes; i++) {
        // cria duas variáveis que guardam o nome de cada pessoa da conexão específica
        char nomeA[MAX_NOME], nomeB[MAX_NOME];

        // solicita e lê a entrada do nome da primeira pessoa
        printf("Nome da primeira pessoa: ");
        scanf("%29s", nomeA);

        // solicita e lê a entrada do nome da segunda pessoa
        printf("Nome da segunda pessoa: ");
        scanf("%29s", nomeB);

        // guarda o índice de cada pessoa da conexão, inserindo a pessoa na rede caso ainda não exista nela
        int a = obterPessoa(rede, nomeA);
        int b = obterPessoa(rede, nomeB);

        // conecta as duas pessoas na rede
        conectarPessoas(rede, a, b);
    }

    // cria a variável que guarda o nome da pessoa que começou a notícia
    char nomeOrigem[MAX_NOME];

    // solicita e lê a entrada do nome da pessoa que começou a notícia
    printf("Origem da notícia: ");
    scanf("%29s", nomeOrigem);

    // guarda o índice da pessoa que começou a notícia
    int origem = buscarPessoa(rede, nomeOrigem);

    // espalha a notícia a partir da origem e guarda o maior dia que a notícia se espalhou
    int maiorDia = propagarNoticia(rede, origem);

    // imprime quem recebeu a notícia e em quais dias
    imprimirDias(rede, maiorDia);

    // cria a variável que guarda a opção escolhida no menu
    int opcao;

    // cria o menu que se repete até o usuário escolher sair
    do {
        // mostra as opções do menu
        printf("\n1 - Checagem de fatos\n");
        printf("2 - Paciente zero\n");
        printf("3 - Bolhas\n");
        printf("4 - Imprimir rede\n");
        printf("0 - Sair\n");

        // solicita e lê a opção digitada pelo usuário
        printf("Opção: ");
        scanf("%d", &opcao);

        // executa a ação da opção escolhida
        switch (opcao) {
            // opção de checagem de fatos
            case 1: {
                // cria a variável que guarda o nome da pessoa bloqueada
                char nomeBloqueada[MAX_NOME];

                // solicita e lê quem vai ser bloqueado
                printf("Bloqueado: ");
                scanf("%29s", nomeBloqueada);

                // busca e guarda o índice da pessoa bloqueada em uma variável
                int bloqueada = buscarPessoa(rede, nomeBloqueada);

                // verifica se a pessoa bloqueada não existe na rede
                if (bloqueada == -1) {
                    printf("Dados inválidos\n");

                    // sai do switch e volta para o menu
                    break;
                }

                // compara a propagação sem bloqueio e com a pessoa bloqueada
                checarFatos(rede, origem, bloqueada);
                break;
            }
            // opção de paciente zero
            case 2: {
                // cria uma variável que guarda a quantidade de infectados na rede
                int quantidade;

                // solicita e lê a quantidade de pessoas infectadas na rede
                printf("Quantidade de infectados: ");
                scanf("%d", &quantidade);

                // verifica se a quantidade de pessoas infectadas é inválida
                if (quantidade <= 0 || quantidade > rede->total) {
                    printf("Dados inválidos\n");

                    // sai do switch e volta para o menu
                    break;
                }

                // cria a variável que guarda o índice de cada pessoa infectada
                int infectados[MAX_PESSOAS];

                // percorre por cada infectado informado pelo usuário
                for (int i = 0; i < quantidade; i++) {
                    // cria a variável que guarda o nome da pessoa infectada atual
                    char nomeInfectado[MAX_NOME];

                    // solicita e lê o nome da pessoa infectada atual
                    printf("Nome do infectado %d: ", i + 1);
                    scanf("%29s", nomeInfectado);

                    // guarda o índice da pessoa infectada no vetor
                    infectados[i] = buscarPessoa(rede, nomeInfectado);
                }

                // descobre a origem mais provável entre os infectados e guarda o índice dela
                int zero = pacienteZero(rede, infectados, quantidade);

                // verifica se não foi possível encontrar o paciente zero
                if (zero == -1) {
                    printf("Não foi possível encontrar o paciente zero.\n");
                }
                else {
                    // imprime o nome do paciente zero
                    printf("Paciente zero: %s\n", rede->pessoas[zero].nome);
                }
                break;
            }
            // opção de bolhas
            case 3: {
                // imprime cada bolha e guarda quantas bolhas existem
                int quantidadeBolhas = imprimirBolhas(rede);

                // imprime o total de bolhas
                printf("Total de bolhas: %d\n", quantidadeBolhas);
                break;
            }
            // opção de imprimir a rede
            case 4:
                // imprime cada pessoa e os vizinhos dela
                imprimirRede(rede);
                break;
            // opção de sair do menu e encerrar o programa
            case 0:
                printf("Encerrando o programa.\n");
                break;
            // lida com qualquer opção que não está no menu
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0); // repete o menu enquanto o usuário não escolher para sair

    // libera a memória alocada para a rede
    liberarRede(rede);

    return 0;
}