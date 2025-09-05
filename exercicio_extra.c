//563415 Fernando Caires Silva
//563567 Raphael Mischiatti de Souza
//563500 Guilherme Martins Rezende



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rm;
    char nome[32];
    float nota[3];
    float media;
} Aluno;

Aluno *turma = NULL;  
int total_alunos = 0;


void cadastro() {

    turma = realloc(turma, (total_alunos + 1) * sizeof(Aluno));
    
    printf("Escreva o RM do aluno: ");
    scanf("%d", &turma[total_alunos].rm);
    printf("Escreva o nome do aluno: ");
    scanf(" %31[^\n]", turma[total_alunos].nome);  

    int soma = 0;
    for (int i = 0; i < 3; i++) {
        printf("Escreva a nota %d deste aluno: ", i + 1);
        scanf("%f", &turma[total_alunos].nota[i]);
        soma += turma[total_alunos].nota[i];
    }
    turma[total_alunos].media = soma / 3;

    total_alunos++; 
}


int ordenacao(const void *a, const void *b) {
    const Aluno *x = (const Aluno*)a;
    const Aluno *y = (const Aluno*)b;
    if (x->media < y->media) return 1;   
    if (x->media > y->media) return -1;

    return strcmp(x->nome, y->nome);
}


void listagem() {
    if (total_alunos == 0) {
        printf("Nenhum aluno cadastrado!\n");
        return;
    }
    
    qsort(turma, total_alunos, sizeof(Aluno), ordenacao);
    
    printf("Lista de alunos:\n");
    for (int i = 0; i < 3; i++) {
        printf("%dº - RM: %d - Nome: %s - Média: %.2f\n", i + 1, turma[i].rm, turma[i].nome, turma[i].media);
    }
}


void liberar_memoria() {
    free(turma);
    turma = NULL;
}

int main() {
    int escolha;
    printf("Selecione a opção desejada:\n1 - Cadastro\n2 - Listagem de médias\n3 - Sair\n");
    scanf("%d", &escolha);

    switch (escolha) {
        case 1:
            cadastro();
            return main();
            break;
        case 2:
            listagem();
            return main();
            break;
        case 3:
            liberar_memoria(); 
            return 0;
        default:
            printf("Opção inválida. Tente novamente.\n");
            return main();
            break;
    }

    return 0;
}