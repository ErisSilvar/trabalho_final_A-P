#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int crm;
    char nome[200];
    char data_nascimento[12];
    char especialidade[200];
    char telefone[30];
}Medico;

int crmExiste(int crm){ //funcao verifica se o crm ja existe

    FILE *arquivo = fopen("arquivo.bin", "rb");
    if(arquivo == NULL){
        return 0;
    }

    Medico m;
    while(fread(&m, sizeof(Medico), 1, arquivo) == 1){ //le um registro por vez
        if(m.crm == crm){ //verifica se existe crm igual ja registrado
            fclose(arquivo);
            return 1;
        }
    }

    fclose(arquivo);
    return 0;
}

int validarData(int dia, int mes, int ano) {
    if (ano < 1900 || ano > 2026) {
        printf("Ano invalido. O ano deve estar entre 1900 e 2026.\n");
        return 0;
    }

    if (mes < 1 || mes > 12) {
        printf("Mes invalido. O mes deve estar entre 1 e 12.\n");
        return 0;
    }

    if (dia < 1 || dia > 31) {
        printf("Dia invalido. O dia deve estar entre 1 e 31.\n");
        return 0;
    }

    if ((mes == 4 || mes == 6 || mes == 9 || mes == 11) && dia > 30) {
        printf("Dia invalido para o mes informado.\n");
        return 0;
    }

    if (mes == 2) {
        int bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
        if ((bissexto && dia > 29) || (!bissexto && dia > 28)) {
            printf("Dia invalido para fevereiro no ano informado.\n");
            return 0;
        }
    }
    return 1;
}

//Opcao 01
void cadastroMedico(){

    Medico medico;
    
    int dia, mes, ano;

    printf("Digite o CRM do medico: ");
    scanf("%d", &medico.crm);

    if(crmExiste(medico.crm)) {
        printf("\nEsse CRM ja esta cadastrado!\n");
        return;
    }

    printf("Nome: ");
    scanf(" %[^\n]", medico.nome);

    do {
    printf("-Data de nascimento- \n");
    printf("Dia: ");
    scanf("%d",&dia);
    printf("Mes: ");
    scanf("%d", &mes);
    printf("Ano: ");
    scanf("%d", &ano);

    } while(!validarData(dia, mes, ano));

    sprintf(medico.data_nascimento, "%02d/%02d/%04d", dia, mes, ano);

    printf("Especialidade: ");
    scanf(" %[^\n]", medico.especialidade);

    printf("Telefone: ");
    scanf(" %29s", medico.telefone);

    FILE *arquivo = fopen("arquivo.bin", "ab");
    if(arquivo!=NULL){
        printf("\nArquivo aberto com sucesso!\n");
    } else {
        printf("\nErro: O arquivo nao foi aberto.\n");
        system("pause");
        exit (0);
    }

    fwrite(&medico, sizeof(Medico), 1, arquivo);
    fclose(arquivo);

    printf("\nMedico cadastrado com sucesso! \n");
}

//Opcao 02
void listarMedico(){

    FILE *arquivo = fopen("arquivo.bin","rb");
    if(arquivo == NULL){
        printf("Arquivo nao encontrado ou nao pode ser aberto.\n");
        return;
    }

    Medico m;
    int total = 0;

    while(fread(&m, sizeof(Medico), 1, arquivo) == 1){
        printf("\nNome: %s \n CRM: %d \n Data de nascimento: %s \n Especialidade: %s \n Telefone: %s \n\n",
            m.nome,m.crm,m.data_nascimento,m.especialidade,m.telefone);
            total++;
    }
    fclose(arquivo);

    if(total == 0){
        printf("Nenhum medico cadastrado.\n");
    }
}

// Opcao 03
void buscarMedico(int crm) {
    FILE *arquivo = fopen("arquivo.bin", "rb");
    if (arquivo == NULL) {
        printf("\nNenhum medico cadastrado ou erro ao abrir o arquivo.\n");
        return;
    }

    Medico m;
    while (fread(&m, sizeof(Medico), 1, arquivo) == 1) {
        if (m.crm == crm) {
            printf("\n=== Medico encontrado ===\n");
            printf("CRM: %d\n", m.crm);
            printf("Nome: %s\n", m.nome);
            printf("Data de nascimento: %s\n", m.data_nascimento);
            printf("Especialidade: %s\n", m.especialidade);
            printf("Telefone: %s\n", m.telefone);
            fclose(arquivo);
            return;
        }
    }

    fclose(arquivo);
    printf("\nMedico nao encontrado.\n");
}

// Opcao 04
void alterarRegistroMedico(int crm){
    FILE *arquivo = fopen("arquivo.bin", "r+b");
    if (arquivo == NULL) {
        printf("\nNenhum medico cadastrado ou erro ao abrir o arquivo.\n");
        return;
    }

    Medico m;
    
    int dia, mes, ano;
    while (fread(&m, sizeof(Medico), 1, arquivo) == 1) {
        if (m.crm == crm) {
            printf("\n=== Medico encontrado ===\n");
            printf("CRM: %d\n", m.crm);
            printf("Nome: %s\n", m.nome);
            printf("Especialidade: %s\n", m.especialidade);
            printf("Telefone: %s\n", m.telefone);

            // Solicitar novos dados
            printf("\nDigite os novos dados do medico:\n");
            printf("Nome: ");
            scanf(" %[^\n]", m.nome);
            do {
                printf("-Data de nascimento- \n");
                printf("Dia: ");
                scanf("%d",&dia);
                printf("Mes: ");
                scanf("%d", &mes);
                printf("Ano: ");
                scanf("%d", &ano);

            } while(!validarData(dia, mes, ano));

            sprintf(m.data_nascimento, "%02d/%02d/%04d", dia, mes, ano);
            printf("Especialidade: ");
            scanf(" %[^\n]", m.especialidade);
            printf("Telefone: ");
            scanf(" %29s", m.telefone);

            // Voltar o ponteiro do arquivo para a posicao correta
            fseek(arquivo, -sizeof(Medico), SEEK_CUR);
            fwrite(&m, sizeof(Medico), 1, arquivo);
            fclose(arquivo);

            printf("\nRegistro do medico alterado com sucesso!\n");
            return;
        }
    }

    fclose(arquivo);
    printf("\nMedico nao encontrado.\n");
}

int compararMedicosPorNome(const void *a, const void *b) {
    const Medico *medicoA = a;
    const Medico *medicoB = b;
    int comparacao = strcoll(medicoA->nome, medicoB->nome);

    if (comparacao != 0) {
        return comparacao;
    }
    return (medicoA->crm > medicoB->crm) - (medicoA->crm < medicoB->crm);
}

void imprimirRelatorioMedico(const Medico *medico) {
    printf("\nNome: %s\nCRM: %d\nData de nascimento: %s\nEspecialidade: %s\nTelefone: %s\n",
        medico->nome, medico->crm, medico->data_nascimento,
        medico->especialidade, medico->telefone);
}

void gerarRelatorioMedicos(int filtro, const char *especialidade, int anoNascimento) {
    FILE *arquivo = fopen("arquivo.bin", "rb");
    if (arquivo == NULL) {
        printf("\nArquivo nao encontrado ou nao pode ser aberto.\n");
        return;
    }

    Medico *medicos = NULL;
    size_t total = 0;
    size_t capacidade = 0;
    Medico medico;

    while (fread(&medico, sizeof(Medico), 1, arquivo) == 1) {
        int incluir = filtro == 0;

        if (filtro == 1) {
            incluir = strcmp(medico.especialidade, especialidade) == 0;
        } else if (filtro == 2) {
            int ano;
            incluir = sscanf(medico.data_nascimento, "%*2d/%*2d/%4d", &ano) == 1
                && ano == anoNascimento;
        }

        if (!incluir) {
            continue;
        }

        if (total == capacidade) {
            size_t novaCapacidade = capacidade == 0 ? 8 : capacidade * 2;
            Medico *novoVetor = realloc(medicos, novaCapacidade * sizeof(Medico));
            if (novoVetor == NULL) {
                printf("\nErro: nao foi possivel alocar memoria para o relatorio.\n");
                free(medicos);
                fclose(arquivo);
                return;
            }
            medicos = novoVetor;
            capacidade = novaCapacidade;
        }

        medicos[total++] = medico;
    }

    if (ferror(arquivo)) {
        printf("\nErro ao ler os dados dos medicos.\n");
        free(medicos);
        fclose(arquivo);
        return;
    }
    fclose(arquivo);

    if (total == 0) {
        printf("\nNenhum medico encontrado para este relatorio.\n");
        free(medicos);
        return;
    }

    qsort(medicos, total, sizeof(Medico), compararMedicosPorNome);
    printf("\n=== Relatorio de medicos ===\n");
    for (size_t i = 0; i < total; i++) {
        imprimirRelatorioMedico(&medicos[i]);
    }
    free(medicos);
}

void menuRelatorios(void) {
    int opcao;

    do {
        printf("\n=== Relatorios ===\n");
        printf("[1] Todos os medicos (ordem alfabetica)\n");
        printf("[2] Medicos por especialidade\n");
        printf("[3] Medicos por ano de nascimento\n");
        printf("[0] Voltar ao menu principal\n-> ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                gerarRelatorioMedicos(0, NULL, 0);
                break;
            case 2: {
                char especialidade[200];
                printf("Digite a especialidade: ");
                scanf(" %199[^\n]", especialidade);
                gerarRelatorioMedicos(1, especialidade, 0);
                break;
            }
            case 3: {
                int anoNascimento;
                printf("Digite o ano de nascimento: ");
                scanf("%d", &anoNascimento);
                gerarRelatorioMedicos(2, NULL, anoNascimento);
                break;
            }
            case 0:
                break;
            default:
                printf("\nOpcao invalida.\n");
        }
    } while (opcao != 0);
}


//Funcao principal do programa
void menuPrincipal() {

    int op;
    Medico medico;

    do{
        printf("===========================================\n");
        printf("=== SISTEMA DE GERENCIAMENTO DE MEDICOS ===\n\n");
        printf("-> Equipe: Eris, Abner e Emanuele.\n");
        printf("===========================================\n\n");

        printf("Escolha uma operacao: ");
        printf("\n[1] Cadastrar medicos");
        printf("\n[2] Listar medicos");
        printf("\n[3] Buscar medico");
        printf("\n[4] Alterar registro de medico");
        printf("\n[5] Relatorios");
        printf("\n[0] Sair\n-> ");
        scanf("%d", &op);

        switch(op){
            case 1:
                cadastroMedico(&medico);
                break;
            case 2:
                listarMedico();
                break;
            case 3:
            {
                int crmBusca;
                printf("\nDigite o CRM do medico: ");
                scanf("%d", &crmBusca);
                buscarMedico(crmBusca);
                break;
            }
            case 4:
            {
                int crmAlterar;
                printf("\nDigite o CRM do medico que deseja alterar: ");
                scanf("%d", &crmAlterar);
                alterarRegistroMedico(crmAlterar);
                break;
            }
            case 5:
                menuRelatorios();
                break;
            case 0:
                break;
        }

    } while (op != 0);

}

// FUNCAO PRINCIPAL MAIN
int main(){


    menuPrincipal();

    return 0;
}
