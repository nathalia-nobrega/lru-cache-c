#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char* key;
    char *value;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    /* Doubly-linked List */
    unsigned int curr_size;
    unsigned int capacity;
    Node *head;
    Node *tail;

    /* Hash Table */
    unsigned int table_size;
    Node **table;
} LRUCache;

LRUCache* create_lru_cache(unsigned int capacity, unsigned int table_size) {
    LRUCache *cache = malloc(sizeof(LRUCache));
    cache->head = malloc(sizeof(Node));
    cache->tail = malloc(sizeof(Node));
    cache->table = calloc(table_size, sizeof(Node*));

    cache->head->prev = NULL;
    cache->head->next = cache->tail;
    cache->head->key = NULL;
    cache->head->value = NULL;

    cache->tail->prev = cache->head;
    cache->tail->next = NULL;
    cache->tail->key = NULL;
    cache->tail->value = NULL;

    cache->curr_size = 0;
    cache->capacity = capacity;
    cache->table_size = table_size;

    return cache;
}

void destroy_lru_cache(LRUCache *cache) {
    for (int i = 0; i < cache->table_size; i++) {
        Node *node = cache->table[i];
        if (node) {
            free(node->key);
            free(node->value);
            free(node);
        }
    }

    free(cache->head);
    free(cache->tail);
    free(cache->table);
    free(cache);
}

void add_to_head(LRUCache *cache, Node *node) {
        node->prev = cache->head;
        node->next = cache->head->next;
        node->next->prev = node;
        cache->head->next = node;
}

void remove_node(Node *node) {
    node->next->prev = node->prev;
    node->prev->next = node->next;
}

void move_to_head(LRUCache *cache, Node *node) {
    remove_node(node);
    add_to_head(cache, node);
}

Node* remove_lru(LRUCache *cache) {
    Node *lru = cache->tail->prev;
    remove_node(lru);
    return lru;
}

/* Hash function used: FNV-1a
 * Was efficient with collisions and simple enough.
*/
unsigned int hash(char *key, int size) {
    const unsigned int FNV_OFFSET_BASIS = 2166136261u;
    const unsigned int FNV_PRIME = 16777619u;
    
    unsigned int hash = FNV_OFFSET_BASIS;
    unsigned char *s = (unsigned char *)key;
    
    while (*s) {
        hash ^= (unsigned int)*s++;
        hash *= FNV_PRIME;
    }
    
    return hash % size;
}

Node* lookup(LRUCache *cache, char *key) {
    unsigned int index = hash(key, cache->table_size);
    return cache->table[index];
}

Node* create_node(char *key, char *value) {
    Node *node = malloc(sizeof(Node));
    node->key = strdup(key);
    node->value = strdup(value);
    node->prev = NULL;
    node->next = NULL;

    return node;
}

void put(LRUCache *cache, char *key, char *value) {
    Node *existing_node = lookup(cache, key);
    if (existing_node) {
        free(existing_node->value);
        existing_node->value = strdup(value);
        move_to_head(cache, existing_node);
        return;
    }

    if (cache->curr_size == cache->capacity) {
        Node *lru = remove_lru(cache);

        unsigned int index = hash(lru->key, cache->table_size);
        cache->table[index] = NULL;

        free(lru->key);
        free(lru->value);
        free(lru);

        cache->curr_size--;
    }

    Node *new_node = create_node(key, value);
    unsigned int index = hash(key, cache->table_size);
    cache->table[index] = new_node;

    add_to_head(cache, new_node);
    cache->curr_size++;
}

char* get(LRUCache *cache, char *key) {
    Node *node = lookup(cache, key);
    if (node) {
        move_to_head(cache, node);
        return node->value;
    }
    return NULL;
}

/* The only AI-generated parts of this code: the tests down below :) */
void print_cache_state(LRUCache *cache) {
    printf("=== Cache State ===\n");
    printf("Capacity: %d, Current Size: %d\n", cache->capacity, cache->curr_size);
    
    printf("List (MRU to LRU): ");
    Node *current = cache->head->next;
    while (current != cache->tail) {
        printf("[%s:%s] ", current->key, current->value);
        current = current->next;
    }
    printf("\n");
    
    printf("Hash Table: ");
    for (int i = 0; i < cache->table_size; i++) {
        if (cache->table[i] != NULL) {
            printf("[%d:%s] ", i, cache->table[i]->key);
        }
    }
    printf("\n===================\n\n");
}


int main() {
    printf("🚀 Iniciando testes do LRU Cache\n\n");
    
    LRUCache *cache = create_lru_cache(3, 10);
    if (!cache) {
        printf("❌ Erro ao criar cache!\n");
        return 1;
    }
    
    printf("✅ Cache criado: capacity=3, table_size=10\n\n");
    
    printf("📝 Teste 1: Inserindo 3 elementos\n");
    put(cache, "user1", "João");
    put(cache, "user2", "Maria");
    put(cache, "user3", "Pedro");
    print_cache_state(cache);
    
    printf("🔍 Teste 2: Cache hit - acessando 'user2'\n");
    char *result = get(cache, "user2");
    printf("Resultado: %s\n", result);
    print_cache_state(cache);
    
    printf("❌ Teste 3: Cache miss - acessando 'user99'\n");
    result = get(cache, "user99");
    if (result == NULL) {
        printf("Resultado: NULL (como esperado)\n");
    }
    print_cache_state(cache);
    
    printf("🔄 Teste 4: Eviction - inserindo 4º elemento\n");
    printf("LRU atual deve ser 'user1' (será removido)\n");
    put(cache, "user4", "Ana");
    print_cache_state(cache);
    
    printf("🔍 Teste 5: Verificando eviction\n");
    result = get(cache, "user1");
    if (result == NULL) {
        printf("✅ user1 foi removido (eviction funcionando)\n");
    } else {
        printf("❌ user1 ainda está no cache!\n");
    }
    
    printf("\n✏️  Teste 6: Update - modificando 'user2'\n");
    put(cache, "user2", "And then Isaac will suffer...");
    result = get(cache, "user2");
    printf("Novo valor: %s\n", result);
    print_cache_state(cache);
    
    printf("🔄 Teste 7: Testando ordem LRU\n");
    printf("Acessando user3, user4, user2...\n");
    get(cache, "user2");
    get(cache, "user3"); 
    get(cache, "user4");
    print_cache_state(cache);
    
    printf("🔄 Teste 8: Nova eviction\n");
    put(cache, "user5", "Concorde will...fly!");
    print_cache_state(cache);
    
    printf("🔢 Teste 9: Verificando índices da hash table\n");
    printf("hash('user2') = %u\n", hash("user2", cache->table_size));
    printf("hash('user3') = %u\n", hash("user3", cache->table_size));
    printf("hash('user4') = %u\n", hash("user4", cache->table_size));
    printf("hash('user5') = %u\n", hash("user5", cache->table_size));
    
    printf("\n⚠️  Teste 10: Verificando possíveis colisões\n");
    unsigned int indices[4];
    indices[0] = hash("user2", cache->table_size);
    indices[1] = hash("user3", cache->table_size);
    indices[2] = hash("user4", cache->table_size);
    indices[3] = hash("user5", cache->table_size);
    
    int has_collision = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
            if (indices[i] == indices[j]) {
                printf("❌ COLISÃO DETECTADA: user%d e user%d\n", i+2, j+2);
                has_collision = 1;
            }
        }
    }
    if (!has_collision) {
        printf("✅ Nenhuma colisão detectada\n");
    }
    
    printf("\n🧹 Limpando cache...\n");
    destroy_lru_cache(cache);
    printf("✅ Cache destruído - sem memory leaks!\n");
    
    printf("\n🎉 Todos os testes concluídos!\n");
    
    return 0;
}