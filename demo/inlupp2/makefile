FLAGS = -pedantic -g -Wall -Wextra
CC = gcc
MEM = valgrind --leak-check=full 
GCOV = -fprofile-arcs -ftest-coverage

webstore_main: webstore_main.c webstore_ui.o hash_table.o linked_list.o iterator.o webstore.o utils.o merchendise.o cart.o  \
	       shelf.o
	$(CC) $(FLAGS) $^ -o $@

webstore_test: webstore_test.c hash_table.o linked_list.o iterator.o webstore.o utils.o merchendise.o cart.o  \
	       shelf.o
	$(CC) $(FLAGS) $^ -o $@ -lcunit 

run_%: %
	./$<

mem_%: %
	$(MEM) ./$<

ui_test: webstore_main
	./webstore_main < webstoretest.txt

mem_ui_test: webstore_main
	$(MEM) ./webstore_main < memtest.txt

%.o: %.c 
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -f *.o webstore_test webstore_main

gcov_test: webstore_test.c hash_table.o linked_list.o iterator.o webstore.c utils.o merchendise.c cart.c  \
	       shelf.c
	$(CC) $(GCOV) -o program $^ -lcunit

ioopm_mem: webstore_main
	valgrind --tool=massif --massif-out-file=massif12_10_25.out ./webstore_main < memtest.txt
	ms_print massif12_10_25.out > massif12_10_25.txt