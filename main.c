#include <SDL2/SDL.h>
#include <stdbool.h>

#include "config.h"
#include "imagen.h"

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    SDL_CreateWindowAndRenderer(VENTANA_ANCHO, VENTANA_ALTO, 0, &window, &renderer);
    SDL_SetWindowTitle(window, "Hang-On");

    SDL_Texture * texture = SDL_CreateTexture(renderer,
    SDL_PIXELFORMAT_RGB444, SDL_TEXTUREACCESS_STATIC, VENTANA_ANCHO, VENTANA_ALTO);
    uint16_t canvas[VENTANA_ALTO * VENTANA_ANCHO];

    int dormir = 0;

    // BEGIN código del alumno
    double x = -10;
    bool acelerar = false;
    bool frenar = false;
    bool doblar_derecha =false;
    bool doblar_izquierda = false;
    // END código del alumno

    unsigned int ticks = SDL_GetTicks();
    while(1) {
        if(SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                break;
            // BEGIN código del alumno
            if (event.type == SDL_KEYDOWN) {
                // Se apretó una tecla
                switch(event.key.keysym.sym) {
                    case SDLK_UP:
                        acelerar = true;
                        break;
                    case SDLK_DOWN:
                        frenar = true;
                        break;
                    case SDLK_RIGHT:
                        doblar_derecha = true;
                        break;
                    case SDLK_LEFT:
                        doblar_izquierda =true;
                        break;
                    case SDLK_ESCAPE:
                        SDL_DestroyRenderer(renderer);
                        SDL_DestroyWindow(window);
                        SDL_Quit();
                        return 0;
                    //boton para salir del juego
                    
                }
            }
            else if (event.type == SDL_KEYUP) {
                // Se soltó una tecla
                switch(event.key.keysym.sym) {
                    case SDLK_UP:
                        acelerar = false;
                        break;
                    case SDLK_DOWN:
                        frenar =false;
                        break;
                    case SDLK_RIGHT:
                        doblar_derecha =false;
                        break;
                    case SDLK_LEFT:
                        doblar_izquierda =false;
                        break;
                }
            }
            // END código del alumno
            continue;
        }

        // BEGIN código del alumno
        imagen_t *cuadro = imagen_generar(320, 224, 0x00f);
        //dibujar ruta
        /*FILE *archivo_r=fopen("roms/6840.rom","rb");
            if(archivo_r==NULL){
            return false;
            }
        for(size_t imagenes=0;imagenes<CANTIDAD_TESELAS;imagenes++){
        for(size_t fil=0;fil<ALTO_TESELA;fil++){

            fread(&leidos,sizeof(uint8_t),1,archivo_r);

            for(size_t col=0;col<ANCHO_TESELA;col++){

                pixelaux = imagen_get_pixel(teselas[imagenes],col,fil);
                pixelaux |=(((leidos & ((MASK_TESELAS >> col)))>>(7-col))<<2);
                imagen_set_pixel(teselas[imagenes],col,fil, pixelaux);
            }    
        }
    }*/
        //Esto es lo que hacen los controles cuando los tocas
        if(frenar)
            x-=1;
        if(doblar_derecha)
            x+=5;
        if(doblar_izquierda)
            x-=5;
        if(acelerar)
            x += 1;
        if(x<-10)
            x=320;
        if(x > 320)
            x = -10;

        imagen_t *cuadrado = imagen_generar(60, 60, 0xfff);
        imagen_pegar(cuadro, cuadrado, x, (224 - 80) );
        imagen_destruir(cuadrado);

        // Procedemos a dibujar a pantalla completa:
        imagen_t *cuadro_escalado = imagen_escalar(cuadro, VENTANA_ANCHO, VENTANA_ALTO);
        // Hay que implementar esta función que dibuja de forma eficiente:
        //imagen_a_textura(cuadro_escalado, canvas);
        // Como todavía no la tenemos lo hacemos de forma ineficiente con primitivas:
        for(size_t f = 0; f < imagen_get_alto(cuadro_escalado); f++)
            for(size_t c = 0; c < imagen_get_ancho(cuadro_escalado); c++)
                canvas[f * imagen_get_ancho(cuadro_escalado) + c] = imagen_get_pixel(cuadro_escalado, c, f);
        // Implementar imagen_a_textura() cuanto antes!

        imagen_destruir(cuadro_escalado);
        imagen_destruir(cuadro);

        // END código del alumno

        SDL_UpdateTexture(texture, NULL, canvas, VENTANA_ANCHO * sizeof(uint16_t));
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
        ticks = SDL_GetTicks() - ticks;
        if(dormir) {
            SDL_Delay(dormir);
            dormir = 0;
        }
        else if(ticks < 1000 / JUEGO_FPS)
            SDL_Delay(1000 / JUEGO_FPS - ticks);
        else
            printf("Perdiendo cuadros\n");
        ticks = SDL_GetTicks();
    }

    // BEGIN código del alumno
    // No tengo nada que destruir.
    // END código del alumno

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}

