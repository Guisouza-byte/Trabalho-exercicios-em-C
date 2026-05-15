// Exercicio 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 50

typedef struct Pessoa {
    char nome[TAM];
    char cpf[20];
    char dataNascimento[15];
    char motivo[20];

    struct Pessoa *prox;
} Pessoa;

typedef struct {
    Pessoa *inicio;
    Pessoa *fim;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila *f, char nome[], char cpf[],
                char data[], char motivo[]) {

    Pessoa *nova = (Pessoa *) malloc(sizeof(Pessoa));

    strcpy(nova->nome, nome);
    strcpy(nova->cpf, cpf);
    strcpy(nova->dataNascimento, data);
    strcpy(nova->motivo, motivo);

    nova->prox = NULL;

    if (f->fim == NULL) {
        f->inicio = nova;
        f->fim = nova;
    } else {
        f->fim->prox = nova;
        f->fim = nova;
    }
}

Pessoa* desenfileirar(Fila *f) {

    if (f->inicio == NULL) {
        return NULL;
    }

    Pessoa *temp = f->inicio;

    f->inicio = f->inicio->prox;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    return temp;
}

int main() {

    Fila fila;

    inicializarFila(&fila);

    enfileirar(&fila, "Carlos", "111.111.111-11", "10/01/1990", "Reclamar");
    enfileirar(&fila, "Ana", "222.222.222-22", "15/03/1995", "Elogiar");
    enfileirar(&fila, "Marcos", "333.333.333-33", "20/07/1988", "Reclamar");
    enfileirar(&fila, "Julia", "444.444.444-44", "05/12/2000", "Elogiar");
    enfileirar(&fila, "Pedro", "555.555.555-55", "30/09/1992", "Reclamar");

    int reclamacoes = 0;
    int elogios = 0;

    Pessoa *removida;

    printf("Retirando pessoas da fila:\n\n");

    while ((removida = desenfileirar(&fila)) != NULL) {

        printf("Nome: %s\n", removida->nome);
        printf("CPF: %s\n", removida->cpf);
        printf("Data Nascimento: %s\n", removida->dataNascimento);
        printf("Motivo: %s\n\n", removida->motivo);

        if (strcmp(removida->motivo, "Reclamar") == 0) {
            reclamacoes++;
        } else if (strcmp(removida->motivo, "Elogiar") == 0) {
            elogios++;
        }

        free(removida);
    }

    printf("=====================================\n");

    if (elogios < reclamacoes) {
        printf("Na fila de hoje tivemos %d pessoas que vieram elogiar e %d para reclamar.\n",
               elogios, reclamacoes);
    } else {
        printf("Na fila de hoje tivemos %d pessoas que vieram reclamar e %d para elogiar.\n",
               reclamacoes, elogios);
    }

    return 0;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//Exercicio 2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 50

typedef struct Pessoa {
    char nome[TAM];
    int tempoAtendimento;

    struct Pessoa *prox;
} Pessoa;

typedef struct {
    Pessoa *inicio;
    Pessoa *fim;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila *f, char nome[], int tempo) {

    Pessoa *nova = (Pessoa *) malloc(sizeof(Pessoa));

    strcpy(nova->nome, nome);
    nova->tempoAtendimento = tempo;

    nova->prox = NULL;

    if (f->fim == NULL) {
        f->inicio = nova;
        f->fim = nova;
    } else {
        f->fim->prox = nova;
        f->fim = nova;
    }
}

Pessoa* desenfileirar(Fila *f) {

    if (f->inicio == NULL) {
        return NULL;
    }

    Pessoa *temp = f->inicio;

    f->inicio = f->inicio->prox;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    return temp;
}

int main() {

    Fila fila;

    inicializarFila(&fila);

    enfileirar(&fila, "Carlos", 5);
    enfileirar(&fila, "Ana", 10);
    enfileirar(&fila, "Marcos", 7);
    enfileirar(&fila, "Julia", 12);
    enfileirar(&fila, "Pedro", 9);

    int somaTempo = 0;
    int quantidade = 0;
    float media;

    Pessoa *removida;

    printf("Atendimento das pessoas:\n\n");

    while ((removida = desenfileirar(&fila)) != NULL) {

        printf("Nome: %s\n", removida->nome);
        printf("Tempo de Atendimento: %d minutos\n\n",
               removida->tempoAtendimento);

        somaTempo += removida->tempoAtendimento;
        quantidade++;

        free(removida);
    }

    media = (float)somaTempo / quantidade;

    printf("=====================================\n");
    printf("Media de atendimento: %.2f minutos\n", media);

    if (media > 8) {
        printf("Recomenda-se a abertura de um novo caixa.\n");
    } else {
        printf("Nao ha necessidade de abrir um novo caixa.\n");
    }

    return 0;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// exercicio 3

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 50

typedef struct Documento {
    int codigoProcesso;
    char nomeArquivo[TAM];
    int quantidadeBytes;

    struct Documento *prox;
} Documento;

typedef struct {
    Documento *inicio;
    Documento *fim;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila *f, int codigo, char nome[], int bytes) {

    Documento *novo = (Documento *) malloc(sizeof(Documento));

    novo->codigoProcesso = codigo;
    strcpy(novo->nomeArquivo, nome);
    novo->quantidadeBytes = bytes;

    novo->prox = NULL;

    if (f->fim == NULL) {
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

Documento* desenfileirar(Fila *f) {

    if (f->inicio == NULL) {
        return NULL;
    }

    Documento *temp = f->inicio;

    f->inicio = f->inicio->prox;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    return temp;
}

int main() {

    Fila fila;

    inicializarFila(&fila);

    enfileirar(&fila, 101, "relatorio.pdf", 2500);
    enfileirar(&fila, 102, "planilha.xlsx", 3200);
    enfileirar(&fila, 103, "imagem.png", 1800);
    enfileirar(&fila, 104, "documento.docx", 4100);
    enfileirar(&fila, 105, "contrato.pdf", 2900);

    Documento *removido;

    printf("Documentos sendo impressos:\n\n");

    while ((removido = desenfileirar(&fila)) != NULL) {

        printf("Codigo do Processo: %d\n", removido->codigoProcesso);
        printf("Nome do Arquivo: %s\n", removido->nomeArquivo);
        printf("Quantidade de Bytes: %d\n\n", removido->quantidadeBytes);

        free(removido);
    }

    return 0;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Exercicio 4

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 50

typedef struct Pessoa {
    char nome[TAM];
    int idade;

    struct Pessoa *prox;
} Pessoa;

typedef struct {
    Pessoa *inicio;
    Pessoa *fim;
} Fila;

void inicializarFila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
}

void enfileirar(Fila *f, char nome[], int idade) {

    Pessoa *nova = (Pessoa *) malloc(sizeof(Pessoa));

    strcpy(nova->nome, nome);
    nova->idade = idade;
    nova->prox = NULL;

    if (f->inicio == NULL) {
        f->inicio = nova;
        f->fim = nova;
    } else if (idade > 65) {

        nova->prox = f->inicio;
        f->inicio = nova;

    } else {

        f->fim->prox = nova;
        f->fim = nova;
    }
}

Pessoa* desenfileirar(Fila *f) {

    if (f->inicio == NULL) {
        return NULL;
    }

    Pessoa *temp = f->inicio;

    f->inicio = f->inicio->prox;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    return temp;
}

int main() {

    Fila fila;

    inicializarFila(&fila);

    enfileirar(&fila, "Carlos", 30);
    enfileirar(&fila, "Ana", 25);
    enfileirar(&fila, "Marcos", 40);
    enfileirar(&fila, "Julia", 70);
    enfileirar(&fila, "Pedro", 50);

    Pessoa *removida;

    printf("Ordem de atendimento:\n\n");

    while ((removida = desenfileirar(&fila)) != NULL) {

        printf("Nome: %s\n", removida->nome);
        printf("Idade: %d\n\n", removida->idade);

        free(removida);
    }

    return 0;
}