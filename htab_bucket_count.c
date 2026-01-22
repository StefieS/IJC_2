// htab_bucket_count.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>
#include "htab.h"
#include "htab_private.h"

size_t htab_bucket_count(const htab_t *t) {
    if (t == NULL) {
        return 0;
    }

    return t->arr_size;
}