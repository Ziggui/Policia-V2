#ifndef CONSULTAS_H
#define CONSULTAS_H

#include "tipos.h"

no_viatura_t *localizar_viatura_por_modelo(const char *modelo, no_viatura_t *lista);
no_viatura_t *localizar_viatura_por_id(int id, no_viatura_t *lista);

no_ocorrencia_t *localizar_ocorrencia_por_tipo(const char *tipo, no_ocorrencia_t *lista);
no_ocorrencia_t *localizar_ocorrencia_por_id(int codigo_bo, no_ocorrencia_t *lista);

#endif
