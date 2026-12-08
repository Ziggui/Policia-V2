#include "../include/arquivos.h"
#include "../include/config.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

// Salva os dados
void salvar_dados_viaturas(no_viatura_t *viatura)
{
    FILE *fp = fopen(ARQ_VIATURA, "wb");

    if (!fp) {
        printf("Erro: não foi possível salvar %s\n", ARQ_VIATURA);
        return;
    }

    while (viatura) {
        fwrite(&viatura->viatura, sizeof(viatura_t), 1, fp);
        viatura = viatura->prox;
    }

    fclose(fp);
}

void salvar_dados_ocorrencias(no_ocorrencia_t *ocorrencia)
{
    FILE *fp = fopen(ARQ_OCORRENCIAS, "wb");

    if (!fp) {
        printf("Erro: não foi possível salvar %s\n", ARQ_OCORRENCIAS);
        return;
    }

    while (ocorrencia) {
        fwrite(&ocorrencia->ocorrencia, sizeof(ocorrencia_t), 1, fp);
        ocorrencia = ocorrencia->prox;
    }

    fclose(fp);
}

// Lê os dados
void ler_dados_viaturas(controle_lista_viaturas_t *controle)
{
    FILE *fp = fopen(ARQ_VIATURA, "rb");

    if (!fp) return;

    viatura_t nova_viatura;

    // Percorrer o arquivo binário
    while (fread(&nova_viatura, sizeof(viatura_t), 1, fp) == 1) {
        inserir_no_lista_viatura(controle, criar_novo_no_viatura(nova_viatura));
    }

    fclose(fp);
}

void ler_dados_ocorrencias(controle_lista_ocorrencias_t *controle)
{
    FILE *fp = fopen(ARQ_OCORRENCIAS, "rb");

    if (!fp) return;

    ocorrencia_t nova_ocorrencia;

    // Percorrer o arquivo binário
    while (fread(&nova_ocorrencia, sizeof(ocorrencia_t), 1, fp) == 1) {
        inserir_no_lista_ocorrencia(controle, criar_novo_no_ocorrencia(nova_ocorrencia));
    }

    fclose(fp);
}

// Exportação de dados - Viaturas
void exportar_dados_viaturas_csv(no_viatura_t *lista)
{
    FILE *fp = fopen(VIATURA_CSV, "w");

    if (!fp) return;

    fprintf(fp, "ID;Tipo;Fabricante;Modelo;Ano de Fabricação;Valor;Status\n");

    while (lista) {
        fprintf(fp, "%i;", lista->viatura.id);
        fprintf(fp, "%s;", lista->viatura.tipo);
        fprintf(fp, "%s;", lista->viatura.fabricante);
        fprintf(fp, "%s;", lista->viatura.modelo);
        fprintf(fp, "%i;", lista->viatura.ano_fabricacao);
        fprintf(fp, "%.2f;", lista->viatura.valor);
        fprintf(fp, "%s\n", mostrar_status_viatura(lista->viatura));

        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_viaturas_txt(no_viatura_t *lista)
{
    FILE *fp = fopen(VIATURA_TXT, "w");

    if (!fp) return;

    while (lista) {
        mostrar_dados_viaturas(lista->viatura, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_viaturas_html(no_viatura_t *lista)
{
    FILE *fp = fopen(VIATURA_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>ID</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Fabricante</th>");
    fprintf(fp, "<th>Modelo</th>");
    fprintf(fp, "<th>Ano</th>");
    fprintf(fp, "<th>Valor</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {
        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%i</td>", lista->viatura.id);
        fprintf(fp, "<td>%s</td>", lista->viatura.tipo);
        fprintf(fp, "<td>%s</td>", lista->viatura.fabricante);
        fprintf(fp, "<td>%s</td>", lista->viatura.modelo);
        fprintf(fp, "<td>%i</td>", lista->viatura.ano_fabricacao);
        fprintf(fp, "<td>%.2f</td>", lista->viatura.valor);
        fprintf(fp, "<td>%s</td>", mostrar_status_viatura(lista->viatura));

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}

// Exportação de dados - Ocorrências
void exportar_dados_ocorrencias_csv(no_ocorrencia_t *lista)
{
    FILE *fp = fopen(OCORRENCIAS_CSV, "w");

    if (!fp) return;

    fprintf(fp, "Código;Tipo;Data;Registrado por;Status;Viatura\n");

    while (lista) {
        fprintf(fp, "%i;", lista->ocorrencia.codigo_bo);
        fprintf(fp, "%s;", lista->ocorrencia.tipo);
        fprintf(fp, "%02d/%02d/%d;", lista->ocorrencia.data.dia,
                lista->ocorrencia.data.mes, lista->ocorrencia.data.ano);
        fprintf(fp, "%s;", lista->ocorrencia.nome);
        fprintf(fp, "%s;", mostrar_status_ocorrencia(lista->ocorrencia));
        fprintf(fp, "%i\n", lista->ocorrencia.codigo_viatura);

        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_ocorrencias_txt(no_ocorrencia_t *lista)
{
    FILE *fp = fopen(OCORRENCIAS_TXT, "w");

    if (!fp) return;

    while (lista) {
        mostrar_dados_ocorrencias(lista->ocorrencia, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_ocorrencias_html(no_ocorrencia_t *lista)
{
    FILE *fp = fopen(OCORRENCIAS_HTML, "w");

    if (!fp) return;

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");

    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>");
    fprintf(fp, "<th>Código</th>");
    fprintf(fp, "<th>Tipo</th>");
    fprintf(fp, "<th>Data</th>");
    fprintf(fp, "<th>Registrado por</th>");
    fprintf(fp, "<th>Status</th>");
    fprintf(fp, "<th>Viatura</th>");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");

    fprintf(fp, "<tbody>\n");

    while (lista) {
        fprintf(fp, "<tr>");

        fprintf(fp, "<td>%i</td>", lista->ocorrencia.codigo_bo);
        fprintf(fp, "<td>%s</td>", lista->ocorrencia.tipo);
        fprintf(fp, "<td>%02d/%02d/%d</td>", lista->ocorrencia.data.dia,
                lista->ocorrencia.data.mes, lista->ocorrencia.data.ano);
        fprintf(fp, "<td>%s</td>", lista->ocorrencia.nome);
        fprintf(fp, "<td>%s</td>", mostrar_status_ocorrencia(lista->ocorrencia));
        fprintf(fp, "<td>%i</td>", lista->ocorrencia.codigo_viatura);

        fprintf(fp, "</tr>\n");

        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}
