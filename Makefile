# use make run para compilar e rodar
# use make clean para apagar os arquivos .o e o executavel

all: prog

prog: main.o matriz.o analisador.o
	gcc -o prog main.o matriz.o analisador.o

main.o: main.c automato.h
	gcc -o main.o -c main.c

matriz.o: matriz.c automato.h
	gcc -o matriz.o -c matriz.c

analisador.o: analisador.c automato.h
	gcc -o analisador.o -c analisador.c

clean:
	rm -f *.o prog saida.txt

run: prog
	./prog tabela.csv entrada.txt saida.txt