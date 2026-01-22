// htab_free.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

void htab_free(htab_t *t) {
    if (t == NULL) {
        return;
    }

    htab_clear(t);
    free(t->arr_ptr);
    free(t);
}
