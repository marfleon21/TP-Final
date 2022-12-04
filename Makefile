CC = gcc
CFLAGS = -Wall -Werror -std=c99 -pedantic -g -c
LFLAGS = -lm -lSDL2

all:main

main: main.o paleta.o pixel.o imagen.o fondo.o moto.o ruta.o
	$(CC) main.o paleta.o pixel.o imagen.o fondo.o moto.o ruta.o -o hangon $(LFLAGS)
main.o: main.c imagen.h paleta.h fondo.h config.h ruta.h
	$(CC) $(CFLAGS) main.c $(LFLAGS)

playground: playground.o paleta.o pixel.o imagen.o fondo.o moto.o
	$(CC) playground.o paleta.o pixel.o imagen.o fondo.o moto.o -o playground $(LFLAGS)


imagen.o: imagen.c imagen.h
	$(CC) $(CFLAGS) imagen.c $(LFLAGS)

figruta.o: figruta.c figruta.h
	$(CC) $(CFLAGS) figruta.c $(LFLAGS)

moto.o: moto.c moto.h
	$(CC) $(CFLAGS) moto.c $(LFLAGS)

pixel.o: pixel.c pixel.h
	$(CC) $(CFLAGS) pixel.c $(LFLAGS)

paleta.o: paleta.c paleta.h
	$(CC) $(CFLAGS) paleta.c $(LFLAGS)

fondo.o: fondo.c fondo.h
	$(CC) $(CFLAGS) fondo.c $(LFLAGS)

ruta.o: ruta.c ruta.h
	$(CC) $(CFLAGS) ruta.c $(LFLAGS)

clean:
	rm *o
	rm hangon