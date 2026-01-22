// htab_hash_function.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdlib.h>

#ifdef HASHTEST

// hash function pre chlubakof 
size_t htab_hash_function(const char *str) {
    size_t h = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        h += (int)str[i];
    }

    return h;
}


#else

// sdbm
size_t htab_hash_function(const char *str) {
    int h = 0;
    const unsigned char *p;

    for (p = (const unsigned char*)str; *p != '\0'; p++) {
        h = 65599 * h + *p;
    }

    return h;
}

#endif