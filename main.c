#include <stdio.h>
#include <string.h>

typedef struct {
    int matricula;
    char nome[60];
    float notas[3];
    float media;
    char situacao[20];
} Aluno;

void cadastrarAluno(Aluno alunos[], int *qtd);
void listarAlunos(Aluno alunos[],int qtd);
void registrarNotas(float notas[][3], int qtd);
void calcularMedias(Aluno alunos[], float notas[][3], int qtd);
void exibirRelatorio(Aluno alunos[], int qtd);
void salvarRelatorio(Aluno alunos[], int qtd);

int main(void) {

    Aluno listaAlunos[10];
    float matrizNotas[10][3];
    int qtd = 0;

    while (1) {
        char escolhaMenu;
        printf("1. Cadastrar alunos\n2. Listar alunos cadastrados\n3. Registrar notas dos alunos\n4. Calcular medias e situacoes\n5. Exibir relatorio da turma\n6. Salvar relatorio em arquivo texto\n7. Sair\nO que deseja fazer? ");
        fflush(stdin);
        scanf(" %c", &escolhaMenu);
        if (escolhaMenu == '1') {
            if (qtd < 10) {
                cadastrarAluno(listaAlunos,&qtd);
            } else {
                printf("Numero maximo de alunos cadastrados atingido.\n");
            }
        } else if (escolhaMenu == '2') {
            listarAlunos(listaAlunos,qtd);
        } else if (escolhaMenu == '3') {
            registrarNotas(matrizNotas, qtd);

            // COPIA AS NOTAS DA MATRIZ PARA O VETOR DE STRUCTS
            for (int i = 0; i < qtd; i++) {
                for (int j = 0; j < 3; j++) {
                    listaAlunos[i].notas[j] = matrizNotas[i][j];
                }
            }
        } else if (escolhaMenu == '4') {
            calcularMedias(listaAlunos,matrizNotas,qtd);
        } else if (escolhaMenu == '5') {
            exibirRelatorio(listaAlunos,qtd);
        } else if (escolhaMenu == '6') {
            salvarRelatorio(listaAlunos,qtd);
        } else if (escolhaMenu == '7') {
            printf("Saindo do programa...");
            break;
        } else {
            printf("Opcao invalida.\n");
        }
    }

    return 0;
}

void cadastrarAluno(Aluno alunos[], int *qtd) {
    while (*qtd < 10) {
        Aluno aluno = {0};
        aluno.matricula = (*qtd) + 1;
        printf("============ CADASTRANDO ALUNO %d ============\n",aluno.matricula);
        printf("Nome: ");
        fflush(stdin);
        scanf(" %[^\n]", aluno.nome);

        alunos[*qtd] = aluno;
        (*qtd)++;

        if ((*qtd)==10) {
            printf("Numero maximo de alunos cadastrados atingido.\n");
            break;
        }

        char continuaCadastro;
        printf("Deseja continuar cadastrando alunos? (1 para SIM) ");
        fflush(stdin);
        scanf(" %c", &continuaCadastro);

        if (continuaCadastro != '1') {
            break;
        }
    }
}

void listarAlunos(Aluno alunos[],int qtd) {
    if (qtd == 0) {
        printf("Nenhum aluno cadastrado para listagem.\n");
        return;
    }
    for (int i = 0; i < qtd; i++) {
        printf("============ ALUNO DE MATRICULA %d ============\n",alunos[i].matricula);
        printf("Nome: %s\n", alunos[i].nome);
        printf("NOTAS\n");
        for (int j = 0; j < 3; j++) {
            printf("   Nota %d: %.2f\n",j+1, alunos[i].notas[j]);
        }
        printf("Media: %.2f\n", alunos[i].media);
        printf("Situacao: %s\n", alunos[i].situacao);
    }
}

void registrarNotas(float notas[][3], int qtd) {
    if (qtd == 0) {
        printf("Nenhum aluno cadastrado para registrar notas.\n");
        return;
    }

    printf("============ REGISTRANDO NOTAS DE %d ALUNOS ============\n", qtd);
    for (int i = 0; i < qtd; i++) {
        printf("Notas do aluno com matricula %d:\n", i + 1);

        for (int j = 0; j < 3; j++) {
            printf("   Nota %d: ", j + 1);
            fflush(stdin);
            scanf(" %f", &notas[i][j]);
        }
    }
    printf("Todas as notas foram registradas com sucesso!\n");
}

void calcularMedias(Aluno alunos[], float notas[][3], int qtd) {
    if (qtd == 0) {
        printf("Nenhum aluno cadastrado para calcular medias.\n");
        return;
    }

    for (int i=0; i < qtd; i++) {
        alunos[i].media = 0;
        for (int j = 0; j < 3; j++) {
            alunos[i].media += notas[i][j];
        }
        alunos[i].media = (alunos[i].media)/3;
        if (alunos[i].media >= 7) {
            strcpy(alunos[i].situacao, "Aprovado");
        } else if (alunos[i].media >= 4 && alunos[i].media<7) {
            strcpy(alunos[i].situacao, "Recuperacao");
        } else {
            strcpy(alunos[i].situacao, "Reprovado");
        }
    }
    printf("Notas e situacoes de %d alunos calculadas com sucesso.\n", qtd);
}

void exibirRelatorio(Aluno alunos[], int qtd) {

    if (qtd == 0) {
        printf("Nenhum aluno cadastrado para gerar o relatorio.\n");
        return;
    }

    char nomeTurma[30];
    printf("Informe o nome da turma: ");
    fflush((stdout));
    scanf(" %[^\n]", nomeTurma);
    printf("\n============ Relatorio da turma %s ============\n", nomeTurma);
    printf("\nLista dos alunos\n");
    for (int i = 0; i <qtd; i++) {
        printf(" %s (matricula %d)\n",alunos[i].nome,alunos[i].matricula);
    }

    printf("\nNotas\n");
    for (int i = 0; i <qtd; i++) {
        printf(" %s\n",alunos[i].nome);
        for (int j = 0; j < 3; j++) {
            printf("   Nota %d: %.2f\n",j+1,alunos[i].notas[j]);
        }
        printf("Media: %.2f\n",alunos[i].media);
        printf("Situacao final: %s\n\n",alunos[i].situacao);
    }
}

void salvarRelatorio(Aluno alunos[], int qtd) {
    if (qtd == 0) {
        printf("Nenhum aluno cadastrado para gerar o relatorio em arquivo.\n");
        return;
    }

    char nomeTurma[30];
    printf("Informe o nome da turma para salvar o arquivo: ");
    fflush(stdout);
    scanf(" %[^\n]", nomeTurma);

    FILE *arquivo = fopen("relatorio_turma.txt", "w");

    if (arquivo == NULL) {
        printf("Erro ao tentar criar o arquivo 'relatorio_turma.txt'.\n");
        return;
    }

    fprintf(arquivo, "============ Relatorio da turma %s ============\n", nomeTurma);
    fprintf(arquivo, "\nLista dos alunos\n");
    for (int i = 0; i < qtd; i++) {
        fprintf(arquivo, " %s (matricula %d)\n", alunos[i].nome, alunos[i].matricula);
    }

    fprintf(arquivo, "\nNotas\n");
    for (int i = 0; i < qtd; i++) {
        fprintf(arquivo, " %s\n", alunos[i].nome);
        for (int j = 0; j < 3; j++) {
            fprintf(arquivo, "   Nota %d: %.2f\n", j + 1, alunos[i].notas[j]);
        }
        fprintf(arquivo, "Media: %.2f\n", alunos[i].media);
        fprintf(arquivo, "Situacao final: %s\n\n", alunos[i].situacao);
    }

    fclose(arquivo);

    printf("Relatorio salvo com sucesso no arquivo 'relatorio_turma.txt'!\n");
}