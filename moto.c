#include "moto.h"

typedef enum 
{
    GIRANDO_IZQUIERDA, 
    YENDO_DERECHO, 
    GIRANDO_DERECHA,
    FRENANDO_Y_GIRANDO_IZQUIERDA, 
    FRENANDO_Y_YENDO_DERECHO, 
    FRENANDO_Y_GIRANDO_DERECHA
    } giro;

struct moto  
{
    float velocidad;
    float posicion;
    imagen_t *sprites[7];
    size_t current_sprite;
    giro status;
};

bool leer_sprites_de_ROM(char *PATH, imagen_t *output[], size_t anchos[4], size_t altos[4], size_t posiciones[4])
{
    /*FILE *input = fopen(PATH, "rb");

    if (input == NULL)
    {
        return false;
    }

    for (size_t n = 0; n < 4; n++)
    {
        output[n] = imagen_generar(anchos[n], altos[n], 0);
        if (output[n] == NULL)
            for (size_t d = 0; d < n; d++)
                imagen_destruir(output[d]);
    }


    fclose(input);
    */return true;
}

moto_t *moto_init(pixel_t *paleta, size_t anchos_sprites[7], size_t altos_sprites[7], bool leer_sprites(imagen_t *img[7], size_t anchos[7], size_t altos[7]))
{
    moto_t *output = malloc(sizeof(moto_t));
    if (output == NULL)
        return NULL;
    output->velocidad = 0;
    output->posicion = 0;
    output->status = YENDO_DERECHO;
    output->current_sprite = 0;

    if (!leer_sprites(output->sprites, anchos_sprites, altos_sprites))
    {
        free(output);
        return NULL;
    }
    return output;

    
}
void moto_acalerar(moto_t *moto)
{
    moto->velocidad+=2;
}
void moto_frenar(moto_t *moto)
{
    if (moto->velocidad > 0)
        moto->velocidad--;

    if (moto->status = GIRANDO_DERECHA)
        moto->status = FRENANDO_Y_GIRANDO_DERECHA;

    else if (moto->status = GIRANDO_DERECHA)
        moto->status = FRENANDO_Y_GIRANDO_DERECHA;
    
    else if(moto ->status = YENDO_DERECHO)
        moto->status = FRENANDO_Y_YENDO_DERECHO;
}
void moto_girar_izquierda(moto_t *moto);
void moto_girar_derecha(moto_t *moto);
imagen_t *moto_dibujar(moto_t *moto);
void moto_chocar(moto_t *moto);

float moto_get_velocidad(moto_t *moto)
{
    return moto->velocidad;
}
float moto_get_posicion(moto_t *moto)
{
    return moto->posicion;
}
void moto_avanzar(moto_t *moto)
{
    moto->posicion++;

    if(moto->velocidad > 0)
        moto->velocidad--;
}