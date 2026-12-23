CC=gcc
CFLAGS=-Wall

OBJ=main.o lexico.o entrada.o ts.o errores.o sintactico.o

main: $(OBJ)
	$(CC) $(CFLAGS) -o main $(OBJ)

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

lexico.o: lexico.c
	$(CC) $(CFLAGS) -c lexico.c

entrada.o: entrada.c
	$(CC) $(CFLAGS) -c entrada.c

ts.o: ts.c
	$(CC) $(CFLAGS) -c ts.c

errores.o: errores.c
	$(CC) $(CFLAGS) -c errores.c

sintactico.o: sintactico.c
	$(CC) $(CFLAGS) -c sintactico.c

clean:
	rm -f *.o main