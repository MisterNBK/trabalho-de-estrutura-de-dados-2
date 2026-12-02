#include "avl.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

int fator;


/** @brief Retorna a altura armazenada de um nó ou zero para um nó nulo. */
int altura(No *no){
    if(no == NULL){ return 0;}
    else{
      return no->altura;
    }
}

/** @brief Calcula o fator de balanceamento de um nó. */
int fator_balanceamento(No *no){
    if(no == NULL){ return 0;}
      
    return altura(no->esq) - altura(no->dir);   
}

/** @brief Compara dois veículos conforme o critério da árvore AVL. */
int comparar(AVL *avl, Veiculo v1, Veiculo v2){
    if(avl->criterio == 0){
        if(v1.pos < v2.pos){ return -1; }
        else if(v1.pos > v2.pos) { return 1; }
        else { return 0; }
    }
    else{
        if(v1.tam < v2.tam){ return -1; }
        else if(v1.tam > v2.tam) { return 1; }
        else if(v1.pos < v2.pos){ return -1;}
        else if(v1.pos > v2.pos){ return 1;}
        else { return 0; }

    }
}

/** @brief Realiza uma rotação simples à direita em torno de um nó. */
No *rotacao_dir(No *no){
    No *aux = no->esq;
    no->esq = aux->dir;
    aux->dir = no;
    no->altura = 1 + (altura(no->esq) > altura(no->dir) ? altura(no->esq) : altura(no->dir));
    aux->altura = 1 + (altura(aux->esq) > altura(aux->dir) ? altura(aux->esq) : altura(aux->dir));
    return aux;
}

/** @brief Realiza uma rotação simples à esquerda em torno de um nó. */
No *rotacao_esq(No *no){
    No *aux = no->dir;
    no->dir = aux->esq;
    aux->esq = no;
    no->altura = 1 + (altura(no->esq) > altura(no->dir) ? altura(no->esq) : altura(no->dir));
    aux->altura = 1 + (altura(aux->esq) > altura(aux->dir) ? altura(aux->esq) : altura(aux->dir));
    return aux;
}

/** @brief Atualiza a altura e reequilibra um nó AVL, aplicando rotações quando necessário. */
No *rebalanco(No *no){
 if(no == NULL){ return NULL; }

int maior_alt;

if (altura(no->esq) > altura(no->dir)) {
    maior_alt = altura(no->esq);
} else {
    maior_alt = altura(no->dir);
}

no->altura = 1 + maior_alt;
fator = fator_balanceamento(no);

if(fator > 1){
    if(fator_balanceamento(no->esq) < 0){
        no->esq = rotacao_esq(no->esq);
    } 
    return rotacao_dir(no);
}

if(fator< -1){
    if(fator_balanceamento(no->dir) > 0){    
    no->dir = rotacao_dir(no->dir);
    }
    return rotacao_esq(no);
}
return no;
}

/** @brief Insere um veículo recursivamente em uma árvore AVL. */
No *ins(AVL *avl, No *no, Veiculo v, bool teste){
    if(no == NULL){
        no = (No *) calloc(1, sizeof(No));
        if(no == NULL){
            teste = false;
            return NULL;
        }
        no->veiculo = v;
        no->altura = 1;
        no->esq = NULL;
        no->dir = NULL;
        teste = true;
        return no;
    }
    int c = comparar(avl, v, no->veiculo);
    if(c < 0){
        no->esq = ins(avl, no->esq, v, teste);
    } else if(c > 0){
        no->dir = ins(avl, no->dir, v, teste);
    } else {
        teste = false;
        return no;
    }
    return rebalanco(no);
}

/** @brief Busca o nó com menor chave a partir de um nó informado. */
No *menor(No *no){

    if(no == NULL){ return NULL; }
    while(no->esq != NULL){
        no = no->esq;
    }
    return no;
}

/** @brief Remove um veículo recursivamente de uma árvore AVL. */
No *rem(AVL *avl, No *no, Veiculo v, bool *teste){
    int c;
    if(no == NULL){ return NULL;}

    c = comparar(avl, v, no->veiculo);
    if (c < 0) {
        no->esq = rem(avl, no->esq, v, teste);
    } else if(c>0) {
        no->dir = rem(avl, no->dir, v, teste);
    }else{
        No *no1;
        if (teste != NULL) {
            *teste = true;
        }
        if(no->esq == NULL || no->dir == NULL){
            if(no->esq != NULL){
                no1 = no->esq;
                free(no);
                return no1;
            }else{
                no1 = no->dir;
                free(no);
                return no1;
            }
        }else{
        No *suc = menor(no->dir);
        no->veiculo = suc->veiculo;
        no->dir = rem(avl, no->dir, suc->veiculo, teste);
        }
    }
    return rebalanco(no);
}

/** @brief Percorre a árvore em ordem e envia cada veículo ao callback informado. */
void percorrer(No *no, resAVL e, void *c){
    if(no == NULL){ return; }
    percorrer(no->esq, e, c);
    e(&no->veiculo, c);
    percorrer(no->dir, e, c);
}

/** @brief Exibe em ordem os veículos e vagas livres presentes no mapa da via. */
void exibir_mapa(No *no){
    if(no == NULL){ return; }
    
    exibir_mapa(no->esq);
    
    if(no->veiculo.status == 3){
        printf("livre %.2f m\n ", (no->veiculo.tam / 100.0));
    } else {
        printf("id: %d %.2f m\n ", no->veiculo.id, (no->veiculo.tam / 100.0));
    }
    
    exibir_mapa(no->dir);
}

/** @brief Exibe em ordem as vagas disponíveis e seus dados de balanceamento. */
void exibir_vagas(No *no){
    if(no == NULL){ return; }
    
    exibir_vagas(no->esq);
   printf("vaga: %.2f m  alt: %d  fb=%d \n ", (no->veiculo.tam / 100.0),altura(no), fator_balanceamento(no)); 
   
    exibir_vagas(no->dir);
}

/** @brief Libera recursivamente todos os nós de uma árvore. */
void del(No *no){
    if(no == NULL){ return; }
    del(no->esq);
    del(no->dir);
    free(no);
}

/** @brief Inicializa uma AVL vazia com o critério de ordenação informado. */
void avl_ini(AVL *avl, int c){
    avl->raiz = NULL;
    avl->criterio = c;
}

/** @brief Insere um veículo na árvore AVL. */
void avl_ins(AVL *avl, Veiculo v){
    bool teste = false;
    avl->raiz = ins(avl, avl->raiz, v, teste);
}

/** @brief Remove um veículo da árvore AVL. */
void avl_rem(AVL *avl, Veiculo v){
    bool teste = false;
    avl->raiz = rem(avl, avl->raiz, v, &teste);
}

/** @brief Busca um veículo na árvore conforme o critério de ordenação. */
No *avl_busca(AVL *avl, Veiculo v){
    No *no = avl->raiz;
    while(no != NULL){
        int c = comparar(avl, v, no->veiculo);
        if(c < 0){
            no = no->esq;
        } else if(c > 0){
            no = no->dir;
        } else {
            return no;
        }
    }
    return NULL;
}

/** @brief Busca a menor vaga cuja capacidade seja suficiente para o tamanho informado. */
No *avl_b_menor(AVL *avl, int tam){
   No *atual = avl->raiz;
   No *vagaL = NULL;
    if(atual == NULL){ return NULL; }
    while(atual != NULL){
      if(atual->veiculo.tam >= tam){
        vagaL = atual;
        atual = atual->esq;
      } else {
        atual = atual->dir;
      }
    }
    return vagaL;
}

/** @brief Busca o nó ocupado ou livre imediatamente anterior à posição informada. */
No *avl_ant(AVL *avl, int pos){
   No *atual = avl->raiz;
   No *ant = NULL;

    while(atual != NULL){
        if(atual->veiculo.pos < pos){
            ant = atual;
            atual = atual->dir;
        } else {
            atual = atual->esq;
        }
    }
    return ant;
}

/** @brief Busca o nó ocupado ou livre imediatamente posterior à posição informada. */
No *avl_suc(AVL *avl, int pos){
    No *atual = avl->raiz;
    No *suc = NULL;
    while(atual != NULL){
        if(atual->veiculo.pos > pos){
            suc = atual;
            atual = atual->esq;
        }else{
            atual = atual->dir;
        }
    }
    return suc;
}

/** @brief Exibe o mapa completo da via usando a árvore de partes. */
void avl_exibir_mp(AVL *avl){
    exibir_mapa(avl->raiz);
}

/** @brief Exibe as vagas disponíveis armazenadas na árvore de vagas. */
void avl_exibir_vg(AVL *avl){
    exibir_vagas(avl->raiz);
}

/** @brief Remove todos os nós da AVL e deixa sua raiz vazia. */
void avl_del(AVL *avl){
    del(avl->raiz);
    avl->raiz = NULL;
}

/** @brief Percorre toda a AVL em ordem e chama o callback para cada veículo. */
void avl_percorrer(AVL *avl, resAVL e, void *c){
    percorrer(avl->raiz, e, c);
}
