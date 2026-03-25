/**
 * @file t_hash_extensivel.c
 * @brief Testes unitarios para o modulo hash_extensivel usando Unity.
 *
 * Cobre: criacao, destruicao, insercao, busca, remocao, split/crescimento
 * do diretorio e tratamento de parametros invalidos (NULL, limites).
 */

#include "unity/unity.h"
#include "../src/hash_extensivel.h"

/* ------------------------------------------------------------------ */
/* setUp e tearDown obrigatorios pelo Unity                            */
/* ------------------------------------------------------------------ */

void setUp(void) { /* nada a preparar */ }
void tearDown(void) { /* nada a limpar */ }

/* ------------------------------------------------------------------ */
/* Criacao e destruicao                                                */
/* ------------------------------------------------------------------ */

void test_criar_deve_inicializar_estrutura_corretamente(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    TEST_ASSERT_EQUAL_INT(1, he_profundidade_global(h));
    TEST_ASSERT_EQUAL_INT(0, he_tamanho(h));
    TEST_ASSERT_EQUAL_INT(2, he_quantidade_buckets(h));
    TEST_ASSERT_EQUAL_INT(2, he_capacidade_bucket(h));
    he_destruir(h);
}

void test_criar_capacidade_zero_deve_retornar_null(void) {
    TEST_ASSERT_NULL(he_criar(0));
}

void test_criar_capacidade_negativa_deve_retornar_null(void) {
    TEST_ASSERT_NULL(he_criar(-1));
}

void test_destruir_null_nao_deve_causar_crash(void) {
    he_destruir(NULL); /* nao deve fazer nada */
}

/* ------------------------------------------------------------------ */
/* Insercao                                                            */
/* ------------------------------------------------------------------ */

void test_inserir_elemento_deve_incrementar_tamanho(void) {
    HashExtensivel h = he_criar(3);
    TEST_ASSERT_NOT_NULL(h);
    TEST_ASSERT_TRUE(he_inserir(h, 42));
    TEST_ASSERT_EQUAL_INT(1, he_tamanho(h));
    he_destruir(h);
}

void test_inserir_chave_duplicada_deve_retornar_falso(void) {
    HashExtensivel h = he_criar(3);
    TEST_ASSERT_NOT_NULL(h);
    TEST_ASSERT_TRUE(he_inserir(h, 10));
    TEST_ASSERT_FALSE(he_inserir(h, 10));
    TEST_ASSERT_EQUAL_INT(1, he_tamanho(h));
    he_destruir(h);
}

void test_inserir_em_hash_null_deve_retornar_falso(void) {
    TEST_ASSERT_FALSE(he_inserir(NULL, 1));
}

void test_inserir_multiplos_elementos_distintos(void) {
    HashExtensivel h = he_criar(4);
    TEST_ASSERT_NOT_NULL(h);
    for (int i = 0; i < 20; i++) {
        TEST_ASSERT_TRUE(he_inserir(h, i));
    }
    TEST_ASSERT_EQUAL_INT(20, he_tamanho(h));
    he_destruir(h);
}

/* ------------------------------------------------------------------ */
/* Busca                                                               */
/* ------------------------------------------------------------------ */

void test_buscar_chave_existente_deve_retornar_verdadeiro(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    he_inserir(h, 99);
    TEST_ASSERT_TRUE(he_buscar(h, 99));
    he_destruir(h);
}

void test_buscar_chave_inexistente_deve_retornar_falso(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    TEST_ASSERT_FALSE(he_buscar(h, 7));
    he_destruir(h);
}

void test_buscar_em_hash_null_deve_retornar_falso(void) {
    TEST_ASSERT_FALSE(he_buscar(NULL, 1));
}

/* ------------------------------------------------------------------ */
/* Remocao                                                             */
/* ------------------------------------------------------------------ */

void test_remover_chave_existente_deve_retornar_verdadeiro(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    he_inserir(h, 5);
    TEST_ASSERT_TRUE(he_remover(h, 5));
    TEST_ASSERT_EQUAL_INT(0, he_tamanho(h));
    he_destruir(h);
}

void test_remover_chave_inexistente_deve_retornar_falso(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    TEST_ASSERT_FALSE(he_remover(h, 100));
    he_destruir(h);
}

void test_remover_chave_torna_busca_invalida(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    he_inserir(h, 77);
    he_remover(h, 77);
    TEST_ASSERT_FALSE(he_buscar(h, 77));
    he_destruir(h);
}

void test_remover_em_hash_null_deve_retornar_falso(void) {
    TEST_ASSERT_FALSE(he_remover(NULL, 1));
}

void test_remover_mantem_outros_elementos(void) {
    HashExtensivel h = he_criar(3);
    TEST_ASSERT_NOT_NULL(h);
    he_inserir(h, 10);
    he_inserir(h, 20);
    he_inserir(h, 30);
    he_remover(h, 20);
    TEST_ASSERT_TRUE(he_buscar(h, 10));
    TEST_ASSERT_FALSE(he_buscar(h, 20));
    TEST_ASSERT_TRUE(he_buscar(h, 30));
    TEST_ASSERT_EQUAL_INT(2, he_tamanho(h));
    he_destruir(h);
}

/* ------------------------------------------------------------------ */
/* Crescimento: split e duplicacao de diretorio                        */
/* ------------------------------------------------------------------ */

void test_muitas_insercoes_devem_causar_split(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    for (int i = 0; i < 50; i++) {
        TEST_ASSERT_TRUE(he_inserir(h, i));
    }
    /* Apos 50 insercoes com bucket de cap 2, deve ter ocorrido split */
    TEST_ASSERT_GREATER_THAN(1, he_profundidade_global(h));
    TEST_ASSERT_GREATER_THAN(2, he_quantidade_buckets(h));
    TEST_ASSERT_EQUAL_INT(50, he_tamanho(h));
    he_destruir(h);
}

void test_elementos_ainda_acessiveis_apos_split(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    for (int i = 0; i < 50; i++) {
        he_inserir(h, i);
    }
    for (int i = 0; i < 50; i++) {
        TEST_ASSERT_TRUE(he_buscar(h, i));
    }
    he_destruir(h);
}

/* ------------------------------------------------------------------ */
/* Profundidade local                                                  */
/* ------------------------------------------------------------------ */

void test_profundidade_local_deve_estar_dentro_do_intervalo(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    for (int i = 100; i < 120; i++) {
        he_inserir(h, i);
    }
    int pg = he_profundidade_global(h);
    int tam_dir = 1 << pg;
    for (int i = 0; i < tam_dir; i++) {
        int pl = he_profundidade_local(h, i);
        TEST_ASSERT_GREATER_OR_EQUAL(1, pl);
        TEST_ASSERT_LESS_OR_EQUAL(pg, pl);
    }
    he_destruir(h);
}

void test_profundidade_local_com_indice_invalido_deve_retornar_negativo(void) {
    HashExtensivel h = he_criar(2);
    TEST_ASSERT_NOT_NULL(h);
    int tam_dir = 1 << he_profundidade_global(h);
    TEST_ASSERT_EQUAL_INT(-1, he_profundidade_local(h, -1));
    TEST_ASSERT_EQUAL_INT(-1, he_profundidade_local(h, tam_dir));
    he_destruir(h);
}

void test_profundidade_local_com_hash_null_deve_retornar_negativo(void) {
    TEST_ASSERT_EQUAL_INT(-1, he_profundidade_local(NULL, 0));
}

/* ------------------------------------------------------------------ */
/* Funcoes de consulta com NULL                                        */
/* ------------------------------------------------------------------ */

void test_funcoes_de_consulta_com_hash_null_devem_retornar_negativo(void) {
    TEST_ASSERT_EQUAL_INT(-1, he_profundidade_global(NULL));
    TEST_ASSERT_EQUAL_INT(-1, he_tamanho(NULL));
    TEST_ASSERT_EQUAL_INT(-1, he_quantidade_buckets(NULL));
    TEST_ASSERT_EQUAL_INT(-1, he_capacidade_bucket(NULL));
}

/* ------------------------------------------------------------------ */
/* Runner                                                              */
/* ------------------------------------------------------------------ */

int main(void) {
    UNITY_BEGIN();

    /* Criacao e destruicao */
    RUN_TEST(test_criar_deve_inicializar_estrutura_corretamente);
    RUN_TEST(test_criar_capacidade_zero_deve_retornar_null);
    RUN_TEST(test_criar_capacidade_negativa_deve_retornar_null);
    RUN_TEST(test_destruir_null_nao_deve_causar_crash);

    /* Insercao */
    RUN_TEST(test_inserir_elemento_deve_incrementar_tamanho);
    RUN_TEST(test_inserir_chave_duplicada_deve_retornar_falso);
    RUN_TEST(test_inserir_em_hash_null_deve_retornar_falso);
    RUN_TEST(test_inserir_multiplos_elementos_distintos);

    /* Busca */
    RUN_TEST(test_buscar_chave_existente_deve_retornar_verdadeiro);
    RUN_TEST(test_buscar_chave_inexistente_deve_retornar_falso);
    RUN_TEST(test_buscar_em_hash_null_deve_retornar_falso);

    /* Remocao */
    RUN_TEST(test_remover_chave_existente_deve_retornar_verdadeiro);
    RUN_TEST(test_remover_chave_inexistente_deve_retornar_falso);
    RUN_TEST(test_remover_chave_torna_busca_invalida);
    RUN_TEST(test_remover_em_hash_null_deve_retornar_falso);
    RUN_TEST(test_remover_mantem_outros_elementos);

    /* Crescimento */
    RUN_TEST(test_muitas_insercoes_devem_causar_split);
    RUN_TEST(test_elementos_ainda_acessiveis_apos_split);

    /* Profundidade local */
    RUN_TEST(test_profundidade_local_deve_estar_dentro_do_intervalo);
    RUN_TEST(test_profundidade_local_com_indice_invalido_deve_retornar_negativo);
    RUN_TEST(test_profundidade_local_com_hash_null_deve_retornar_negativo);

    /* Consultas com NULL */
    RUN_TEST(test_funcoes_de_consulta_com_hash_null_devem_retornar_negativo);

    return UNITY_END();
}
