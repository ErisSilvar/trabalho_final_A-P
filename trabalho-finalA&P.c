#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int crm;
    char nome[200];
    char data_nascimento[12];
    char especialidade[200];
    char telefone[30];
}Medico;

void cadastroMedico(Medico *medico, FILE *arquivo){
    medico->crm = 1234;
    fwrite(medico, sizeof(Medico), 1, arquivo);

}

void menuPrincipal() {

    FILE *arquivo;
    
    arquivo = fopen("arquivo.bin", "wb");
    int op;

    Medico medico;
    
    do{
        printf("===========================================\n");
        printf("=== SISTEMA DE GERENCIAMENTO DE MÉDICOS ===\n\n");
        printf("-> Equipe: Eris, Abner e Emanuele.\n");
        printf("===========================================\n\n");

        printf("Escolha uma opção: ");
        printf("\n[1] Cadastrar médico");
        printf("\n[2] Listar médicos");
        printf("\n[3] Buscar médico");
        printf("\n[4] Alterar médico");
        printf("\n[5] Excluir médico");
        printf("\n[6] Relatórios");
        printf("\n[0] Sair\n-> ");
        scanf("%d", &op);

        switch(op){
            case 1:
                cadastroMedico(&medico, arquivo);
                break;
            case 2:
                
            case 3:
                
            case 4:
                
            case 5:
                
            case 6:
                
            case 0:
                break;
        }
        
    } while (op != 0);

}


int main(){
    menuPrincipal();
    return 0;
}
