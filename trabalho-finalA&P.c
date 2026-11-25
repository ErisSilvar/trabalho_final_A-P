#include <stdio.h>
#include <stdlib.h>

void menuPrincipal() {
    int op;
    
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
        
    } while (op != 0);

}

int main(){
    menuPrincipal();
    return 0;
}
