#include "hash_extensivel.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

/* ---------------- Estruturas internas ---------------- */

typedef struct bucket {
    int profundidade_local;
    int quantidade;
    int *chaves;
} Bucket;

struct hash_extensivel {
    int profundidade_global;
    int capacidade_bucket;
    int tamanho;
    Bucket **diretorio;
};

/* ---------------- Funcoes auxiliares privadas ---------------- */

static unsigned int mistura_bits_int(int chave) {
    uint32_t x = (uint32_t) chave;
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
}

static int tamanho_diretorio(const HashExtensivel h) {
    return 1 << h->profundidade_global;
}

static int indice_diretorio(const HashExtensivel h, int chave) {
    unsigned int mascara = (unsigned int) ((1u << h->profundidade_global) - 1u);
    return (int) (mistura_bits_int(chave) & mascara);
}

static Bucket *bucket_criar(int capacidade_bucket, int profundidade_local) {
    Bucket *b = (Bucket *) malloc(sizeof(Bucket));
    if (b == NULL) {
        return NULL;
    }

    b->chaves = (int *) malloc((size_t) capacidade_bucket * sizeof(int));
    if (b->chaves == NULL) {
        free(b);
        return NULL;
    }

    b->profundidade_local = profundidade_local;
    b->quantidade = 0;
    return b;
}

static void bucket_destruir(Bucket *b) {
    if (b == NULL) {
        return;
    }
    free(b->chaves);
    free(b);
}

static int bucket_posicao(const Bucket *b, int chave) {
    for (int i = 0; i < b->quantidade; i++) {
        if (b->chaves[i] == chave) {
            return i;
        }
    }
    return -1;
}

static bool bucket_contem(const Bucket *b, int chave) {
    return bucket_posicao(b, chave) >= 0;
}

static bool bucket_inserir_sem_duplicidade(Bucket *b, int capacidade_bucket, int chave) {
    if (b->quantidade >= capacidade_bucket) {
        return false;
    }
    b->chaves[b->quantidade++] = chave;
    return true;
}

static bool bucket_remover(Bucket *b, int chave) {
    int pos = bucket_posicao(b, chave);
    if (pos < 0) {
        return false;
    }

    for (int i = pos; i < b->quantidade - 1; i++) {
        b->chaves[i] = b->chaves[i + 1];
    }
    b->quantidade--;
    return true;
}

static bool duplicar_diretorio(HashExtensivel h) {
    int tam_antigo;
    Bucket **novo;

    if (h == NULL || h->profundidade_global >= (int) (sizeof(unsigned int) * CHAR_BIT - 1)) {
        return false;
    }

    tam_antigo = tamanho_diretorio(h);
    novo = (Bucket **) malloc((size_t) tam_antigo * 2u * sizeof(Bucket *));
    if (novo == NULL) {
        return false;
    }

    for (int i = 0; i < tam_antigo; i++) {
        novo[i] = h->diretorio[i];
        novo[i + tam_antigo] = h->diretorio[i];
    }

    free(h->diretorio);
    h->diretorio = novo;
    h->profundidade_global++;
    return true;
}

static bool dividir_bucket(HashExtensivel h, int indice) {
    Bucket *original;
    Bucket *novo_bucket;
    int nova_profundidade;
    int tam_dir;
    int bit_seletor;
    int *temporario;
    int quantidade_antiga;

    if (h == NULL) {
        return false;
    }

    original = h->diretorio[indice];
    if (original == NULL) {
        return false;
    }

    nova_profundidade = original->profundidade_local + 1;
    novo_bucket = bucket_criar(h->capacidade_bucket, nova_profundidade);
    if (novo_bucket == NULL) {
        return false;
    }

    original->profundidade_local = nova_profundidade;
    tam_dir = tamanho_diretorio(h);
    bit_seletor = 1 << (nova_profundidade - 1);

    for (int i = 0; i < tam_dir; i++) {
        if (h->diretorio[i] == original && (i & bit_seletor) != 0) {
            h->diretorio[i] = novo_bucket;
        }
    }

    quantidade_antiga = original->quantidade;
    temporario = (int *) malloc((size_t) quantidade_antiga * sizeof(int));
    if (temporario == NULL) {
        /* rollback parcial do diretorio */
        for (int i = 0; i < tam_dir; i++) {
            if (h->diretorio[i] == novo_bucket) {
                h->diretorio[i] = original;
            }
        }
        original->profundidade_local--;
        bucket_destruir(novo_bucket);
        return false;
    }

    for (int i = 0; i < quantidade_antiga; i++) {
        temporario[i] = original->chaves[i];
    }
    original->quantidade = 0;

    for (int i = 0; i < quantidade_antiga; i++) {
        int chave = temporario[i];
        int idx = indice_diretorio(h, chave);
        Bucket *destino = h->diretorio[idx];
        if (!bucket_inserir_sem_duplicidade(destino, h->capacidade_bucket, chave)) {
            free(temporario);
            return false;
        }
    }

    free(temporario);
    return true;
}

static int contar_buckets_distintos(const HashExtensivel h) {
    int tam = tamanho_diretorio(h);
    int distintos = 0;

    for (int i = 0; i < tam; i++) {
        bool ja_contado = false;
        for (int j = 0; j < i; j++) {
            if (h->diretorio[i] == h->diretorio[j]) {
                ja_contado = true;
                break;
            }
        }
        if (!ja_contado) {
            distintos++;
        }
    }
    return distintos;
}

/* ---------------- API publica ---------------- */

HashExtensivel he_criar(int capacidade_bucket) {
    HashExtensivel h;

    if (capacidade_bucket <= 0) {
        return NULL;
    }

    h = (HashExtensivel) malloc(sizeof(struct hash_extensivel));
    if (h == NULL) {
        return NULL;
    }

    h->profundidade_global = 1;
    h->capacidade_bucket = capacidade_bucket;
    h->tamanho = 0;
    h->diretorio = (Bucket **) malloc(2u * sizeof(Bucket *));
    if (h->diretorio == NULL) {
        free(h);
        return NULL;
    }

    h->diretorio[0] = bucket_criar(capacidade_bucket, 1);
    h->diretorio[1] = bucket_criar(capacidade_bucket, 1);
    if (h->diretorio[0] == NULL || h->diretorio[1] == NULL) {
        bucket_destruir(h->diretorio[0]);
        bucket_destruir(h->diretorio[1]);
        free(h->diretorio);
        free(h);
        return NULL;
    }

    return h;
}

void he_destruir(HashExtensivel h) {
    if (h == NULL) {
        return;
    }

    int tam = tamanho_diretorio(h);
    for (int i = 0; i < tam; i++) {
        bool ja_liberado = false;
        for (int j = 0; j < i; j++) {
            if (h->diretorio[i] == h->diretorio[j]) {
                ja_liberado = true;
                break;
            }
        }
        if (!ja_liberado) {
            bucket_destruir(h->diretorio[i]);
        }
    }

    free(h->diretorio);
    free(h);
}

bool he_inserir(HashExtensivel h, int chave) {
    if (h == NULL) {
        return false;
    }

    while (true) {
        int idx = indice_diretorio(h, chave);
        Bucket *b = h->diretorio[idx];

        if (bucket_contem(b, chave)) {
            return false;
        }

        if (b->quantidade < h->capacidade_bucket) {
            if (bucket_inserir_sem_duplicidade(b, h->capacidade_bucket, chave)) {
                h->tamanho++;
                return true;
            }
            return false;
        }

        if (b->profundidade_local == h->profundidade_global) {
            if (!duplicar_diretorio(h)) {
                return false;
            }
        }

        if (!dividir_bucket(h, idx)) {
            return false;
        }
    }
}

bool he_buscar(HashExtensivel h, int chave) {
    if (h == NULL) {
        return false;
    }

    int idx = indice_diretorio(h, chave);
    return bucket_contem(h->diretorio[idx], chave);
}

bool he_remover(HashExtensivel h, int chave) {
    if (h == NULL) {
        return false;
    }

    int idx = indice_diretorio(h, chave);
    if (bucket_remover(h->diretorio[idx], chave)) {
        h->tamanho--;
        return true;
    }
    return false;
}

int he_profundidade_global(HashExtensivel h) {
    if (h == NULL) {
        return -1;
    }
    return h->profundidade_global;
}

int he_tamanho(HashExtensivel h) {
    if (h == NULL) {
        return -1;
    }
    return h->tamanho;
}

int he_quantidade_buckets(HashExtensivel h) {
    if (h == NULL) {
        return -1;
    }
    return contar_buckets_distintos(h);
}

int he_profundidade_local(HashExtensivel h, int indice) {
    if (h == NULL) {
        return -1;
    }
    if (indice < 0 || indice >= tamanho_diretorio(h)) {
        return -1;
    }
    return h->diretorio[indice]->profundidade_local;
}

int he_capacidade_bucket(HashExtensivel h) {
    if (h == NULL) {
        return -1;
    }
    return h->capacidade_bucket;
}
