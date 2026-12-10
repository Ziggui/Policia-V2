#include "../include/utils.h"
#include "../include/config.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

void limpar_tela(void)
{
    system("clear");
}

// descarta o resto da linha digitada
void limpar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void retirar_enter(char *str)
{
    *(str+strlen(str)-1) = '\0';
}

void formatar_maiuscula(char *str)
{
    for (; *str != '\0'; str++) {
        *str = toupper((unsigned char)*str);
    }
}

data_t ler_data(const char *titulo)
{
    data_t d;
    int max;
    bool ok;

    do {
        printf("%s (dd/mm/aaaa): ", titulo);
        d = (data_t){0, 0, 0};
        scanf("%d/%d/%d", &d.dia, &d.mes, &d.ano);
        limpar_buffer();

        max = 31;
        if (d.mes == 4 || d.mes == 6 || d.mes == 9 || d.mes == 11) max = 30;
        if (d.mes == 2) max = (d.ano % 4 == 0 && d.ano % 100 != 0) || d.ano % 400 == 0 ? 29 : 28;

        ok = d.ano >= 1900 && d.ano <= 2100 && d.mes >= 1 && d.mes <= 12 && d.dia >= 1 && d.dia <= max;
        if (!ok) printf("Data inválida! Tente novamente.\n");
    } while (!ok && !feof(stdin));

    return d;
}

const char *mostrar_status_viatura(viatura_t viatura)
{
    return viatura.status ? STATUS_VIATURA_ATIVO : STATUS_VIATURA_INATIVO;
}

const char *mostrar_status_ocorrencia(ocorrencia_t ocorrencia)
{
    return ocorrencia.status ? STATUS_OCORRENCIA_ATIVO : STATUS_OCORRENCIA_INATIVO;
}

void mostrar_mensagem(const char *mensagem)
{
    printf("\n*** %s ***\n", mensagem);
    limpar_buffer();
}

FILE *abrir_saida(void)
{
    int opc = 0;
    string nome = "";
    char caminho[2 * T_STR];

    printf("1.Tela  2.Arquivo CSV: ");
    scanf("%d", &opc);
    limpar_buffer();

    if (opc == 1) return stdout;

    if (opc != 2) {
        printf("Opção inválida!\n");
        return NULL;
    }

    printf("Nome do arquivo (sem .csv): ");
    fgets(nome, T_STR, stdin);
    retirar_enter(nome);

    if (nome[0] == '\0') {
        printf("Nome inválido!\n");
        return NULL;
    }

    snprintf(caminho, sizeof(caminho), "%s/%s.csv", PASTA_RELATORIOS, nome);

    FILE *fp = fopen(caminho, "w");
    if (!fp) printf("Erro ao criar o arquivo!\n");
    else printf("Relatório salvo em %s\n", caminho);

    return fp;
}

void fechar_saida(FILE *fp)
{
    if (fp && fp != stdout) fclose(fp);
}
