// htab_init.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

htab_t *htab_init(const size_t n) {
    htab_t *t = malloc(sizeof(*t));
    if (t == NULL) {
        return NULL;
    }
    t->arr_ptr = malloc(sizeof(*t->arr_ptr)*n);

     if (t->arr_ptr == NULL) {
        free(t);
        return NULL;
    }

    for (size_t i=0; i<n ;i++) {
        t->arr_ptr[i] = NULL;
    }
    t->size = 0;
    t->arr_size = n;

    return t;
}