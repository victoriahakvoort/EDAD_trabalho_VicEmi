#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


typedef struct {
    int codigo_SKU;
    char nome[50];
    char tipo_roupa[50];
    float preco;
    char tamanho[5];
} Produto;

// nó da lista
typedef struct no {
    Produto P;
    struct no *link;
} no;

// lista
typedef struct {
    no *inicio;
} Lista;


void Iniciar_Lista(Lista *L){
    L->inicio = NULL;
}

bool Inserir_Final(Lista *L, Produto novo){

    no *N = (no*) malloc(sizeof(no));
    if(N == NULL) return false;

    N->P = novo;
    N->link = NULL;

    if(L->inicio == NULL){
        L->inicio = N;
        return true;
    }

    no *aux = L->inicio;

    while(aux->link != NULL){
        aux = aux->link;
    }

    aux->link = N;

    return true;
}


void Imprimir_Lista(Lista *L){
    no *aux = L->inicio;

    printf("\nLista de Produtos:\n");

    while(aux != NULL){
        printf("Codigo: %d | Nome: %s | Tipo: %s | Preco: %.2f | Tamanho: %s\n",
            aux->P.codigo_SKU,
            aux->P.nome,
            aux->P.tipo_roupa,
            aux->P.preco,
            aux->P.tamanho);

        aux = aux->link;
    }
}

void Buscar_Por_Tipo(Lista *L, char tipo[]){
    no *aux = L->inicio;
    int encontrou = 0;

    printf("\nProdutos do tipo %s:\n", tipo);

    while(aux != NULL){
        if(strcmp(aux->P.tipo_roupa, tipo) == 0){
            printf("%s (Codigo: %d)\n",
                aux->P.nome,
                aux->P.codigo_SKU);
            encontrou = 1;
        }
        aux = aux->link;
    }

    if(!encontrou)
        printf("Nenhum produto encontrado.\n");
}

bool Remover_Final(Lista *L){

    if(L->inicio == NULL)
        return false;

    no *aux = L->inicio;
    no *ant = NULL;

    if(aux->link == NULL){
        free(aux);
        L->inicio = NULL;
        return true;
    }

    while(aux->link != NULL){
        ant = aux;
        aux = aux->link;
    }

    ant->link = NULL;
    free(aux);

    return true;
}

int main(){

    Lista L;
    Iniciar_Lista(&L);

    int op;
    Produto P;

    do{
        printf("\n1 - Inserir produto\n");
        printf("2 - Imprimir lista\n");
        printf("3 - Buscar por tipo\n");
        printf("4 - Remover ultimo\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);
        getchar();

        switch(op){

        case 1:
            printf("Nome: ");
            fgets(P.nome,50,stdin);
            P.nome[strcspn(P.nome,"\n")] = 0;

            printf("Codigo SKU: ");
            scanf("%d",&P.codigo_SKU);
            getchar();

            printf("Tipo (camisa, calca...): ");
            fgets(P.tipo_roupa,50,stdin);
            P.tipo_roupa[strcspn(P.tipo_roupa,"\n")] = 0;

            printf("Preco: ");
            scanf("%f",&P.preco);
            getchar();

            printf("Tamanho: ");
            fgets(P.tamanho,5,stdin);
            P.tamanho[strcspn(P.tamanho,"\n")] = 0;

            if(Inserir_Final(&L,P))
                printf("Produto inserido!\n");
            else
                printf("Erro ao inserir!\n");

            break;

        case 2:
            Imprimir_Lista(&L);
            break;

        case 3:{
            char tipo[50];

            printf("Digite o tipo: ");
            fgets(tipo,50,stdin);
            tipo[strcspn(tipo,"\n")] = 0;

            Buscar_Por_Tipo(&L,tipo);
            break;
        }

        case 4:
            if(Remover_Final(&L))
                printf("Removido com sucesso!\n");
            else
                printf("Lista vazia!\n");
            break;

        }

    }while(op != 0);

    return 0;
}
