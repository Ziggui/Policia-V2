#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "tipos.h"
#include <stdio.h>

// Mostrar dados
void mostrar_dados_viaturas(viatura_t viatura, FILE *fp);
void mostrar_dados_ocorrencias(ocorrencia_t ocorrencia, FILE *fp);

// Relatórios de viaturas
void listar_viaturas(no_viatura_t *lista, FILE *fp);

void listar_viaturas_recursiva(no_viatura_t *lista, FILE *fp);

void listar_viaturas_ativas(no_viatura_t *lista, FILE *fp);
void listar_viaturas_por_modelo(no_viatura_t *lista, const char *modelo, FILE *fp);

// Relatórios de ocorrências
void listar_ocorrencias(no_ocorrencia_t *lista, FILE *fp);
void listar_ocorrencias_por_status(no_ocorrencia_t *lista, bool status, FILE *fp);
void listar_ocorrencias_por_tipo(no_ocorrencia_t *lista, const char *tipo, FILE *fp);

// Relatórios de atendimento (ocorrências atendidas)
void listar_atendidas_por_viatura(no_ocorrencia_t *lista, int id_viatura, FILE *fp);
void listar_atendidas_por_tipo(no_ocorrencia_t *lista, const char *tipo, FILE *fp);
void listar_atendidas_por_data(no_ocorrencia_t *lista, data_t inicio, data_t fim, FILE *fp);

#endif
