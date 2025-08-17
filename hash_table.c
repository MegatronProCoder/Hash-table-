#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TABLE_SIZE 100

typedef struct {
    char *key;
    char *value;
} ht_item;

typedef struct {
    ht_item **items;
    int size;
    int count;
} ht_hash_table;

/* ---------- Hash Function ---------- */
static uint64_t hash_function(const char *s, int a, int m) {
    long hash = 0;
    const int len_s = strlen(s);
    for (int i = 0; i < len_s; i++) {
        hash = (hash * a + s[i]) % m;
    }
    return (uint64_t)hash;
}

static int get_hash(const char *s, int num_buckets, int attempt) {
    const int hash_a = hash_function(s, 151, num_buckets);
    const int hash_b = hash_function(s, 163, num_buckets);
    return (hash_a + attempt * (hash_b + 1)) % num_buckets;
}

/* ---------- Create/Delete Items ---------- */
static ht_item *ht_new_item(const char *k, const char *v) {
    ht_item *i = malloc(sizeof(ht_item));
    i->key = strdup(k);
    i->value = strdup(v);
    return i;
}

static void ht_del_item(ht_item *i) {
    free(i->key);
    free(i->value);
    free(i);
}

/* ---------- Hash Table ---------- */
ht_hash_table *ht_new() {
    ht_hash_table *ht = malloc(sizeof(ht_hash_table));
    ht->size = TABLE_SIZE;
    ht->count = 0;
    ht->items = calloc((size_t)ht->size, sizeof(ht_item *));
    return ht;
}

void ht_del_hash_table(ht_hash_table *ht) {
    for (int i = 0; i < ht->size; i++) {
        ht_item *item = ht->items[i];
        if (item != NULL) {
            ht_del_item(item);
        }
    }
    free(ht->items);
    free(ht);
}

/* ---------- Insert ---------- */
void ht_insert(ht_hash_table *ht, const char *key, const char *value) {
    ht_item *item = ht_new_item(key, value);
    int idx = get_hash(item->key, ht->size, 0);
    ht_item *cur = ht->items[idx];
    int i = 1;
    while (cur != NULL) {
        if (strcmp(cur->key, key) == 0) {
            free(cur->value);
            cur->value = strdup(value);
            ht_del_item(item);
            return;
        }
        idx = get_hash(item->key, ht->size, i);
        cur = ht->items[idx];
        i++;
    }
    ht->items[idx] = item;
    ht->count++;
}

/* ---------- Search ---------- */
char *ht_search(ht_hash_table *ht, const char *key) {
    int idx = get_hash(key, ht->size, 0);
    ht_item *item = ht->items[idx];
    int i = 1;
    while (item != NULL) {
        if (strcmp(item->key, key) == 0) {
            return item->value;
        }
        idx = get_hash(key, ht->size, i);
        item = ht->items[idx];
        i++;
    }
    return NULL;
}

/* ---------- Delete ---------- */
void ht_delete(ht_hash_table *ht, const char *key) {
    int idx = get_hash(key, ht->size, 0);
    ht_item *item = ht->items[idx];
    int i = 1;
    while (item != NULL) {
        if (strcmp(item->key, key) == 0) {
            ht_del_item(item);
            ht->items[idx] = NULL;
            ht->count--;
            return;
        }
        idx = get_hash(key, ht->size, i);
        item = ht->items[idx];
        i++;
    }
}

/* ---------- Demo ---------- */
int main() {
    ht_hash_table *ht = ht_new();

    ht_insert(ht, "name", "Harshit");
    ht_insert(ht, "lang", "C");
    ht_insert(ht, "project", "Hash Table");

    printf("name: %s\n", ht_search(ht, "name"));
    printf("lang: %s\n", ht_search(ht, "lang"));
    printf("project: %s\n", ht_search(ht, "project"));

    ht_delete(ht, "lang");
    printf("lang after delete: %s\n", ht_search(ht, "lang"));

    ht_del_hash_table(ht);
    return 0;
}
