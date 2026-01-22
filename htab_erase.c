// htab_erase.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

bool htab_erase(htab_t *t, htab_key_t key) {
    if (t == NULL) {
        return false;
    }

    size_t hash = htab_hash_function(key) % t->arr_size;

    struct htab_item *item = t->arr_ptr[hash];
    struct htab_item *buffer = NULL;
    while (item != NULL) {
        if (strcmp(item->pair.key, key) == 0) {
            
            if (buffer != NULL) {
                buffer->next = item->next;
            } else {
                t->arr_ptr[hash] = NULL;
            }

            free((char *)item->pair.key);
            free(item);

            t->size--;
            return true;
        }

        buffer = item;
        item = item->next;
    }

    return false;
}