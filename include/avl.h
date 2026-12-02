#ifndef AVL_H
#define AVL_H


typedef struct{
    int id, tam, pos;
    int status; // 0 = estacionado, 1 = na fila, 2 = saiu, 3 = livre
} Veiculo;

typedef struct No{
    Veiculo veiculo;
    int altura;
    struct No *esq;
    struct No *dir;
} No;

typedef struct AVL{
    struct No *raiz;
    int criterio; // 0 = pos, 1 = tam
} AVL;

typedef void (*resAVL)(const Veiculo *veiculo, void *c);

/** @brief Inicializa uma estrutura AVL vazia e define seu critério de ordenação. */
void avl_ini(struct AVL *avl, int c);
/** @brief Insere um veículo na AVL. */
void avl_ins(struct AVL *avl, Veiculo v);
/** @brief Remove um veículo da AVL. */
void avl_rem(struct AVL *avl, Veiculo v);
/** @brief Busca e retorna o nó correspondente ao veículo informado. */
No *avl_busca(struct AVL *avl, Veiculo v);
/** @brief Retorna a menor vaga que comporta o tamanho solicitado. */
No *avl_b_menor(struct AVL *avl, int tam);
/** @brief Retorna a parte imediatamente anterior à posição informada. */
No *avl_ant(struct AVL *avl, int pos);
/** @brief Retorna a parte imediatamente posterior à posição informada. */
No *avl_suc(struct AVL *avl, int pos);
/** @brief Exibe o mapa da via em ordem pela posição. */
void avl_exibir_mp(struct AVL *avl);
/** @brief Exibe as vagas disponíveis registradas na AVL. */
void avl_exibir_vg(struct AVL *avl);
/** @brief Libera todos os nós armazenados pela AVL. */
void avl_del(struct AVL *avl);
/** @brief Percorre os veículos da AVL em ordem e executa uma função de resultado. */
void avl_percorrer(struct AVL *avl, resAVL f, void *c);

#endif