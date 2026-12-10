#include <stdio.h>
#include "../include/menus.h"
#include "../include/listas.h"
#include "../include/utils.h"
#include "../include/arquivos.h"
#include "../include/relatorios.h"
#include "../include/consultas.h"
#include "../include/config.h"

int main(void)
{
    controle_lista_viaturas_t lista_viaturas;
    controle_lista_ocorrencias_t lista_ocorrencias;

    // Menus
    int opc_menu_principal, opc_menu_viaturas, opc_menu_ocorrencias;
    int opc_menu_atendimento, opc_menu_exportacao;

    // Auxiliares
    int id_viatura, codigo_bo;
    string modelo, tipo;
    data_t data_inicio, data_fim;
    int confirma;
    FILE *saida;
    no_viatura_t *viatura = NULL;
    no_ocorrencia_t *ocorrencia = NULL;

    // Inicializar as listas
    inicializar_lista_viaturas(&lista_viaturas);
    inicializar_lista_ocorrencias(&lista_ocorrencias);

    // Ler dados dos arquivos binários
    ler_dados_viaturas(&lista_viaturas);
    ler_dados_ocorrencias(&lista_ocorrencias);

    limpar_tela();
    titulo();
    mostrar_mensagem("Pressione ENTER para iniciar");

    do {
        limpar_tela();
        opc_menu_principal = menu_principal();

        switch (opc_menu_principal) {
//Viaturas
            case 1: do {
                        limpar_tela();
                        opc_menu_viaturas = menu_viatura();

                        switch (opc_menu_viaturas) {
                            case 1: /*Cadastrar*/
                                    limpar_tela();

                                    viatura = criar_novo_no_viatura(criar_nova_viatura(proximo_id_viatura(lista_viaturas.primeiro)));

                                    if (!viatura){
                                        printf("Erro de memória ao cadastrar a viatura!\n");
                                    }
                                    else inserir_no_lista_viatura(&lista_viaturas, viatura);

                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 2: /*Listar todas*/
                                    /* 
                                    Forma Normal
                                    limpar_tela();

                                    saida = abrir_saida();

                                    if (saida) {
                                        listar_viaturas(lista_viaturas.primeiro, saida);
                                    }
                                    fechar_saida(saida);

                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break; */

                                    limpar_tela();
                                    saida = abrir_saida();
                                    if (saida) {
                                        listar_viaturas_recursiva(lista_viaturas.primeiro, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 3: /*Listar ativas*/
                                    limpar_tela();

                                    saida = abrir_saida();

                                    if (saida) {
                                        listar_viaturas_ativas(lista_viaturas.primeiro, saida);
                                    }
                                    fechar_saida(saida);

                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 4: /*Listar por modelo*/
                                    limpar_tela();

                                    printf("Modelo a ser localizado? ");
                                    fgets(modelo, T_STR, stdin);
                                    retirar_enter(modelo);
                                    formatar_maiuscula(modelo);
                                    saida = abrir_saida();
                                    if (saida){
                                        listar_viaturas_por_modelo(lista_viaturas.primeiro, modelo, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 5: /*Dar baixa*/
                                    limpar_tela();
                                    printf("Código da viatura para dar baixa? ");
                                    id_viatura = -1;
                                    scanf("%i", &id_viatura);
                                    limpar_buffer();
                                    viatura = localizar_viatura_por_id(id_viatura, lista_viaturas.primeiro);
                                    if (!viatura){
                                        printf("Viatura não encontrada!\n");
                                    }
                                    else if (!viatura->viatura.status){
                                        printf("Essa viatura já está inativa!\n");
                                    }
                                    else {
                                        viatura->viatura.status = false;
                                        printf("Baixa realizada com sucesso!\n");
                                    }
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 6: /*Consultar por código*/
                                    limpar_tela();
                                    printf("Código da viatura? ");
                                    id_viatura = -1;
                                    scanf("%i", &id_viatura);
                                    limpar_buffer();
                                    viatura = localizar_viatura_por_id(id_viatura, lista_viaturas.primeiro);
                                    if (!viatura){
                                        printf("Viatura não encontrada!\n");
                                    }
                                    else
                                        mostrar_dados_viaturas(viatura->viatura, stdout);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 7: /*Exportar*/
                                    do {
                                        limpar_tela();
                                        opc_menu_exportacao = menu_exportacao_dados();

                                        switch (opc_menu_exportacao) {
                                            case 1: exportar_dados_viaturas_txt(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Exportado para " VIATURA_TXT);
                                                    break;

                                            case 2: exportar_dados_viaturas_csv(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Exportado para " VIATURA_CSV);
                                                    break;

                                            case 3: exportar_dados_viaturas_html(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Exportado para " VIATURA_HTML);
                                                    break;
                                        }

                                    } while (opc_menu_exportacao != 0);
                                    break;

                            case 8: /*Excluir*/
                                    limpar_tela();
                                    printf("Código da viatura para excluir? ");
                                    id_viatura = -1;
                                    scanf("%i", &id_viatura);
                                    limpar_buffer();

                                    viatura = localizar_viatura_por_id(id_viatura, lista_viaturas.primeiro);
                                    if (!viatura){
                                        printf("Viatura não encontrada!\n");
                                    }
                                    else {
                                    int qtd = contar_ocorrencias_da_viatura(lista_ocorrencias.primeiro, id_viatura);

                                    mostrar_dados_viaturas(viatura->viatura, stdout);

                                    if (qtd > 0) {
                                        printf("Não é possível excluir: há %i ocorrência(s) atrelada(s) a essa viatura.\n", qtd);
                                        printf("Exclua cada uma no menu de Ocorrências e tente novamente.\n\n");
                                        listar_atendidas_por_viatura(lista_ocorrencias.primeiro, id_viatura, stdout);
                                    }
                                    else {
                                        printf("Confirmar exclusão? (1 = Sim, 0 = Não) ");
                                        confirma = -1;
                                        scanf("%d", &confirma);
                                        limpar_buffer();

                                        if (confirma == 1) {
                                            excluir_viatura(&lista_viaturas, id_viatura);
                                            printf("Viatura excluída com sucesso!\n");
                                        }
                                        else
                                            printf("Exclusão cancelada.\n");
                                        }
                                    }
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                                    
                            case 0: break;

                            default: mostrar_mensagem("Opção inválida! Pressione ENTER para continuar");
                        }

                    } while (opc_menu_viaturas != 0);
                    break;
//Ocorrências
            case 2: do {
                        limpar_tela();
                        opc_menu_ocorrencias = menu_ocorrencia();

                        switch (opc_menu_ocorrencias) {
                            case 1: /*Cadastrar*/
                                    limpar_tela();
                                    ocorrencia = criar_novo_no_ocorrencia(criar_nova_ocorrencia(proximo_codigo_ocorrencia(lista_ocorrencias.primeiro)));
                                    if (!ocorrencia){
                                         printf("Erro de memória ao cadastrar a ocorrência!\n");
                                    }
                                    else inserir_no_lista_ocorrencia(&lista_ocorrencias, ocorrencia);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 2: /*Listar todas*/
                                    limpar_tela();
                                    saida = abrir_saida();
                                    if (saida){ 
                                        listar_ocorrencias(lista_ocorrencias.primeiro, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 3: /*Listar atendidas*/
                                    limpar_tela();
                                    saida = abrir_saida();
                                    if (saida){
                                        listar_ocorrencias_por_status(lista_ocorrencias.primeiro, false, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 4: /*Listar em andamento*/
                                    limpar_tela();
                                    saida = abrir_saida();
                                    if (saida){
                                         listar_ocorrencias_por_status(lista_ocorrencias.primeiro, true, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 5: /*Consultar por código*/
                                    limpar_tela();
                                    printf("Código da ocorrência? ");
                                    codigo_bo = -1;
                                    scanf("%i", &codigo_bo);
                                    limpar_buffer();
                                    ocorrencia = localizar_ocorrencia_por_id(codigo_bo, lista_ocorrencias.primeiro);
                                    if (!ocorrencia){
                                        printf("Ocorrência não encontrada!\n");
                                    }
                                    else
                                        mostrar_dados_ocorrencias(ocorrencia->ocorrencia, stdout);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 6: /*Consultar por tipo*/
                                    limpar_tela();
                                    printf("Tipo da ocorrência? ");
                                    fgets(tipo, T_STR, stdin);
                                    retirar_enter(tipo);
                                    formatar_maiuscula(tipo);
                                    saida = abrir_saida();
                                    if (saida){ 
                                        listar_ocorrencias_por_tipo(lista_ocorrencias.primeiro, tipo, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 7: /*Exportar*/
                                    do {
                                        limpar_tela();
                                        opc_menu_exportacao = menu_exportacao_dados();

                                        switch (opc_menu_exportacao) {
                                            case 1: exportar_dados_ocorrencias_txt(lista_ocorrencias.primeiro);
                                                    mostrar_mensagem("Exportado para " OCORRENCIAS_TXT);
                                                    break;

                                            case 2: exportar_dados_ocorrencias_csv(lista_ocorrencias.primeiro);
                                                    mostrar_mensagem("Exportado para " OCORRENCIAS_CSV);
                                                    break;

                                            case 3: exportar_dados_ocorrencias_html(lista_ocorrencias.primeiro);
                                                    mostrar_mensagem("Exportado para " OCORRENCIAS_HTML);
                                                    break;
                                        }

                                    } while (opc_menu_exportacao != 0);
                                    break;

                            case 8: /*Excluir*/
                                    limpar_tela();
                                    printf("Código da ocorrência para excluir? ");
                                    codigo_bo = -1;
                                    scanf("%i", &codigo_bo);
                                    limpar_buffer();
                                    ocorrencia = localizar_ocorrencia_por_id(codigo_bo, lista_ocorrencias.primeiro);
                                    if (!ocorrencia)
                                        printf("Ocorrência não encontrada!\n");
                                    else {
                                        mostrar_dados_ocorrencias(ocorrencia->ocorrencia, stdout);

                                        printf("Confirmar exclusão? (1 = Sim, 0 = Não) ");
                                        confirma = -1;
                                        scanf("%i", &confirma);
                                        limpar_buffer();

                                        if (confirma == 1) {
                                            excluir_ocorrencia(&lista_ocorrencias, codigo_bo);
                                            printf("Ocorrência excluída com sucesso!\n");
                                        }
                                        else
                                            printf("Exclusão cancelada.\n");
                                    }
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 0: break;

                            default: mostrar_mensagem("Opção inválida! Pressione ENTER para continuar");
                        }

                    } while (opc_menu_ocorrencias != 0);
                    break;
//Atendimento
            case 3: do {
                        limpar_tela();
                        opc_menu_atendimento = menu_atendimento();

                        switch (opc_menu_atendimento) {
                            case 1: /*Atender ocorrência em andamento*/
                                    limpar_tela();
                                    printf("Código da ocorrência a ser atendida? ");
                                    codigo_bo = -1;
                                    scanf("%i", &codigo_bo);
                                    limpar_buffer();
                                    ocorrencia = localizar_ocorrencia_por_id(codigo_bo, lista_ocorrencias.primeiro);

                                    if (!ocorrencia) {
                                        printf("Ocorrência não encontrada!\n");
                                    }
                                    else if (!ocorrencia->ocorrencia.status) {
                                        printf("Essa ocorrência já foi atendida!\n");
                                    }
                                    else {
                                        printf("Código da viatura que vai atender? ");
                                        id_viatura = -1;
                                        scanf("%i", &id_viatura);
                                        limpar_buffer();
                                        viatura = localizar_viatura_por_id(id_viatura, lista_viaturas.primeiro);

                                        if (!viatura) {
                                            printf("Viatura não encontrada!\n");
                                        }
                                        else if (!viatura->viatura.status) {
                                            printf("Essa viatura está inativa!\n");
                                        }
                                        else {
                                            ocorrencia->ocorrencia.codigo_viatura = id_viatura;
                                            ocorrencia->ocorrencia.status = false;   // Atendida
                                            printf("Ocorrência atendida com sucesso!\n");
                                        }
                                    }
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 2: /*Atendidas por viatura*/
                                    limpar_tela();
                                    printf("Código da viatura? ");
                                    id_viatura = -1;
                                    scanf("%i", &id_viatura);
                                    limpar_buffer();
                                    if (!localizar_viatura_por_id(id_viatura, lista_viaturas.primeiro))
                                        printf("Viatura não encontrada!\n");
                                    else {
                                        saida = abrir_saida();
                                        if (saida) listar_atendidas_por_viatura(lista_ocorrencias.primeiro, id_viatura, saida);
                                        fechar_saida(saida);
                                    }
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 3: /*Atendidas por tipo*/
                                    limpar_tela();
                                    printf("Tipo da ocorrência? ");
                                    fgets(tipo, T_STR, stdin);
                                    retirar_enter(tipo);
                                    formatar_maiuscula(tipo);
                                    saida = abrir_saida();
                                    if (saida) listar_atendidas_por_tipo(lista_ocorrencias.primeiro, tipo, saida);
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 4: /*Atendidas por intervalo de data*/
                                    limpar_tela();
                                    data_inicio = ler_data("Data inicial");
                                    data_fim = ler_data("Data final");
                                    saida = abrir_saida();
                                    if (saida) listar_atendidas_por_data(lista_ocorrencias.primeiro, data_inicio, data_fim, saida);
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 5: /*Listar ativas*/
                                    limpar_tela();

                                    saida = abrir_saida();

                                    if (saida) {
                                        listar_viaturas_ativas(lista_viaturas.primeiro, saida);
                                    }
                                    fechar_saida(saida);

                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 6: /*Listar todas*/
                                    limpar_tela();
                                    saida = abrir_saida();
                                    if (saida){ 
                                        listar_ocorrencias(lista_ocorrencias.primeiro, saida);
                                    }
                                    fechar_saida(saida);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 0: break;

                            default: mostrar_mensagem("Opção inválida! Pressione ENTER para continuar");
                        }

                    } while (opc_menu_atendimento != 0);
                    break;

            case 0: break;

            default: mostrar_mensagem("Opção inválida! Pressione ENTER para continuar");
        }

    } while (opc_menu_principal != 0);

    // Salvar dados
    salvar_dados_viaturas(lista_viaturas.primeiro);
    salvar_dados_ocorrencias(lista_ocorrencias.primeiro);

    return 0;
}
