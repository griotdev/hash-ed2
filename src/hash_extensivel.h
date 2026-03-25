#ifndef HASH_EXTENSIVEL_H
#define HASH_EXTENSIVEL_H

#include <stdbool.h>

/**
 * @file hash_extensivel.h
 * @brief TAD para manipulacao de hash file extensivel em memoria.
 *
 * Este modulo implementa um hash file extensivel com diretorio dinamico e
 * buckets de capacidade fixa. As chaves manipuladas pelo TAD sao inteiros.
 *
 * Regras gerais:
 * - nao existem chaves duplicadas;
 * - a insercao pode causar split de bucket;
 * - se necessario, a insercao pode duplicar o diretorio;
 * - a remocao nao realiza merge/encolhimento do diretorio.
 *
 * O modulo foi pensado para servir como contrato publico do TAD.
 */

/** Tipo opaco do hash extensivel. */
typedef struct hash_extensivel *HashExtensivel;

/**
 * @brief Cria uma estrutura de hash extensivel.
 *
 * @param capacidade_bucket quantidade maxima de chaves por bucket.
 * @return HashExtensivel estrutura criada, ou NULL em caso de erro.
 *
 * @pre capacidade_bucket > 0
 * @post retorna uma estrutura valida com profundidade global inicial igual a 1
 *       e diretorio com 2 entradas.
 */
HashExtensivel he_criar(int capacidade_bucket);

/**
 * @brief Libera toda a memoria associada ao hash.
 *
 * @param h estrutura a ser destruida.
 *
 * @post se h == NULL, nenhuma acao e realizada.
 */
void he_destruir(HashExtensivel h);

/**
 * @brief Insere uma chave no hash.
 *
 * @param h hash extensivel.
 * @param chave chave a ser inserida.
 * @return true se a insercao foi realizada; false se a chave ja existia ou se
 *         ocorreu erro de memoria.
 *
 * @pre h != NULL
 * @post se a funcao retornar true, a chave passa a existir no hash.
 */
bool he_inserir(HashExtensivel h, int chave);

/**
 * @brief Verifica se a chave esta armazenada.
 *
 * @param h hash extensivel.
 * @param chave chave procurada.
 * @return true se a chave existe; false caso contrario.
 *
 * @pre h != NULL
 */
bool he_buscar(HashExtensivel h, int chave);

/**
 * @brief Remove uma chave do hash.
 *
 * @param h hash extensivel.
 * @param chave chave a ser removida.
 * @return true se a chave foi removida; false se a chave nao existia.
 *
 * @pre h != NULL
 * @post se a funcao retornar true, a chave deixa de existir no hash.
 */
bool he_remover(HashExtensivel h, int chave);

/**
 * @brief Retorna a profundidade global atual do diretorio.
 *
 * @param h hash extensivel.
 * @return profundidade global.
 *
 * @pre h != NULL
 */
int he_profundidade_global(HashExtensivel h);

/**
 * @brief Retorna a quantidade total de chaves armazenadas.
 *
 * @param h hash extensivel.
 * @return numero de chaves presentes na estrutura.
 *
 * @pre h != NULL
 */
int he_tamanho(HashExtensivel h);

/**
 * @brief Retorna a quantidade de buckets distintos atualmente alocados.
 *
 * @param h hash extensivel.
 * @return numero de buckets distintos do diretorio.
 *
 * @pre h != NULL
 */
int he_quantidade_buckets(HashExtensivel h);

/**
 * @brief Retorna a profundidade local do bucket apontado por uma entrada do diretorio.
 *
 * @param h hash extensivel.
 * @param indice indice da entrada do diretorio.
 * @return profundidade local do bucket apontado por indice; -1 se indice for invalido.
 *
 * @pre h != NULL
 */
int he_profundidade_local(HashExtensivel h, int indice);

/**
 * @brief Retorna a capacidade maxima de um bucket.
 *
 * @param h hash extensivel.
 * @return capacidade de cada bucket.
 *
 * @pre h != NULL
 */
int he_capacidade_bucket(HashExtensivel h);

#endif
