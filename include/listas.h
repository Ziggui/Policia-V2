#ifndef LISTAS_H
#define LISTAS_H

#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas);
void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias);

// Ids sequenciais automáticos
int proximo_id_viatura(no_viatura_t *lista);
int proximo_codigo_ocorrencia(no_ocorrencia_t *lista);

// Criar o dado
viatura_t criar_nova_viatura(int id);
ocorrencia_t criar_nova_ocorrencia(int codigo_bo);

// Criar o nó
no_viatura_t *criar_novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia);

// Inserir nó na lista
void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura);
void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *controle, no_ocorrencia_t *no_ocorrencia);

// Exclução
bool excluir_ocorrencia(controle_lista_ocorrencias_t *controle, int codigo_bo);
bool excluir_viatura(controle_lista_viaturas_t *controle, int id);
int contar_ocorrencias_da_viatura(no_ocorrencia_t *lista, int id_viatura);


#endif
