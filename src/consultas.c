#include "../include/consultas.h"
#include <stddef.h>

no_viatura_t *localizar_viatura_por_id(int id, no_viatura_t *lista)
{
    for (; lista != NULL; lista = lista->prox) {
        if (lista->viatura.id == id) return lista;
    }

    return NULL;
}

no_ocorrencia_t *localizar_ocorrencia_por_id(int codigo_bo, no_ocorrencia_t *lista)
{
    for (; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.codigo_bo == codigo_bo) return lista;
    }

    return NULL;
}
