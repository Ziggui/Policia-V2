#include "../include/utils.h"
#include "../include/config.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>

void limpar_tela(void)
{
    system("clear");
}

// Cria as pastas dos arquivos .bin e dos relatórios, se ainda não existirem
void garantir_pastas(void)
{
    mkdir(PASTA_ARQUIVOS, 0755);
    mkdir(PASTA_RELATORIOS, 0755);
}

void formatar_maiuscula(char *str)
{
    size_t tam = strlen(str);

    for (size_t i = 0; i < tam; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void retirar_enter(char *str)
{
    str[strcspn(str, "\n")] = '\0';
}

const char *mostrar_status_viatura(viatura_t viatura)
{
    if (viatura.status == true)
        return STATUS_VIATURA_ATIVO;

    return STATUS_VIATURA_INATIVO;
}

const char *mostrar_status_ocorrencia(ocorrencia_t ocorrencia)
{
    if (ocorrencia.status == true)
        return STATUS_OCORRENCIA_ATIVO;

    return STATUS_OCORRENCIA_INATIVO;
}

void mostrar_mensagem(const char *mensagem)
{
    char lixo[T_STR];

    printf("\n*** %s ***\n", mensagem);
    fgets(lixo, T_STR, stdin);
}

// Lê um número inteiro; repete até o usuário digitar algo válido
int ler_inteiro(const char *prompt)
{
    char buf[T_STR];
    char *fim;

    while (1) {
        printf("%s", prompt);

        if (!fgets(buf, T_STR, stdin)) return 0;   // fim da entrada

        long valor = strtol(buf, &fim, 10);

        if (fim != buf && (*fim == '\n' || *fim == '\0'))
            return (int)valor;

        printf("Valor inválido! Digite um número inteiro.\n");
    }
}

// Lê um número real; aceita vírgula ou ponto como separador decimal
float ler_float(const char *prompt)
{
    char buf[T_STR];
    char *fim;

    while (1) {
        printf("%s", prompt);

        if (!fgets(buf, T_STR, stdin)) return 0;

        for (char *p = buf; *p; p++) {
            if (*p == ',') *p = '.';
        }

        float valor = strtof(buf, &fim);

        if (fim != buf && (*fim == '\n' || *fim == '\0'))
            return valor;

        printf("Valor inválido! Digite um número (ex.: 85000.50).\n");
    }
}

// Lê um texto não vazio, já convertido para maiúsculas
void ler_texto(const char *prompt, char *destino)
{
    do {
        printf("%s", prompt);

        if (!fgets(destino, T_STR, stdin)) {
            destino[0] = '\0';
            return;
        }

        retirar_enter(destino);

        if (destino[0] == '\0')
            printf("O campo não pode ficar vazio!\n");

    } while (destino[0] == '\0');

    formatar_maiuscula(destino);
}

static int dias_no_mes(int mes, int ano)
{
    static const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0))
        return 29;

    return dias[mes - 1];
}

data_t ler_data(const char *titulo)
{
    data_t data;
    int dia, mes, ano;
    bool ok;

    printf("%s\n", titulo);

    do {
        dia = ler_inteiro("Dia.: ");
        mes = ler_inteiro("Mês.: ");
        ano = ler_inteiro("Ano.: ");

        ok = ano >= 1900 && ano <= 2100 &&
             mes >= 1 && mes <= 12 &&
             dia >= 1 && dia <= dias_no_mes(mes, ano);

        if (!ok) printf("Data inválida! Tente novamente.\n");

    } while (!ok);

    data.dia = (uint8_t)dia;
    data.mes = (uint8_t)mes;
    data.ano = (uint16_t)ano;

    return data;
}
