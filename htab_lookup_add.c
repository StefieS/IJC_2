#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"


htab_pair_t *htab_lookup_add(htab_t *t, htab_key_t key) {
    if (t == NULL ) {
        return NULL;
    }
    
    htab_pair_t *pair = htab_find(t, key);
    if (pair != NULL) {
        return pair;
    }

    struct htab_item *item = malloc(sizeof(*item));

    item->next = NULL;
    item->pair.value = 0;

    size_t sizeOfKey = strlen(key)+1;
    item->pair.key = malloc(sizeOfKey);

    if (item->pair.key == NULL) {
        free(item);
        return NULL;
    }
    strcpy((char * restrict)item->pair.key, key);

    size_t hash = htab_hash_function(key) % t->arr_size;
    if (t->arr_ptr[hash] == NULL) {
        t->arr_ptr[hash] = item;
    }
    else {
        struct htab_item *buffer = t->arr_ptr[hash];
        while (buffer->next != NULL) {
            buffer = buffer->next;
        }
        buffer->next = item;
    }
    t->size++;

    return &(item->pair);
}