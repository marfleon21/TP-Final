#include "moto.h"
#include "config.h"

typedef struct
{
    int direccion;
    size_t intensidad;
}giro_t; 



struct moto  
{
    float velocidad;
    float posicionx;
    float posicionxanterior;
    float posiciony;
    imagen_t *sprites[7];
    size_t current_sprite;
    giro_t status;
    uint8_t frenando;
    bool acelerando;
};

moto_t *moto_init(imagen_t * sprites[7])
{
    moto_t *output = malloc(sizeof(moto_t));
    if (output == NULL)
        return NULL;
    output->velocidad = 0;
    output->posicionx = 0;
    output->posicionxanterior=0;
    output->posiciony = 0;
    output->frenando = false;
    output->status.direccion = 0;
    output->current_sprite = 0;
    for(size_t i = 0; i < 7; i++)
    output->sprites[i] = sprites[i];

    return output; 
}

void moto_acelerar(moto_t *moto)
{
    if ((!((moto->posiciony>215||moto->posiciony<-215) && moto->velocidad >92)))
        moto->velocidad=  (90/JUEGO_FPS) +  (279.0-((279.0-moto->velocidad)*powf(2.71828,-0.224358/JUEGO_FPS)));
    moto->acelerando = true;
}



void moto_frenar(moto_t *moto, float intensidad)
{
    moto->frenando = 2;
    if (moto->velocidad > 80 + intensidad)
        moto->velocidad-=intensidad;

    /* if (moto->status.direccion == GIRANDO_DERECHA)
        (moto->status.direccion) = FRENANDO_Y_GIRANDO_DERECHA;

    else if (moto->status.direccion == GIRANDO_DERECHA)
        moto->status.direccion = FRENANDO_Y_GIRANDO_DERECHA;
    
    else if(moto->status.direccion == YENDO_DERECHO)
        moto->status.direccion = FRENANDO_Y_YENDO_DERECHO; */
}
void moto_girar_izquierda(moto_t *moto)
{
    if (moto->status.direccion > 0 || (moto->status.direccion == 0 && moto->status.intensidad == 0))
    {
        moto->status.intensidad = 0;
        moto->status.direccion = -1;
    }
    // moto->status.direccion = GIRANDO_IZQUIERDA;

    if (moto->status.intensidad <3)
        moto->status.intensidad++;
    moto->status.intensidad++;
        
    moto->posiciony-=3 + 6 * (moto->status.intensidad - 2);
}
void moto_girar_derecha(moto_t *moto)
{
    if (moto->status.direccion < 0 || (moto->status.direccion == 0 && moto->status.intensidad == 0))
    {
        moto->status.intensidad = 0;
        moto->status.direccion = 1;
    }
    // moto->status.direccion = GIRANDO_IZQUIERDA;

    if (moto->status.intensidad <3)
        moto->status.intensidad++;
    moto->status.intensidad++;
        
    moto->posiciony+=3 + 6 * (moto->status.intensidad - 2);
}


imagen_t *moto_dibujar(moto_t *moto, const pixel_t paleta[])
{
    if ((moto->status.direccion > 0)) 
    {
        if (moto->status.intensidad > 0)
            moto->status.intensidad--;   
        if (moto->current_sprite ==  moto->status.intensidad)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[moto->status.intensidad], 0, 0, paleta);
            return output;
        }
        else if (moto->current_sprite < moto->status.intensidad)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[moto->status.intensidad], 0, 0, paleta);
            moto->current_sprite++;
            return output;
        }
        else
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[moto->status.intensidad], 0, 0, paleta);
            moto->current_sprite--;
            return output;
        }
        moto->status.direccion = 0;
    }

    else if ((moto->status.direccion < 0))
    {
        if (moto->status.intensidad > 0)
            moto->status.intensidad--;   
        if (moto->current_sprite ==  moto->status.intensidad)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[3+moto->status.intensidad], 0, 0, paleta);
            return output;
        }
        else if (moto->current_sprite < moto->status.intensidad)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[3+moto->status.intensidad], 0, 0, paleta);
            moto->current_sprite++;
            return output;
        }
        else if (moto->current_sprite > moto->status.intensidad && moto->status.intensidad == 0)
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[moto->status.intensidad], 0, 0, paleta);
            return output;
            moto->current_sprite--;
        }
        else
        {
            imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[moto->status.intensidad]), imagen_get_alto(moto->sprites[moto->status.intensidad]), 0);
            imagen_pegar_con_paleta(output, moto->sprites[3+moto->status.intensidad], 0, 0, paleta);
            moto->current_sprite--;
            return output;
        }
        moto->status.direccion = 0;
    } 
        else /*moto va derecho*/
    {
        imagen_t * output = imagen_generar(imagen_get_ancho(moto->sprites[0]), imagen_get_alto(moto->sprites[0]), 0);
        imagen_pegar_con_paleta(output, moto->sprites[0], 0, 0, paleta);
        moto->current_sprite = 0;
        return output;
    }
        
}
void moto_chocar(moto_t *moto)
{
    //por 5 segundos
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
float moto_get_deltax(moto_t *moto){
    return moto->posicionx-moto->posicionxanterior;
}
float moto_get_posiciony(moto_t *moto)
{
    return moto->posiciony;
}
void moto_avanzar(moto_t *moto)
{
    moto->posicionxanterior=moto->posicionx;
    moto->posicionx+=(moto->velocidad/3.6)*(1.0/JUEGO_FPS);

    if (moto->velocidad > 81 /* && !moto->acelerando */)
        moto->velocidad-=90/JUEGO_FPS;

    if (moto->velocidad < 80)
        moto_acelerar(moto);

        
    // moto->acelerando = false;
    if (moto->frenando)
        moto->frenando--;
}

bool moto_esta_frenando(moto_t * moto)
{
    return moto->frenando;
}

int moto_get_direccion_de_giro(moto_t *moto)
{
    return moto->status.direccion;
}
void moto_destruir(moto_t *moto)
{
    for (size_t i = 0; i < 7; i++)
        imagen_destruir(moto->sprites[i]);
    
    free (moto);
}