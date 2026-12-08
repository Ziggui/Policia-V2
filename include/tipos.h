#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>
#include <stdint.h>

#define T_STR   100

#define ON      1
#define OFF     0

typedef char string[T_STR];

// Datas
typedef struct data {
    uint8_t  dia;
    uint8_t  mes;
    uint16_t ano;       // uint8_t só vai até 255, não cabe 2026
} data_t;

// Viaturas
typedef struct viatura {
    int id;             // gerado automaticamente
    string tipo;
    string fabricante;
    string modelo;
    int ano_fabricacao;
    float valor;
    bool status;        // true = ativa, false = inativa (baixa)
} viatura_t;

// Ocorrências
typedef struct ocorrencia {
    int codigo_bo;      // gerado automaticamente
    string tipo;
    data_t data;
    string nome;        // quem registrou
    bool status;        // true = em andamento, false = atendida
    int codigo_viatura; // 0 = nenhuma viatura designada ainda
} ocorrencia_t;

// Nó das Viaturas
typedef struct no_viatura {
    viatura_t viatura;
    struct no_viatura *prox;
} no_viatura_t;

// Nó das Ocorrências
typedef struct no_ocorrencia {
    ocorrencia_t ocorrencia;
    struct no_ocorrencia *prox;
} no_ocorrencia_t;

// Controle da lista de viaturas
typedef struct controle_lista_viaturas {
    no_viatura_t *primeiro;
    no_viatura_t *ultimo;
} controle_lista_viaturas_t;

// Controle da lista de ocorrências
typedef struct controle_lista_ocorrencias {
    no_ocorrencia_t *primeiro;
    no_ocorrencia_t *ultimo;
} controle_lista_ocorrencias_t;

#endif
