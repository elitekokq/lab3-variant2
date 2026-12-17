lab3: main.o input.o program.o operations.o program2.o operations2.o
	clang main.o input.o program.o operations.o program2.o operations2.o -o lab3

main.o: main.c lab3.h
	clang -c main.c

input.o: input.c lab3.h
	clang -c input.c

program.o: program.c lab3.h
	clang -c program.c

operations.o: operations.c lab3.h
	clang -c operations.c

program2.o: program2.c lab3.h operations2.h
	clang -c program2.c

operations2.o: operations2.c operations2.h
	clang -c operations2.c

run: lab3
	./lab3
clean:
	rm -f *.o lab3
