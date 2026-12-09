//Bibliotecas principais
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

//Estrutura principal do programa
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

//Opcao 01
void cadastroMedico(Medico *medico){

    printf("Digite o CRM do médico: ");
    scanf("%d", &medico->crm);

    if(crm_existe(medico->crm)) {
        printf("\nEsse CRM j est cadastrado!\n");
        return;
    }

    printf("Nome: ");
    scanf(" %[^\n]", medico->nome);

    printf("Data de nascimento: ");
    scanf(" %11s", medico->data_nascimento);

    printf("Especialidade: ");
    scanf(" %[^\n]", medico->especialidade);

    printf("Telefone: ");
    scanf(" %29s", medico->telefone);

    FILE *arquivo = fopen("arquivo.bin", "ab");
    if(arquivo!=NULL){
        printf("\nArquivo aberto com sucesso!\n");
    } else {
        printf("\nErro: O arquivo não foi aberto.\n");
        system("pause");
        exit (0);
    }

    fwrite(medico, sizeof(Medico), 1, arquivo);
    fclose(arquivo);

    printf("\nMédico cadastrado com sucesso! \n");
}

//opcao 02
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
        printf("\nNenhum médico cadastrado ou erro ao abrir o arquivo.\n");
        return;
    }

    Medico m;
    while (fread(&m, sizeof(Medico), 1, arquivo) == 1) {
        if (m.crm == crm) {
            printf("\n=== Médico encontrado ===\n");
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
    printf("\nMédico não encontrado.\n");
}

//Funcao principal do programa
void menuPrincipal() {

    int op;
    Medico medico;
    
    do{
        printf("===========================================\n");
        printf("=== SISTEMA DE GERENCIAMENTO DE MÉDICOS ===\n\n");
        printf("-> Equipe: Eris, Abner e Emanuele.\n");
        printf("===========================================\n\n");

        printf("Escolha uma opçãoo: ");
        printf("\n[1] Cadastrar médico"); //Manu
        printf("\n[2] Listar médicos"); //Manu
        printf("\n[3] Buscar médico"); //Eris
        printf("\n[4] Alterar registro de médico"); //Eris
        printf("\n[5] Relatórios"); //Eris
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
                printf("\nDigite o CRM do médico: ");
                scanf("%d", &crmBusca);
                buscarMedico(crmBusca);
                break;
            }
            case 4:
                //Funcao da opcao 04
                break;
            case 5:
                //Funcao da opcao 05
                break; 
            case 0:
                break;
        }
        
    } while (op != 0);

}

// FUNCAO PRINCIPAL MAIN
int main(){
    setlocale(LC_ALL, "Portuguese_Brazil");

    menuPrincipal();
    
    return 0;
}