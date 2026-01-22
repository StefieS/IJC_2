// htab_clear.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

void htab_clear(htab_t *t) {
    if (t == NULL) {
        return;
    }

    for (size_t i=0; i < t->arr_size; i++ ) {
    struct htab_item *item = t->arr_ptr[i];
        while (item != NULL) { 
            struct htab_item *buffer =item;
            item = item->next;
            free((void *)buffer->pair.key);
            free(buffer);
        }
        t->arr_ptr[i]=NULL;
    }
    t->size=0;
}