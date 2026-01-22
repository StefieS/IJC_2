# Makefile
# Řešení IJC-DU1, příklad a), 3.3.2024
# Autor: Mikuláš Lešiga, FIT
# Přeloženo: gcc 10.2
# ...popis příkladu - poznámky, omezení, atd
CC=gcc
CFLAGS= -O2 -g -std=c11 -pedantic -Wall -Wextra -fPIC
CFLAGSN= -O2 -g -std=c11 -pedantic -Wall -Wextra

HTAB_OBJS = htab_bucket_count.o htab_clear.o htab_erase.o htab_find.o htab_for_each.o htab_free.o htab_hash_function.o htab_init.o htab_lookup_add.o htab_size.o htab_statistics.o

.PHONY: all clean zip run

all: tail wordcount wordcount-dynamic

libhtab.a: $(HTAB_OBJS)
	ar rcs $@ $^

libhtab.so: $(HTAB_OBJS)
	$(CC) $(CFLAGS) -shared $^ -o $@

htab_bucket_count.o: htab_bucket_count.c htab.h htab_private.h
htab_clear.o: htab_clear.c htab.h htab_private.h
htab_erase.o: htab_erase.c htab.h htab_private.h
htab_find.o: htab_find.c htab.h htab_private.h
htab_for_each.o: htab_for_each.c htab.h htab_private.h
htab_free.o: htab_free.c htab.h htab_private.h
htab_hash_function.o: htab_hash_function.c
htab_init.o: htab_init.c htab.h htab_private.h
htab_lookup_add.o: htab_lookup_add.c htab.h htab_private.h
htab_size.o: htab_size.c htab.h htab_private.h
htab_statistics.o: htab_statistics.c htab.h htab_private.h
io.o: io.c

tail: tail.c
	$(CC) $(CFLAGSN) $^ -o $@

wordcount: wordcount.o libhtab.a io.o
	$(CC) $(CFLAGSN) -static $^ -o $@

wordcount-dynamic: wordcount.o libhtab.so io.o
	$(CC) $(CFLAGSN) $^ -o $@


run: tail wordcount wordcount-dynamic
	./wordcount <tail.c
	export LD_LIBRARY_PATH="." && ./wordcount-dynamic <tail.c
	./tail <wordcount.c

clean:
	rm -f *.o *.zip wordcount wordcount-dynamic tail libhtab.a libhtab.so

zip:
	zip xlesigm00.zip *.c *.h Makefile
