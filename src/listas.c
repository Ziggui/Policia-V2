#include "../include/listas.h"
#include "../include/utils.h"
#include "../include/config.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas)
{
    viaturas->primeiro = NULL;
    viaturas->ultimo   = NULL;
}

void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias)
{
    ocorrencias->primeiro = NULL;
    ocorrencias->ultimo   = NULL;
}

// Ids sequenciais: percorre a lista e devolve (maior id + 1).
// Funciona mesmo depois de ler os dados do arquivo .bin.
int proximo_id_viatura(no_viatura_t *lista)
{
    int maior = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (lista->viatura.id > maior) maior = lista->viatura.id;
    }

    return maior + 1;
}

int proximo_codigo_ocorrencia(no_ocorrencia_t *lista)
{
    int maior = 0;

    for (; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.codigo_bo > maior) maior = lista->ocorrencia.codigo_bo;
    }

    return maior + 1;
}

// Criar o dado
viatura_t criar_nova_viatura(int id)
{
    viatura_t viatura;
    int ano;
    float valor;

    memset(&viatura, 0, sizeof(viatura_t));

    viatura.id = id;

    printf("Digite o tipo de veículo da viatura.\n");
    ler_texto("===: ", viatura.tipo);

    printf("Digite o fabricante da viatura.\n");
    ler_texto("===: ", viatura.fabricante);

    printf("Digite o modelo da viatura.\n");
    ler_texto("===: ", viatura.modelo);

    printf("Digite o ano de fabricação da viatura.\n");
    do {
        ano = ler_inteiro("===: ");
        if (ano < 1900 || ano > 2100) printf("Ano inválido!\n");
    } while (ano < 1900 || ano > 2100);
    viatura.ano_fabricacao = ano;

    printf("Digite o valor da viatura.\n");
    do {
        valor = ler_float("===: ");
        if (valor < 0) printf("O valor não pode ser negativo!\n");
    } while (valor < 0);
    viatura.valor = valor;

    viatura.status = true;   // Ativa

    printf("\nViatura cadastrada com sucesso! ID: %i :)\n", viatura.id);

    return viatura;
}

ocorrencia_t criar_nova_ocorrencia(int codigo_bo)
{
    ocorrencia_t ocorrencia;

    memset(&ocorrencia, 0, sizeof(ocorrencia_t));

    ocorrencia.codigo_bo = codigo_bo;

    printf("Digite o tipo da ocorrência.\n");
    ler_texto("===: ", ocorrencia.tipo);

    ocorrencia.data = ler_data("Digite a data do ocorrido.");

    printf("Digite o nome da pessoa que está registrando.\n");
    ler_texto("===: ", ocorrencia.nome);

    ocorrencia.status = true;        // Em andamento
    ocorrencia.codigo_viatura = 0;   // Nenhuma viatura designada ainda

    printf("\nOcorrência cadastrada com sucesso! Código: %i :)\n", ocorrencia.codigo_bo);

    return ocorrencia;
}

// Criar o nó
no_viatura_t *criar_novo_no_viatura(viatura_t viatura)
{
    no_viatura_t *novo_no = malloc(sizeof(no_viatura_t));

    if (!novo_no) return NULL;

    novo_no->viatura = viatura;
    novo_no->prox    = NULL;

    return novo_no;
}

no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia)
{
    no_ocorrencia_t *novo_no = malloc(sizeof(no_ocorrencia_t));

    if (!novo_no) return NULL;

    novo_no->ocorrencia = ocorrencia;
    novo_no->prox       = NULL;

    return novo_no;
}

// Inserir nó na lista
void inserir_no_lista_viatura(controle_lista_viaturas_t *controle, no_viatura_t *no_viatura)
{
    if (!no_viatura) return;

    if (!controle->primeiro && !controle->ultimo) {
        controle->primeiro = controle->ultimo = no_viatura;
    }
    else {
        controle->ultimo->prox = no_viatura;
        controle->ultimo = no_viatura;
    }
}

void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *controle, no_ocorrencia_t *no_ocorrencia)
{
    if (!no_ocorrencia) return;

    if (!controle->primeiro && !controle->ultimo) {
        controle->primeiro = controle->ultimo = no_ocorrencia;
    }
    else {
        controle->ultimo->prox = no_ocorrencia;
        controle->ultimo = no_ocorrencia;
    }
}
