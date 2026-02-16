#define TABLE_CAP   16383

#include <stdlib.h>
#include <stdbool.h>

//----------

typedef enum {
    HASH_OK = 0,
    HASH_ERR_NULL_PTR,
    HASH_ERR_NOT_FOUND,
    HASH_ERR_ALLOC_FAILED
} HashError;

typedef struct {
    int value;
    HashError err;
} HashResult;

typedef struct HashNode {
    int key;
    int value;
    struct HashNode* next;
} HashNode;

typedef struct {
    size_t len;
    size_t table_cap;
    HashNode* buckets[TABLE_CAP];
} CustomHashMap;

static size_t _hash(int key) {
    unsigned int u = (unsigned int)key;
    return u % TABLE_CAP;
}


CustomHashMap* customHashMapCreate() {
    CustomHashMap* res = calloc(1, sizeof(CustomHashMap));
    if (!res) return NULL;
    res->table_cap = TABLE_CAP;
    return res;
}

HashNode* _customHashFind(CustomHashMap* obj, int key) {
    if (!obj) return NULL;
    size_t hash = _hash(key);
    if (!obj->buckets[hash]) return NULL;
    HashNode* ix = obj->buckets[hash];
    for ( ; ix != NULL && ix->key != key; ix = ix->next) {}
    return ix;
}

HashResult customHashMapPut(CustomHashMap* obj, int key, int value) {
    HashResult res = {0, HASH_OK};
    if (!obj) {
        res.err = HASH_ERR_NULL_PTR;
        return res;
    }
    HashNode* node = _customHashFind(obj, key);
    if (node) {
        node->value = value;
        return res;
    }
    node = calloc(1, sizeof(HashNode));
    if (!node) {
        res.err = HASH_ERR_ALLOC_FAILED;
        return res;
    }
    node->value = value;
    node->key = key;
    size_t hash = _hash(key);
    if (!obj->buckets[hash]) {
        obj->buckets[hash] = node;
    } else {
        HashNode* ix = obj->buckets[hash];
        for ( ; ix->next != NULL; ix = ix->next) {}
        ix->next = node;
    }
    obj->len += 1;
    return res;
}

HashResult customHashMapGet(CustomHashMap* obj, int key) {
    HashResult res = {0, HASH_OK};
    if (!obj) {
        res.err = HASH_ERR_NULL_PTR;
        return res;
    }
    HashNode* node = _customHashFind(obj, key);
    if (!node) {
        res.err = HASH_ERR_NOT_FOUND;
        return res;
    }
    res.value = node->value;
    return res;
}

HashResult customHashMapRemove(CustomHashMap* obj, int key) {
    HashResult res = {0, HASH_OK};
    if (!obj) {
        res.err = HASH_ERR_NULL_PTR;
        return res;
    }
    size_t hash = _hash(key);
    if (!obj->buckets[hash]) {
        res.err = HASH_ERR_NOT_FOUND;
        return res;
    }
    HashNode* to_free = NULL;
    if (obj->buckets[hash]->key == key) {
        to_free = obj->buckets[hash];
        obj->buckets[hash] = to_free->next;
    } else {
        HashNode* pre = obj->buckets[hash];
        to_free = pre->next;
        while(to_free && to_free->key != key) {
            pre = to_free;
            to_free = to_free->next;
        }
        if (!to_free) {
            res.err = HASH_ERR_NOT_FOUND;
            return res;
        }
        pre->next = to_free->next;
    }
    obj->len -= 1;
    free(to_free);
    return res;
}

void free_node_chain(HashNode* node) {
    HashNode* next = NULL;
    while (node) {
        next = node->next;
        free(node);
        node = next;
    }
}

void customHashMapFree(CustomHashMap* obj) {
    if (!obj) return;
    for (size_t ix = 0; ix < TABLE_CAP; ix++) {
        if (obj->buckets[ix]) {
            free_node_chain(obj->buckets[ix]);
            obj->buckets[ix] = NULL;
        }
    }
    obj->len = 0;
    free(obj);
}

#ifdef HASHMAP_MAIN
int main() {
    return 0;
}
#endif
