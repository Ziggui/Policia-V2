#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

void salvar_dados_viaturas(no_viatura_t *viatura);
void salvar_dados_ocorrencias(no_ocorrencia_t *ocorrencia);

void ler_dados_viaturas(controle_lista_viaturas_t *controle);
void ler_dados_ocorrencias(controle_lista_ocorrencias_t *controle);

void exportar_dados_viaturas_csv(no_viatura_t *lista);
void exportar_dados_viaturas_txt(no_viatura_t *lista);
void exportar_dados_viaturas_html(no_viatura_t *lista);

void exportar_dados_ocorrencias_csv(no_ocorrencia_t *lista);
void exportar_dados_ocorrencias_txt(no_ocorrencia_t *lista);
void exportar_dados_ocorrencias_html(no_ocorrencia_t *lista);

#endif
