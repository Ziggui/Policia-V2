#include "../include/relatorios.h"
#include "../include/utils.h"
#include <stdio.h>
#include <string.h>

// Transforma a data em um número comparável (AAAAMMDD)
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
    fprintf(fp, "Data da Ocorrencia--------------: %02d/%02d/%d\n",
            ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
    fprintf(fp, "Nome do Registrado--------------: %s\n", ocorrencia.nome);
    fprintf(fp, "Situação da Ocorrencia----------: %s\n", mostrar_status_ocorrencia(ocorrencia));

    if (ocorrencia.codigo_viatura > 0)
        fprintf(fp, "Codigo da Viatura Responsavel---: %i\n", ocorrencia.codigo_viatura);
    else
        fprintf(fp, "Codigo da Viatura Responsavel---: NENHUMA\n");

    fprintf(fp, "\n");
}

// Relatórios de viaturas
void listar_viaturas(no_viatura_t *lista)
{
    if (!lista) {
        printf("Nenhuma viatura cadastrada.\n");
        return;
    }

    for (; lista != NULL; lista = lista->prox) {
        mostrar_dados_viaturas(lista->viatura, stdout);
    }
}

void listar_viaturas_ativas(no_viatura_t *lista)
{
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (lista->viatura.status) {
            mostrar_dados_viaturas(lista->viatura, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma viatura ativa.\n");
}

void listar_viaturas_por_modelo(no_viatura_t *lista, const char *modelo)
{
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (!strcmp(modelo, lista->viatura.modelo)) {
            mostrar_dados_viaturas(lista->viatura, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma viatura do modelo %s.\n", modelo);
}

// Relatórios de ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista)
{
    if (!lista) {
        printf("Nenhuma ocorrência cadastrada.\n");
        return;
    }

    for (; lista != NULL; lista = lista->prox) {
        mostrar_dados_ocorrencias(lista->ocorrencia, stdout);
    }
}

// status true = em andamento, false = atendidas
void listar_ocorrencias_por_status(no_ocorrencia_t *lista, bool status)
{
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.status == status) {
            mostrar_dados_ocorrencias(lista->ocorrencia, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma ocorrência encontrada.\n");
}

void listar_ocorrencias_por_tipo(no_ocorrencia_t *lista, const char *tipo)
{
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (!strcmp(tipo, lista->ocorrencia.tipo)) {
            mostrar_dados_ocorrencias(lista->ocorrencia, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma ocorrência do tipo %s.\n", tipo);
}

// Relatórios de atendimento
void listar_atendidas_por_viatura(no_ocorrencia_t *lista, int id_viatura)
{
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (!lista->ocorrencia.status && lista->ocorrencia.codigo_viatura == id_viatura) {
            mostrar_dados_ocorrencias(lista->ocorrencia, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma ocorrência atendida por essa viatura.\n");
}

void listar_atendidas_por_tipo(no_ocorrencia_t *lista, const char *tipo)
{
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (!lista->ocorrencia.status && !strcmp(tipo, lista->ocorrencia.tipo)) {
            mostrar_dados_ocorrencias(lista->ocorrencia, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma ocorrência atendida do tipo %s.\n", tipo);
}

void listar_atendidas_por_data(no_ocorrencia_t *lista, data_t inicio, data_t fim)
{
    int ini = data_para_numero(inicio);
    int fi  = data_para_numero(fim);
    int qtd = 0;

    for (; lista != NULL; lista = lista->prox) {
        int d = data_para_numero(lista->ocorrencia.data);

        if (!lista->ocorrencia.status && d >= ini && d <= fi) {
            mostrar_dados_ocorrencias(lista->ocorrencia, stdout);
            qtd++;
        }
    }

    if (!qtd) printf("Nenhuma ocorrência atendida nesse intervalo.\n");
}
