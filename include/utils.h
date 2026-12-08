#ifndef UTILS_H
#define UTILS_H

#include "tipos.h"

void limpar_tela(void);
void garantir_pastas(void);
void formatar_maiuscula(char *str);
void retirar_enter(char *str);
const char *mostrar_status_viatura(viatura_t viatura);
const char *mostrar_status_ocorrencia(ocorrencia_t ocorrencia);
void mostrar_mensagem(const char *mensagem);

// Leitura segura (sempre lê a linha inteira com fgets)
int    ler_inteiro(const char *prompt);
float  ler_float(const char *prompt);
void   ler_texto(const char *prompt, char *destino);   // já em maiúsculas
data_t ler_data(const char *titulo);

#endif
