main: main.c main.o pixel.c pixel.o imagen.c imagen.o
	gcc -c pixel.c -Wall -Werror -std=c99 -pedantic -lm
	gcc -c imagen.c -Wall -Werror -std=c99 -pedantic -lm
	gcc -c main.c -Wall -Werror -std=c99 -pedantic -lm -lSDL2
	gcc -c paleta.c -Wall -Werror -std=c99 -pedantic -lm
	gcc -c fondo.c -Wall -Werror -std=c99 -pedantic -lm
	gcc main.o imagen.o pixel.o fondo.o paleta.o -o main.exe -lm -lSDL2

clean:
	rm *.o
	rm main.exe
	rm *.ppm