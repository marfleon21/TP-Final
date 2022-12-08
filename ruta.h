#ifndef RUTA_H
#define RUTA_H

#include <stdbool.h>
#include <stddef.h>
#include "imagen.h"

struct figura_en_ruta {
    uint8_t figura;     // Se deja libertad para definir esto como un enum donde corresponda
    size_t paleta;
    int y;
    bool reflejar;
};

struct ruta {
    float radio_curva;
    size_t indice_figura;
};

extern const struct figura_en_ruta figuras_en_ruta[];
extern const struct ruta ruta[4200 + 70];

//se le deben pasar como parametros el array figuras_en_ruta y una posicion de la ruta en especifico 
//(ej. ruta[512]), así como las imagenes y paletas de 16 colores usadas para representar las distintas figuras 
//devuelve una imagen a ser pegada donde diga get posicion y de pegado
imagen_t *dibujar_figura (const struct figura_en_ruta figuras_en_ruta[], const struct ruta ruta, imagen_t *dibujos_figuras[]/* , const pixel_t paletas[][16] */);
float ruta_get_r (struct ruta ruta);
int get_posiciony_de_pegado(const struct figura_en_ruta figuras_en_ruta[], const struct ruta ruta);
int ruta_get_figura_actual (struct ruta ruta);
int figura_get_dibujo (struct figura_en_ruta figura);
size_t ruta_get_paleta(struct ruta ruta);

#endif
