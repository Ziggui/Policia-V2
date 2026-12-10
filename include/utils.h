#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include "tipos.h"

void criar_pastas(void);
void limpar_tela(void);
void limpar_buffer(void);
void retirar_enter(char *str);
void formatar_maiuscula(char *str);
data_t ler_data(const char *titulo);
const char *mostrar_status_viatura(viatura_t viatura);
const char *mostrar_status_ocorrencia(ocorrencia_t ocorrencia);
void mostrar_mensagem(const char *mensagem);

// Saída dos relatórios: tela ou arquivo
FILE *abrir_saida(void);
void fechar_saida(FILE *fp);

#endif
