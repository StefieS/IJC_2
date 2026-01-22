// io.c
// Řešení IJC-DU1, příklad a), 3.3.2024
// Autor: Mikuláš Lešiga, FIT
// Přeloženo: gcc 10.2
// ...popis příkladu - poznámky, omezení, atd
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>


int read_word(char *s, int max, FILE *f) {

    int c;

   
    while ((c = getc(f)) != EOF && isspace(c)) ;
    
    // Check if file is at the end
    if (c == EOF) {
        return EOF;
    }

    s[0] = c; // storing first

    int length = 1;

    for (;(c = getc(f)) != EOF && !isspace(c);length++) {
        s[length] = c;
        
        if (length == max - 1) {
            s[length] = '\0';

            // Skip rest of the word
            while ((c = getc(f)) != EOF && !isspace(c)) ;
            return strlen(s);
        }
    }

    s[length] = '\0';

    return strlen(s);

}