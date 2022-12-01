#include "moto.h"
#include "config.h"
typedef enum 
{
    GIRANDO_IZQUIERDA, 
    YENDO_DERECHO, 
    GIRANDO_DERECHA,
    FRENANDO_Y_GIRANDO_IZQUIERDA, 
    FRENANDO_Y_YENDO_DERECHO, 
    FRENANDO_Y_GIRANDO_DERECHA
    } giro;

typedef struct
{
    giro direccion;
    size_t intensidad;
}giro_t;

struct moto  
{
    float velocidad;
    float posicionx;
    float posiciony;
    imagen_t *sprites[7];
    size_t current_sprite;
    giro_t status;
    uint8_t frenando;
};

moto_t *moto_init(imagen_t * sprites[7])
{
    moto_t *output = malloc(sizeof(moto_t));
    if (output == NULL)
        return NULL;
    output->velocidad = 0;
    output->posicionx = 0;
    output->posiciony = 0;
    output->frenando = false;
    output->status.direccion= YENDO_DERECHO;
    output->current_sprite = 0;
    for(size_t i = 0; i < 7; i++)
    output->sprites[i] = sprites[i];

    return output; 
}

void moto_acelerar(moto_t *moto)
{
    if ((!((moto->posiciony>215||moto->posiciony<-215) && moto->velocidad >92)))
        moto->velocidad= (90/JUEGO_FPS) + (279.0-((279.0-moto->velocidad)*powf(2.71828,-0.224358/JUEGO_FPS)));
}



void moto_frenar(moto_t *moto, float intensidad)
{
    moto->frenando = 2;
    if (moto->velocidad > 80)
        moto->velocidad-=intensidad;

    if (moto->status.direccion == GIRANDO_DERECHA)
        (moto->status.direccion) = FRENANDO_Y_GIRANDO_DERECHA;

    else if (moto->status.direccion == GIRANDO_DERECHA)
        moto->status.direccion = FRENANDO_Y_GIRANDO_DERECHA;
    
    else if(moto->status.direccion == YENDO_DERECHO)
        moto->status.direccion = FRENANDO_Y_YENDO_DERECHO;
}
void moto_girar_izquierda(moto_t *moto)
{
    if (moto->status.direccion == GIRANDO_DERECHA || FRENANDO_Y_GIRANDO_DERECHA)
        moto->status.intensidad = 0;

    moto->status.direccion = GIRANDO_IZQUIERDA;

    if (moto->status.intensidad <=3)
        moto->status.intensidad++;
        
    moto->posiciony-=3 + 6 * (moto->status.intensidad - 1);
}
void moto_girar_derecha(moto_t *moto)
{
    if (moto->status.direccion == GIRANDO_IZQUIERDA || FRENANDO_Y_GIRANDO_IZQUIERDA)
        moto->status.intensidad = 0;

    moto->status.direccion = GIRANDO_DERECHA;

    if (moto->status.intensidad <=3)
        moto->status.intensidad++;

    moto->posiciony+=3 + 6 * (moto->status.intensidad - 1);
}


imagen_t *moto_dibujar(moto_t *moto, const pixel_t paleta[])
{
    
    if (moto->status.direccion == YENDO_DERECHO || moto->status.direccion == FRENANDO_Y_YENDO_DERECHO)
    {
        imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[0]), imagen_get_alto(moto->sprites[0]), 0);
        imagen_pegar_con_paleta(output, moto->sprites[0], 0, 0, paleta);
        moto->current_sprite = 0;
        return output;
    }

    else if ((moto->status.direccion == GIRANDO_DERECHA || moto->status.direccion == FRENANDO_Y_GIRANDO_DERECHA))
    {
        moto->status.direccion = YENDO_DERECHO;
        if (moto->current_sprite == 3)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[3]), imagen_get_alto(moto->sprites[3]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[3], 0, 0, paleta);
            return output;
        }
        else if (moto->current_sprite == 2)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[3]), imagen_get_alto(moto->sprites[3]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[3], 0, 0, paleta);
            moto->current_sprite = 3;
            return output;
        }
        else if (moto->current_sprite == 1)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[2]), imagen_get_alto(moto->sprites[2]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[2], 0, 0, paleta);
            moto->current_sprite = 2;
            return output;
        }
        else
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[1]), imagen_get_alto(moto->sprites[1]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[1], 0, 0, paleta);
            moto->current_sprite = 1;
            return output;
        }
    }

    else
    {
        moto->status.direccion = YENDO_DERECHO;
        if (moto->current_sprite == 6)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[6]), imagen_get_alto(moto->sprites[6]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[6], 0, 0, paleta);
            return output;
        }
        else if (moto->current_sprite == 5)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[6]), imagen_get_alto(moto->sprites[6]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[6], 0, 0, paleta);
            moto->current_sprite = 6;
            return output;
        }
        else if (moto->current_sprite == 4)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[5]), imagen_get_alto(moto->sprites[5]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[5], 0, 0, paleta);
            moto->current_sprite = 5;
            return output;
        }
        else
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[4]), imagen_get_alto(moto->sprites[4]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[4], 0, 0, paleta);
            moto->current_sprite = 4;
            return output;
        }
    }
        
}
void moto_chocar(moto_t *moto)
{
    moto->velocidad = 0;
}
float moto_get_velocidad(moto_t *moto)
{
    return moto->velocidad;
}
float moto_get_posicionx(moto_t *moto)
{
    return moto->posicionx;
}
float moto_get_posiciony(moto_t *moto)
{
    return moto->posiciony;
}
void moto_avanzar(moto_t *moto)
{
    moto->posicionx+=(moto->velocidad/3.6)*(1.0/JUEGO_FPS);

    if (moto->velocidad > 81)
        moto->velocidad-=90/JUEGO_FPS;

    if (moto->velocidad < 80)
        moto_acelerar(moto);
    
    if (moto->frenando)
        moto->frenando--;
}

bool moto_esta_frenando(moto_t * moto)
{
    return moto->frenando;
}

uint8_t moto_intensidad_de_giro(moto_t *moto)
{
    return moto->status.intensidad;
}
void moto_destruir(moto_t *moto)
{
    for (size_t i = 0; i < 7; i++)
        imagen_destruir(moto->sprites[i]);
    
    free (moto);
}