#ifndef MOTO_H
#define MOTO_H

#include "imagen.h"
#include "pixel.h"
/*
Este TDA maneja únicamente la moto y sus cuestiones internas (posicion relativa al inicio,
velocidad en unidades genéricas, qué figuras la representan y cuando/como representarlas, etc.)

Las figuras usadas para representar la moto son 7: una para cuando va derecho (img 0), 
3 que componen la animacion "girar a la izquierda" (img 1-3) y 
3 que componen la animacion de giro a la derecha (img 4-6), cualquier otro efecto que se desee lograr
debe hacerse cambiando los colores de las figuras mediante las paletas correspondientes
*/
typedef struct moto moto_t;

//inicializa la moto, seteando su posicion y velocidad en 0 y cargando las 7 figuras que componen la representacion grafica de la moto
moto_t *moto_init(imagen_t * sprites[7]);
//acelera la moto 2 unidades de velocidad
void moto_acelerar(moto_t *moto);
//Desacelera la moto si no esta acelerando
// void moto_desacelerar(moto_t *moto);
//frena la moto 2 unidades de velocidad
void moto_frenar(moto_t *moto,float intensidad);
//hace girar la moto a la izquierda
void moto_girar_izquierda(moto_t *moto);
//hace girar la moto a la derecha
void moto_girar_derecha(moto_t *moto);
//devuelve un puntero a la representación actual de la moto
imagen_t *moto_dibujar(moto_t *moto, const pixel_t paleta[]);
//baja la velocidad de la moto a 0
void moto_chocar(moto_t *moto);
float moto_get_velocidad(moto_t *moto);
float moto_get_posicionx(moto_t *moto);
float moto_get_deltax(moto_t *moto);
float moto_get_posiciony(moto_t *moto);
//aumenta la posicion de la moto en 'velocidad' unidades de posicion, tambien desacelera la moto una ud. de velocidad
void moto_avanzar(moto_t *moto);
//devuelve < 0 si gira a la izquierda, > 0 si gira a la derecha o 0 si va derecho
int moto_get_direccion_de_giro(moto_t *moto);
bool moto_esta_frenando(moto_t * moto);
//libera la memoria que contiene a la moto
void moto_destruir(moto_t *moto);
//setea la velocidad de la moto libre de las restricciones de moto_frenar
void moto_set_velocidad(moto_t *moto, float vel);
//setea la posicion e intensidad de giro a su posicion neutral
void moto_enderezar (moto_t *moto);
void moto_set_posiciony(moto_t *moto, float valor);
void moto_mover_posiciony(moto_t *moto, float valor);

#endif
