#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    int matricula;
    char nome[100];

    float nota1;
    float nota2;
    float recuperacao;
    float media;

    char resultado[20];
} Aluno;

Aluno alunos[MAX];
int total = 0;

void calcularResultado(Aluno *a) {

    a->media = (a->nota1 + a->nota2) / 2;

    if (a->media >= 7) {
        strcpy(a->resultado, "Aprovado");
    }
    else if (a->media >= 4) {
        strcpy(a->resultado, "Recuperacao");
    }
    else {
        strcpy(a->resultado, "Reprovado");
    }
}

void cadastrarAluno() {

    if (total == MAX) {
        printf("\nLimite de alunos atingido.\n");
        return;
    }

    alunos[total].id = total + 1;

    printf("\nMatricula: ");
    scanf("%d", &alunos[total].matricula);

    getchar();

    printf("Nome: ");
    fgets(alunos[total].nome, sizeof(alunos[total].nome), stdin);
    alunos[total].nome[strcspn(alunos[total].nome, "\n")] = '\0';

    printf("Nota 1: ");
    scanf("%f", &alunos[total].nota1);

    printf("Nota 2: ");
    scanf("%f", &alunos[total].nota2);

    alunos[total].recuperacao = -1;

    calcularResultado(&alunos[total]);

    total++;

    printf("\nAluno cadastrado!\n");
}

void listarAlunos() {

    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    printf("\n========== RELATORIO ==========\n");

    for (int i = 0; i < total; i++) {

        printf("\nID: %d\n", alunos[i].id);
        printf("Matricula: %d\n", alunos[i].matricula);
        printf("Nome: %s\n", alunos[i].nome);
        printf("Nota 1: %.1f\n", alunos[i].nota1);
        printf("Nota 2: %.1f\n", alunos[i].nota2);

        if (alunos[i].recuperacao >= 0)
            printf("Recuperacao: %.1f\n", alunos[i].recuperacao);

        printf("Media: %.1f\n", alunos[i].media);
        printf("Resultado: %s\n", alunos[i].resultado);
    }
}

void atualizarNotas() {

    int id;

    printf("\nInforme o ID do aluno: ");
    scanf("%d", &id);

    if (id < 1 || id > total) {
        printf("\nAluno nao encontrado.\n");
        return;
    }

    id--;

    printf("Nova Nota 1: ");
    scanf("%f", &alunos[id].nota1);

    printf("Nova Nota 2: ");
    scanf("%f", &alunos[id].nota2);

    alunos[id].recuperacao = -1;

    calcularResultado(&alunos[id]);

    printf("\nNotas atualizadas.\n");
}

void lancarRecuperacao() {

    int id;

    printf("\nInforme o ID do aluno: ");
    scanf("%d", &id);

    if (id < 1 || id > total) {
        printf("\nAluno nao encontrado.\n");
        return;
    }

    id--;

    if (strcmp(alunos[id].resultado, "Recuperacao") != 0) {
        printf("\nEsse aluno nao esta em recuperacao.\n");
        return;
    }

    printf("Nota da recuperacao: ");
    scanf("%f", &alunos[id].recuperacao);

    alunos[id].media = (alunos[id].media + alunos[id].recuperacao) / 2;

    if (alunos[id].media >= 5)
        strcpy(alunos[id].resultado, "Aprovado");
    else
        strcpy(alunos[id].resultado, "Reprovado");

    printf("\nRecuperacao registrada.\n");
}

void relatorioFinal() {

    int aprovados = 0;
    int reprovados = 0;
    int recuperacao = 0;

    for (int i = 0; i < total; i++) {

        if (strcmp(alunos[i].resultado, "Aprovado") == 0)
            aprovados++;

        else if (strcmp(alunos[i].resultado, "Reprovado") == 0)
            reprovados++;

        else
            recuperacao++;
    }

    printf("\n====== RELATORIO GERAL ======\n");
    printf("Total de alunos: %d\n", total);
    printf("Aprovados: %d\n", aprovados);
    printf("Recuperacao: %d\n", recuperacao);
    printf("Reprovados: %d\n", reprovados);
}
void excluirAluno() {

    int id;

    if (total == 0) {
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }
    printf("\nInforme o ID do aluno que deseja excluir: ");
    scanf("%d", &id);

    if (id < 1 || id > total) {
        printf("\nAluno nao encontrado.\n");
        return;
    }
    id--;
    for (int i = id; i < total - 1; i++) {
        alunos[i] = alunos[i + 1];
    }
    total--;
    for (int i = 0; i < total; i++) {
        alunos[i].id = i + 1;
    }

    printf("\nAluno excluido com sucesso!\n");
}
int main() {

    int op;

    do {

        printf("\n===== MENU =====\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Atualizar notas\n");
        printf("3 - Lancar recuperacao\n");
        printf("4 - Listar alunos\n");
        printf("5 - Relatorio geral\n");
        printf("6 - Excluir aluno\n");
        printf("0 - Sair\n");

        printf("Opcao: ");
        scanf("%d", &op);

        switch (op) {

            case 1:
                cadastrarAluno();
                break;

            case 2:
                atualizarNotas();
                break;

            case 3:
                lancarRecuperacao();
                break;

            case 4:
                listarAlunos();
                break;

            case 5:
                relatorioFinal();
                break;

            case 6:
                excluirAluno();
                break;
            
            case 0:
                printf("\nEncerrando...\n");
                break;

            default:
                printf("\nOpcao invalida.\n");
        }

    } while (op != 0);

    return 0;
}


