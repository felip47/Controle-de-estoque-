#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 1
#define MAX_PERIODOS 12

struct Produto {
    int codigo, quantidadeEstoque;
    char nome[30]; char categoria[30];
    float precoUnitario;
};

struct Produto produtos[MAX_PRODUTOS];//vetor
int movimentacoes[MAX_PRODUTOS][MAX_PERIODOS]; // minha matriz basicamente linha e produto e coluna e periodo
int totalProdutos = 0;

int buscarProdutoRecursivo(int codigo, int indice) {//aqui procura um produto pelo código dentro do vetor
    if (indice >= totalProdutos) {
        return -1;
    }

    if (produtos[indice].codigo == codigo) {//-1 que dizer q nao achou 
        return indice;
    }

    return buscarProdutoRecursivo(codigo, indice + 1);
}

int somarMovimentacoesRecursivo(int linha, int coluna) {
    if (coluna >= MAX_PERIODOS) {
        return 0;     
    }

    return movimentacoes[linha][coluna] + somarMovimentacoesRecursivo(linha, coluna + 1);
} // aq soma todas as movimentações de um produto

void cadastrarProduto() {
    if (totalProdutos >= MAX_PRODUTOS) {
        printf("\n Nao tem como cadastrar mais produtos cabecao pois estourou o limite\n");
        return;
    }// caso eu Felipe ultrapasse o limite de produtos no est esse if bloqueia evitando assim o estouro do vetor 

    printf("\nCodigo do produto: ");
    scanf("%d", &produtos[totalProdutos].codigo);

    if (buscarProdutoRecursivo(produtos[totalProdutos].codigo, 0) != -1) {// guarda o novo produto na próxima posição
        printf("Meu deus cara esse codigo ja foi cadastradooooo\n");
        return;
    }

    printf("Nome do produto: ");
    scanf(" %[^\n]", produtos[totalProdutos].nome);

    printf("Categoria: ");
    scanf(" %[^\n]", produtos[totalProdutos].categoria);

    printf("Preco unitario: ");
    scanf("%f", &produtos[totalProdutos].precoUnitario);

    printf("Quantidade em estoque: ");
    scanf("%d", &produtos[totalProdutos].quantidadeEstoque);

    for (int j = 0; j < MAX_PERIODOS; j++) {
        movimentacoes[totalProdutos][j] = 0;
    }//histórico completo

    totalProdutos++;
    printf("Produto cadastrado com sucesso.\n");
}

void registrarMovimentacao() {
    int codigo, periodo, tipo, quantidade;
    int indice;

    printf("\nCodigo do produto: ");
    scanf("%d", &codigo);

    indice = buscarProdutoRecursivo(codigo, 0);// acha a posição no vetor

    if (indice == -1) {// valida se existe e evita erro
        printf("Produto nao encontrado.\n");
        return;
    }

    printf("Periodo (0 a %d): ", MAX_PERIODOS - 1);
    scanf("%d", &periodo);

    if (periodo < 0 || periodo >= MAX_PERIODOS) {// valida o periodo e impede a posicao invalida 
        printf("Periodo invalido.\n");
        return;
    }

    printf("Tipo de movimentacao (1-Entrada / 2-Saida): ");
    scanf("%d", &tipo);

    printf("Quantidade: ");
    scanf("%d", &quantidade);

    if (quantidade <= 0) {
        printf("Quantidade invalida.\n");
        return;
    }

    if (tipo == 1) { //tipo 1 adiciona o produto no estoque 
        produtos[indice].quantidadeEstoque += quantidade;
        movimentacoes[indice][periodo] += quantidade; //aumenta a quantidade
        printf("Entrada registrada com sucesso.\n");
    } else if (tipo == 2) { //quando for tipo 2 e saida do prd do estoque
        if (quantidade > produtos[indice].quantidadeEstoque) { //evita tirar mais do que tem 
            printf("Estoque insuficiente.\n");
            return;
        }

        produtos[indice].quantidadeEstoque -= quantidade;// diminuir -=
        movimentacoes[indice][periodo] -= quantidade;
        printf("Saida registrada com sucesso.\n");
    } else {
        printf("Tipo invalido.\n");
    }
}

void calcularValorTotalEstoque() {
    float total = 0;

    for (int i = 0; i < totalProdutos; i++) { //olhas todos os produtos e lista 
        total += produtos[i].precoUnitario * produtos[i].quantidadeEstoque;
    }

    printf("\nValor total do estoque: R$ %.2f\n", total);
}

void identificarEstoqueCritico() {
    int encontrou = 0;

    printf("\nProdutos com estoque critico:\n");

    for (int i = 0; i < totalProdutos; i++) { //loop nao esquecee
        if (produtos[i].quantidadeEstoque <= 5) {  // aqui temos o estoque critico sempre que menor q 5 sera critico no estoque
            printf("Codigo: %d  Nome: %s Quantidade: %d\n",
                   produtos[i].codigo,
                   produtos[i].nome,
                   produtos[i].quantidadeEstoque);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("Nenhum produto com estoque critico.\n");
    }
}

void gerarRelatorioMovimentacao() {
    int indice;
    int codigo;

    printf("\nCodigo do produto para relatorio: ");
    scanf("%d", &codigo);

    indice = buscarProdutoRecursivo(codigo, 0);

    if (indice == -1) {//para a funcao caso n encontre 
        printf("Produto nao encontrado.\n");
        return;
    }

    printf("\nRelatorio de movimentacao do produto:\n");
    printf("Codigo: %d\n", produtos[indice].codigo);
    printf("Nome: %s\n", produtos[indice].nome);
    printf("Categoria: %s\n", produtos[indice].categoria);
    printf("Preco unitario: R$ %.2f\n", produtos[indice].precoUnitario);
    printf("Quantidade em estoque: %d\n", produtos[indice].quantidadeEstoque);

    printf("\nhistorico por periodo:\n");
    for (int j = 0; j < MAX_PERIODOS; j++) {
        printf("periodo %d: %d\n", j, movimentacoes[indice][j]);
    }

    printf("somatorio das movimentacoes: %d\n", somarMovimentacoesRecursivo(indice, 0));
}

void listarProdutos() {
    if (totalProdutos == 0) {
        printf("\nnenhum produto cadastrado\n");
        return;
    }

    printf("\nlista de produtos:\n");

    for (int i = 0; i < totalProdutos; i++) {
        printf("Codigo: %d  Nome: %s  Categoria: %s  Preco: R$ %.2f  Estoque: %d\n",
               produtos[i].codigo,
               produtos[i].nome,
               produtos[i].categoria,
               produtos[i].precoUnitario,
               produtos[i].quantidadeEstoque);
    }
}

int main() {
    int opcao;

    do {
        printf("\n controle de estoque \n");
        printf("1 cadastrar produto\n");
        printf("2 registrar movimentacao\n");
        printf("3 calcular valor total do estoque\n");
        printf("4 identificar estoque critico\n");
        printf("5 gerar relatorio de movimentacao\n");
        printf("6 listar produtos\n");
        printf("0 sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarProduto();
                break;
            case 2:
                registrarMovimentacao();
                break;
            case 3:
                calcularValorTotalEstoque();
                break;
            case 4:
                identificarEstoqueCritico();
                break;
            case 5:
                gerarRelatorioMovimentacao();
                break;
            case 6:
                listarProdutos();
                break;
            case 0:
                printf("\nencerrar prog\n");
                break;
            default:
                printf("\nopcao invalida\n");
        }

    } while (opcao != 0);

    return 0;
}