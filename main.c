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
        
        //dibujar ruta//leer rom

        //capaz es mejor hacerla como primitiva, la idea es tener un puntero a esta funcion para leer las roms
        //Todavia la estoy pensando, acepto sugerencias
        imagen_t *ruta= imagen_generar(512,128,0);
            imagen_leer_ruta("roms/6840.rom",ruta,5);
            imagen_leer_ruta("roms/6840.rom",ruta,6);
            imagen_leer_ruta("roms/6840.rom",ruta,7);
            imagen_leer_ruta("roms/6840.rom",ruta,8);
        
        imagen_pegar(cuadro, ruta, 150,150 );
        imagen_destruir(ruta);
        

        // Procedemos a dibujar a pantalla completa:
        imagen_t *cuadro_escalado = imagen_escalar(cuadro, VENTANA_ANCHO, VENTANA_ALTO);
        imagen_a_textura(cuadro_escalado, canvas);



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

