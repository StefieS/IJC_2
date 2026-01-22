// wordcount.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <stdio.h>
#include <stdlib.h>
#include "htab.h"
#include "io.h"

#define MAX_LINE_LENGTH 256
// print word and value
void print_pair(htab_pair_t *pair) {
    printf("%s\t%d\n", pair->key, pair->value);
}

int main() {
    htab_t *t = htab_init(10099); // vybral som 10999 pretoze som niekde cital ze najlepsie 1.3 x vstup a najblizsie prvocislo
                                 // ale neviem vstup tak som si povedal ze najblizsie prvocislo ku 10 000
    char input[MAX_LINE_LENGTH+2]; 
    int length = 0;
    bool ONLY_ONCE = false;


    //readin and truncating lines
    while((length = read_word(input, MAX_LINE_LENGTH, stdin)) != EOF) {
        if (length == MAX_LINE_LENGTH - 1 && !ONLY_ONCE) {
            ONLY_ONCE = true;
            fprintf(stderr, "Error: Line too long, truncated\n");
        }

        htab_pair_t *pair = htab_lookup_add(t, input);
        pair->value++;
    }

    #ifdef STATISTICS
    htab_statistics(t); // statistics if compiled with DSTATISTICS
    #endif
    htab_for_each(t, &print_pair);
    htab_free(t);
    return 0;
}
