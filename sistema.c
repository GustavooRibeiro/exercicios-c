#include<stdio.h>
#include<string.h>
#include<stdlib.h>
 
typedef struct{
char nome[50];
float preco;
int quantidade;
int id;
}Produto;
 
void limpabuffer(){
    int c;
    // o EOF evita loop infinito se a entrada acabar
    while((c = getchar()) != '\n' && c != EOF);
}
 
// le um inteiro e ja limpa o resto da linha. Se digitar letra, devolve 0
int lerInteiro(){
    int valor;
    int ok = scanf("%d", &valor);
    limpabuffer();
    return ok == 1 ? valor : 0;
}
 
int idExiste(Produto *produtos, int total, int id){
    for(int i = 0; i < total; i++){
        if(produtos[i].id == id){
            return 1;
        }
    }
    return 0;
}
 
int salvaarquivo(Produto *produtos, int total){
FILE *arquivo = fopen("produtos.txt", "w");
if (arquivo == NULL) {
    printf("Erro ao abrir o arquivo!\n");
    return 1;
}
// separador é ';' porque o nome do produto pode ter vírgula
for(int i = 0; i < total; i++){
    fprintf(arquivo, "%s;%.2f;%d;%d\n", produtos[i].nome, produtos[i].preco, produtos[i].quantidade, produtos[i].id);
    }
fclose(arquivo);
return 0;
}
 
Produto* carregarArquivo(int *totalPtr){
    FILE *arquivo = fopen("produtos.txt", "r");
 
    if (arquivo == NULL) {
       *totalPtr = 0;
        return NULL;
    }
 
    int capacidadeAtual = 5;
    int total = 0;
    Produto *produtos = malloc(sizeof(Produto) * capacidadeAtual);
    if (produtos == NULL) {
        printf("Erro ao alocar memória!\n");
        *totalPtr = 0;
        fclose(arquivo);
        return NULL;
    }
    Produto temp;
    while (fscanf(arquivo, "%49[^;];%f;%d;%d\n", temp.nome, &temp.preco, &temp.quantidade, &temp.id) == 4) {
        if (total == capacidadeAtual) {
            capacidadeAtual = capacidadeAtual * 2;
            Produto *novoPonteiro = realloc(produtos, sizeof(Produto) * capacidadeAtual);
 
            if (novoPonteiro == NULL) {
                printf("Erro ao expandir memória!\n");
                fclose(arquivo);
                *totalPtr = total;
                return produtos;
            }
            produtos = novoPonteiro;
        }
        produtos[total] = temp;
        total++;
    }
    fclose(arquivo);
    *totalPtr = total;
    return produtos;
}
 
Produto* cadastrarProduto(Produto *produtos, int *totalPtr){
    printf("Quantos produtos novos para cadastrar? \n");
    int n = lerInteiro();
    // sem essa checagem, n negativo ou zero estraga o tamanho do realloc
    if(n <= 0){
        printf("Quantidade inválida!\n");
        return produtos;
    }
    int capacidade = *totalPtr + n;
 
    Produto *novoPonteiro = realloc(produtos, sizeof(Produto) * capacidade);
    if (novoPonteiro == NULL) {
        printf("Erro ao expandir memória!\n");
        return produtos;
    }
    produtos = novoPonteiro;
 
    for(int i = *totalPtr; i < capacidade; i++){
        // nome sem ';' para não quebrar o formato do arquivo
        do {
            printf("Nome: \n");
            fgets(produtos[i].nome, 50, stdin);
            produtos[i].nome[strcspn(produtos[i].nome, "\n")] = '\0';
            if(strchr(produtos[i].nome, ';') != NULL){
                printf("O nome não pode ter ponto e vírgula!\n");
            }
        } while(strchr(produtos[i].nome, ';') != NULL);
 
        printf("Preço: \n");
        scanf("%f", &produtos[i].preco);
        printf("Quantidade: \n");
        scanf("%d", &produtos[i].quantidade);
 
        printf("ID: \n");
        int id = lerInteiro();
        // confere só até o i, que já inclui os produtos novos desta rodada
        while(id <= 0 || idExiste(produtos, i, id)){
            printf("ID inválido ou já existe. Digite outro: \n");
            id = lerInteiro();
        }
        produtos[i].id = id;
    }
 
    *totalPtr = capacidade;
 
    return produtos;
}
 
void listarProdutos(Produto *produtos, int total){
    for(int i = 0; i < total; i++){
        printf("Nome: %s\n", produtos[i].nome);
        printf("ID: %d\n", produtos[i].id);
        printf("Preço: %.2f\n", produtos[i].preco);
        printf("Unidades: %d\n", produtos[i].quantidade);
    }
}
 
void buscarPorId(Produto *produtos, int total){
    if(total == 0){
        printf("Nenhum produto cadastrado.\n");
        return;
    }
 
    int idBuscado;
    int encontrado;
 
    do {
        printf("Digite o ID do produto que deseja buscar (0 para voltar): \n");
        idBuscado = lerInteiro();
 
        // 0 é a saída, por isso não deixo cadastrar produto com ID 0
        if(idBuscado == 0){
            return;
        }
 
        encontrado = 0;
 
        for(int i = 0; i < total; i++){
            if(produtos[i].id == idBuscado){
                printf("Produto encontrado!\n");
                printf("Nome: %s\n", produtos[i].nome);
                printf("Preço: %.2f\n", produtos[i].preco);
                printf("Unidades: %d\n", produtos[i].quantidade);
                encontrado = 1;
                break;
            }
        }
 
        if (!encontrado) {
            printf("Produto com esse ID não encontrado. Tente novamente.\n");
        }
 
    } while (!encontrado);
}
 
int main(){
    int total = 0;
    Produto *produtos = carregarArquivo(&total);
 
    int opcao;
    do {
        printf("\n--- MENU ---\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Buscar por ID\n");
        printf("3 - Listar produtos\n");
        printf("4 - Sair\n");
        printf("Escolha uma opcao: \n");
        opcao = lerInteiro();
 
        switch(opcao){
            case 1:
                produtos = cadastrarProduto(produtos, &total);
                break;
            case 2:
                buscarPorId(produtos, total);
                break;
            case 3:
                listarProdutos(produtos, total);
                break;
            case 4:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
 
    } while (opcao != 4);
 
    int resultado = salvaarquivo(produtos, total);
    if (resultado != 0) {
        printf("Algo deu errado ao salvar!\n");
    }
 
    free(produtos);
 
    return 0;
}
 