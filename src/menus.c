#include "../include/menus.h"
#include "../include/utils.h"
#include <stdio.h>

void titulo()
{
    printf("│─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─│\n");
    printf("│    /###/ /###/ //    // /###/ // /##│ │\n");
    printf("│   //  / //  / //    // //    // // ││ │\n");
    printf("│  /###/ //  / //    // //    // /####│ │\n");
    printf("│ //    //  / //    // //    // //   ││ │\n");
    printf("│//    /###/ /###/ // /###/ // //    ││ │\n");
    printf("│─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─═─│\n");
    printf("Programa desenvolvido por Guilherme Henkels :)\n");
}

int menu_principal()
{
    int opc;
    printf("0=========================================0\n");
    printf("---------------MENU PRINCIPAL--------------\n");
    printf("0=========================================0\n");
    printf("--DIGITE SUA OPÇÃO--\n");
    printf("1.Cadastro de Frota.\n");
    printf("2.Cadastro de Ocorrências.\n");
    printf("3.Atendimento de Ocorrência.\n");
    printf("0.Sair do programa\n");
    printf("===: ");
    scanf("%i", &opc);
    getchar();

    return opc;
}

int menu_viatura()
{
    int opc;
    printf("0=========================================0\n");
    printf("-------CADASTRAMENTO DE VIATURAS-----------\n");
    printf("0=========================================0\n");
    printf("--DIGITE SUA OPÇÃO--\n");
    printf("1.Cadastrar Nova Viatura.\n");
    printf("2.Listar Todas as Viaturas.\n");
    printf("3.Listar Viaturas Ativas.\n");
    printf("4.Listar Viaturas Por Modelo.\n");
    printf("5.Dar Baixa em uma Viatura.\n");
    printf("6.Consultar Viatura por Código.\n");
    printf("7.Exportar Dados.\n");
    printf("8.Excluir Viatura.\n");
    printf("0.Retornar ao Menu Principal.\n");
    printf("===: ");
    scanf("%i", &opc);
    getchar();
    
    return opc;
}

int menu_ocorrencia()
{
    int opc;
    printf("0=========================================0\n");
    printf("-------CADASTRAMENTO DE OCORRENCIA---------\n");
    printf("0=========================================0\n");
    printf("--DIGITE SUA OPÇÃO--\n");
    printf("1.Cadastrar Nova Ocorrencia.\n");
    printf("2.Listar Todas as Ocorrencias.\n");
    printf("3.Listar Ocorrencias Atendidas.\n");
    printf("4.Listar Ocorrencias em andamento.\n");
    printf("5.Consultar Ocorrencia por codigo.\n");
    printf("6.Consultar Ocorrencias por tipo.\n");
    printf("7.Exportar Dados.\n");
    printf("8.Excluir Ocorrencia.\n");
    printf("0.Retornar ao Menu Principal.\n");
    printf("===: ");
    scanf("%i", &opc);
    getchar();
    
    return opc;
}

int menu_atendimento()
{
    int opc;
    printf("0=========================================0\n");
    printf("--------ATENDIMENTO DE OCORRENCIA----------\n");
    printf("0=========================================0\n");
    printf("--DIGITE SUA OPÇÃO--\n");
    printf("1.Atender Ocorrencia em andamento.\n");
    printf("2.Listar ocorrências atendidas por determinada viatura.\n");
    printf("3.Listar ocorrências atendidas por tipo.\n");
    printf("4.Listar ocorrências atendidas por intervalo de data.\n");
    printf("5.Listar Viaturas Ativas.\n");
    printf("6.Listar Ocorrencias\n");        
    printf("0.Retornar ao Menu Principal.\n");
    printf("===: ");
    scanf("%i", &opc);
    getchar();
    
    return opc;
}

int menu_exportacao_dados()
{
    int opc;
    printf("0=========================================0\n");
    printf("-----------EXPORTACAO DE DADOS-------------\n");
    printf("0=========================================0\n");
    printf("1.Exportar para .txt\n");
    printf("2.Exportar para .csv\n");
    printf("3.Exportar para .html\n");
    printf("0.Retornar\n");
    printf("===: ");
    scanf("%i", &opc);
    getchar();
    
    return opc;
}
