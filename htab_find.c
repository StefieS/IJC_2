// htab_find.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

htab_pair_t *htab_find(const htab_t *t, htab_key_t key) {
    if (t == NULL ) {
        return NULL;
    }
    size_t hash = htab_hash_function(key) % t->arr_size;

    struct htab_item *item = t->arr_ptr[hash];
    
    while (item != NULL) {

        if (strcmp(item->pair.key, key)==0) {
            return &(item->pair);
        }
        item = item->next; 
    }
    return NULL;
}