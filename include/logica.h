#ifndef LOGICA_H
#define LOGICA_H

#include "avl.h"
#include <stdbool.h>

typedef struct Nohash {
    Veiculo veiculo;
    struct Nohash *next;
} Nohash;

typedef struct Hash {
    Nohash **tabela;
    int tamanho;
    int qtd;
} Hash;

typedef struct fila {
    int id;
    struct fila *prox;
} Fila;

typedef struct {
    AVL partes;
    AVL vagas;
    Hash *hash;
    Fila *Ini_fila;
    Fila *Fim_fila;
    int tam_via;
    int tam_ocupado;
} Estacionamento;

typedef enum {
    res_sucesso_estacionado,
    res_sucesso_enfileirado,
    res_erro_id_duplicado,
    res_erro_taminv,
    res_erro_mem
} Status;

typedef bool (*Estacionado)(const Veiculo *v, void *c);

/** @brief Converte uma medida em metros para centímetros. */
int conversorCM(double m);
/** @brief Converte uma medida em centímetros para metros. */
double conversorM(int cm);

/** @brief Inicializa o estacionamento e suas estruturas internas. */
bool est_ini(Estacionamento *est, int tam_via_cm, int tam_hash_primo);
/** @brief Solicita entrada de um veículo na via ou na fila de espera. */
Status est_entrar(Estacionamento *est, int id, int tam_cm);
/** @brief Localiza um veículo pelo ID e copia seus dados, quando necessário. */
bool est_busca(Estacionamento *est, int id, Veiculo *v);
/** @brief Remove da via o veículo estacionado com o ID informado. */
bool est_saida(Estacionamento *est, int id);
/** @brief Consulta o próximo veículo da fila que possui vaga compatível. */
bool est_ver_fila(Estacionamento *est, int *id, int *tam);
/** @brief Remove da fila e estaciona o primeiro veículo elegível. */
bool estacionar_fila(Estacionamento *est);
/** @brief Exibe o estado atual de todas as estruturas do estacionamento. */
void est_exibir(Estacionamento *est);
/** @brief Libera a memória utilizada pelo estacionamento. */
void est_del(Estacionamento *est);

#endif