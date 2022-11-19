#ifndef MOTO_H
#define MOTO_H

#include "imagen.h"
#include "pixel.h"

typedef struct moto moto_t;

moto_t *moto_init(pixel_t *paleta, size_t anchos_sprites[], size_t altos_sprites[], bool leer_sprites(imagen_t *img[7], size_t anchos[7], size_t altos[7]));
void moto_acalerar(moto_t *moto);
void moto_frenar(moto_t *moto);
void moto_girar_izquierda(moto_t *moto);
void moto_girar_derecha(moto_t *moto);
imagen_t *moto_dibujar(moto_t *moto);
void moto_chocar(moto_t *moto);
float moto_get_velocidad(moto_t *moto);
float moto_get_posicion(moto_t *moto);
void moto_avanzar(moto_t *moto);

#endif