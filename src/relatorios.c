#include "../include/relatorios.h"
#include "../include/utils.h"
#include <stdio.h>
#include <string.h>

static int data_para_numero(data_t d)
{
    return d.ano * 10000 + d.mes * 100 + d.dia;
}

// Mostrar dados
void mostrar_dados_viaturas(viatura_t viatura, FILE *fp)
{
    fprintf(fp, "Codigo do Veiculo-----------: %i\n", viatura.id);
    fprintf(fp, "Tipo do Veiculo-------------: %s\n", viatura.tipo);
    fprintf(fp, "Fabricante do Veiculo-------: %s\n", viatura.fabricante);
    fprintf(fp, "Modelo do Veiculo-----------: %s\n", viatura.modelo);
    fprintf(fp, "Ano de Fabricação-----------: %i\n", viatura.ano_fabricacao);
    fprintf(fp, "Valor do Veiculo------------: %.2f\n", viatura.valor);
    fprintf(fp, "Situacao do Veiculo---------: %s\n", mostrar_status_viatura(viatura));
    fprintf(fp, "\n");
}

void mostrar_dados_ocorrencias(ocorrencia_t ocorrencia, FILE *fp)
{
    fprintf(fp, "Codigo da Ocorrencia------------: %i\n", ocorrencia.codigo_bo);
    fprintf(fp, "Tipo da Ocorrencia--------------: %s\n", ocorrencia.tipo);
    fprintf(fp, "Data da Ocorrencia--------------: %02i/%02i/%i\n",
            ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
    fprintf(fp, "Nome do Registrado--------------: %s\n", ocorrencia.nome);
    fprintf(fp, "Situação da Ocorrencia----------: %s\n", mostrar_status_ocorrencia(ocorrencia));

    if (ocorrencia.codigo_viatura > 0)
        fprintf(fp, "Codigo da Viatura Responsavel---: %i\n", ocorrencia.codigo_viatura);
    else
        fprintf(fp, "Codigo da Viatura Responsavel---: NENHUMA\n");

    fprintf(fp, "\n");
}

//função para perguntar se sera na tela ou arquivo csv
static void imprimir_viatura(viatura_t v, FILE *fp)
{
    if (fp == stdout) {
        mostrar_dados_viaturas(v, fp);
        return;
    }

    if (ftell(fp) == 0)   // cabeçalho 
        fprintf(fp, "ID;Tipo;Fabricante;Modelo;Ano de Fabricação;Valor;Status\n");

    char valor[64];
    snprintf(valor, sizeof(valor), "%.2f", v.valor);

    char *ponto = strchr(valor, '.');
    if (ponto) *ponto = ',';  

    fprintf(fp, "%i;\"%s\";\"%s\";\"%s\";%i;%s;%s\n", v.id, v.tipo, v.fabricante,
            v.modelo, v.ano_fabricacao, valor, mostrar_status_viatura(v));
}

static void imprimir_ocorrencia(ocorrencia_t o, FILE *fp)
{
    if (fp == stdout) {
        mostrar_dados_ocorrencias(o, fp);
        return;
    }

    if (ftell(fp) == 0)
        fprintf(fp, "Código;Tipo;Data;Registrado por;Status;Viatura\n");

    fprintf(fp, "%i;\"%s\";%02d/%02d/%d;\"%s\";%s;%i\n", o.codigo_bo, o.tipo,
            o.data.dia, o.data.mes, o.data.ano, o.nome,
            mostrar_status_ocorrencia(o), o.codigo_viatura);
}

// Relatórios de viaturas
void listar_viaturas(no_viatura_t *lista, FILE *fp)
{
    if (!lista) {
        fprintf(fp, "Nenhuma viatura cadastrada.\n");
        return;
    }

    while (lista != NULL) {
        imprimir_viatura(lista->viatura, fp);
        lista = lista->prox;
    }
}

void listar_viaturas_recursiva(no_viatura_t *lista, FILE *fp)
{
    if (!lista) {
        fprintf(fp, "Nenhuma viatura cadastrada.\n");
        return;
    }

    imprimir_viatura(lista->viatura, fp);

    if (lista->prox) listar_viaturas_recursiva(lista->prox, fp);
}

void listar_viaturas_ativas(no_viatura_t *lista, FILE *fp)
{
    int qtd = 0;

    while (lista != NULL) {
        if (lista->viatura.status) {
            imprimir_viatura(lista->viatura, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma viatura ativa.\n");
}

void listar_viaturas_por_modelo(no_viatura_t *lista, const char *modelo, FILE *fp)
{
    int qtd = 0;

    while (lista != NULL) {
        if (!strcmp(modelo, lista->viatura.modelo)) {
            imprimir_viatura(lista->viatura, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma viatura do modelo %s.\n", modelo);
}

// Relatórios de ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista, FILE *fp)
{
    if (!lista) {
        fprintf(fp, "Nenhuma ocorrência cadastrada.\n");
        return;
    }

    while (lista != NULL) {
        imprimir_ocorrencia(lista->ocorrencia, fp);
        lista = lista->prox;
    }
}

void listar_ocorrencias_por_status(no_ocorrencia_t *lista, bool status, FILE *fp)
{
    int qtd = 0;

    while (lista != NULL) {
        if (lista->ocorrencia.status == status) {
            imprimir_ocorrencia(lista->ocorrencia, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma ocorrência encontrada.\n");
}

void listar_ocorrencias_por_tipo(no_ocorrencia_t *lista, const char *tipo, FILE *fp)
{
    int qtd = 0;

    while (lista != NULL) {
        if (!strcmp(tipo, lista->ocorrencia.tipo)) {
            imprimir_ocorrencia(lista->ocorrencia, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma ocorrência do tipo %s.\n", tipo);
}

// Relatórios de atendimento
void listar_atendidas_por_viatura(no_ocorrencia_t *lista, int id_viatura, FILE *fp)
{
    int qtd = 0;

    while (lista != NULL) {
        if (!lista->ocorrencia.status && lista->ocorrencia.codigo_viatura == id_viatura) {
            imprimir_ocorrencia(lista->ocorrencia, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma ocorrência atendida por essa viatura.\n");
}

void listar_atendidas_por_tipo(no_ocorrencia_t *lista, const char *tipo, FILE *fp)
{
    int qtd = 0;

    while (lista != NULL) {
        if (!lista->ocorrencia.status && !strcmp(tipo, lista->ocorrencia.tipo)) {
            imprimir_ocorrencia(lista->ocorrencia, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma ocorrência atendida do tipo %s.\n", tipo);
}

void listar_atendidas_por_data(no_ocorrencia_t *lista, data_t inicio, data_t fim, FILE *fp)
{
    int start = data_para_numero(inicio);
    int end  = data_para_numero(fim);
    int qtd = 0;

    while (lista != NULL) {
        int d = data_para_numero(lista->ocorrencia.data);

        if (!lista->ocorrencia.status && d >= start && d <= end) {
            imprimir_ocorrencia(lista->ocorrencia, fp);
            qtd++;
        }
        lista = lista->prox;
    }

    if (!qtd) fprintf(fp, "Nenhuma ocorrência atendida nesse intervalo.\n");
}
