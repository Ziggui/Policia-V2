#include "../include/listas.h"
#include "../include/utils.h"
#include <stdlib.h>
#include <stdio.h>

//aterra os ponteiros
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

//Cria id sequenciais
int proximo_id_viatura(no_viatura_t *lista)
{
    int maior = 0;

    while (lista != NULL) {
        if (lista->viatura.id > maior){
            maior = lista->viatura.id;
        }
        lista = lista->prox;
    }

    return maior + 1;
}

int proximo_codigo_ocorrencia(no_ocorrencia_t *lista)
{
    int maior = 0;

    while (lista != NULL) {
        if (lista->ocorrencia.codigo_bo > maior){
            maior = lista->ocorrencia.codigo_bo;
        }
        lista = lista->prox;
    }

    return maior + 1;
}
// Criar o dado
viatura_t criar_nova_viatura(int id)
{
    viatura_t viatura = {0};

    viatura.id = id;

    printf("Digite o tipo de veículo da viatura.\n===: ");
    fgets(viatura.tipo, T_STR, stdin);
    retirar_enter(viatura.tipo);
    formatar_maiuscula(viatura.tipo);

    printf("Digite o fabricante da viatura.\n===: ");
    fgets(viatura.fabricante, T_STR, stdin);
    retirar_enter(viatura.fabricante);
    formatar_maiuscula(viatura.fabricante);

    printf("Digite o modelo da viatura.\n===: ");
    fgets(viatura.modelo, T_STR, stdin);
    retirar_enter(viatura.modelo);
    formatar_maiuscula(viatura.modelo);

    do {
        printf("Digite o ano de fabricação da viatura.\n===: ");
        viatura.ano_fabricacao = 0;
        scanf("%d", &viatura.ano_fabricacao);
        limpar_buffer();
    } while ((viatura.ano_fabricacao < 1900 || viatura.ano_fabricacao > 2100) && !feof(stdin));

    do {
        printf("Digite o valor da viatura (ex: 85000.50).\n===: ");
        viatura.valor = -1;
        scanf("%f", &viatura.valor);
        limpar_buffer();
    } while (viatura.valor < 0 && !feof(stdin));

    viatura.status = true;   // Ativa

    printf("\nViatura cadastrada com sucesso! ID: %i :)\n", viatura.id);

    return viatura;
}

ocorrencia_t criar_nova_ocorrencia(int codigo_bo)
{
    ocorrencia_t ocorrencia = {0};

    ocorrencia.codigo_bo = codigo_bo;

    printf("Digite o tipo da ocorrência.\n===: ");
    fgets(ocorrencia.tipo, T_STR, stdin);
    retirar_enter(ocorrencia.tipo);
    formatar_maiuscula(ocorrencia.tipo);

    ocorrencia.data = ler_data("Digite a data do ocorrido");

    printf("Digite o nome da pessoa que está registrando.\n===: ");
    fgets(ocorrencia.nome, T_STR, stdin);
    retirar_enter(ocorrencia.nome);
    formatar_maiuscula(ocorrencia.nome);

    ocorrencia.status = true;        // inicia em andamento
    ocorrencia.codigo_viatura = 0;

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

bool excluir_ocorrencia(controle_lista_ocorrencias_t *controle, int codigo_bo)
{
    no_ocorrencia_t *anterior = NULL;
    no_ocorrencia_t *atual = controle->primeiro;
 
    while (atual && atual->ocorrencia.codigo_bo != codigo_bo) {
        anterior = atual;
        atual = atual->prox;
    }
 
    if (!atual) return false;
 
    if (anterior) anterior->prox = atual->prox;
    else controle->primeiro = atual->prox;
 
    if (atual == controle->ultimo) controle->ultimo = anterior;
 
    free(atual);
    return true;
}
 
bool excluir_viatura(controle_lista_viaturas_t *controle, int id)
{
    no_viatura_t *anterior = NULL;
    no_viatura_t *atual = controle->primeiro;
 
    while (atual && atual->viatura.id != id) {
        anterior = atual;
        atual = atual->prox;
    }
 
    if (!atual) return false;
 
    if (anterior) anterior->prox = atual->prox;
    else controle->primeiro = atual->prox;
 
    if (atual == controle->ultimo) controle->ultimo = anterior;
 
    free(atual);
    return true;
}
 
int contar_ocorrencias_da_viatura(no_ocorrencia_t *lista, int id_viatura)
{
    int qtd = 0;
 
    for (; lista != NULL; lista = lista->prox) {
        if (lista->ocorrencia.codigo_viatura == id_viatura) qtd++;
    }
 
    return qtd;
}
