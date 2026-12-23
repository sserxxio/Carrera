EXEC = analizador
CC = gcc
CFLAGS = -Wall -Wextra -g

SRCS = analizadorLexico.c \
       analizadorSintactico.c \
       sistemaDeEntrada.c \
       TS.c \
       hashmap.c \
       errores.c \
       main.c

OBJS = $(SRCS:.c=.o)

HEADERS = analizadorLexico.h \
          analizadorSintactico.h \
          sistemaDeEntrada.h \
          definiciones.h \
          errores.h \
          hashmap.h \
          TS.h

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC)

valgrind: $(EXEC)
	valgrind --leak-check=full --show-leak-kinds=all ./$(EXEC)

run: $(EXEC)
	./$(EXEC)
