#include <SDL2/SDL.h>
#include <stdbool.h>

#include "config.h"
#include "imagen.h"
#include "fondo.h"
#include "paleta.h"
#include "moto.h"
#include "ruta.h"





bool leer_teselas(imagen_t *teselas[]);

bool ROM_leer_figuras(uint16_t * output);

// bool moto_leer_de_rom (imagen_t *output[7], uint16_t *input);
bool moto_leer_de_figuras(imagen_t *output[7], imagen_t *input[13]);
bool figuras_generar_imagenes(imagen_t *output[13], uint16_t *input) ;

imagen_t *generar_mosaico(imagen_t *teselas[], const pixel_t paleta[][8], size_t filas, size_t columnas, const uint16_t mosaico_teselas[filas][columnas], const uint8_t mosaico_paletas[filas][columnas]);

void imprimir_textos(imagen_t* cuadro, imagen_t *teselas[], moto_t *player, float tiempo, size_t *scr);

float posicion_v (float d);

float altura_h (float h0, float v);

float desplazamiento_ul (float ym, float v);

float desplazamiento_uc (float uc_anterior, float r, float v);

float posicion_u (float posicion_y, float v, float ur);

float distancia_de_moto (float v);

bool leer_ruta(char *rom,imagen_t *ruta);

void imprimir_gameover(imagen_t* cuadro, imagen_t *teselas[]);

void imprimir_goal(imagen_t* cuadro, imagen_t *teselas[]);

void iterar_figuras(imagen_t *cuadro, moto_t *player, imagen_t **dibujos_figuras);

void ymcurva(moto_t *moto, float r, float deltax);

void dibujar_semaforo(imagen_t *cuadro, float v, float ur ,imagen_t *figuras_dibujos[13], const pixel_t *paleta_viga, const pixel_t *paleta_semaforo, const pixel_t *paleta_cartel);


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
    //double x = -10;
    double xf1 = 320;
    double xf2 = 320;
    bool acelerar = false;
    bool frenar = false;
    bool doblar_derecha =false;
    bool doblar_izquierda = false;
    bool animacion = false;
    float contador_partida=5*JUEGO_FPS;
    float tiempo=75*JUEGO_FPS;
    float cuentachoque = 0;
    size_t scr=0;


    //----------genero-las-imágenes-por-fuera-del-while-para-leer-teselas-una-sola-vez-----------------------
    imagen_t *teselas[CANTIDAD_TESELAS];

    for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
        teselas[i] = imagen_generar(ANCHO_TESELA, ALTO_TESELA, 0);

    if(! leer_teselas(teselas)) {
        fprintf(stderr, "No se pudieron leer las teselas\n");

        for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
            imagen_destruir(teselas[i]);

        return 1;
    }

    imagen_t *fondo1 = generar_mosaico(teselas, paleta_3, FONDO1_FILAS, FONDO1_COLUMNAS, fondo1_mosaico, fondo1_paleta);
        if (fondo1 == NULL)
    {
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
            imagen_destruir(teselas[i]);
        
        return 1;
    }

    imagen_t *fondo2 = generar_mosaico(teselas, paleta_3, FONDO2_FILAS, FONDO2_COLUMNAS, fondo2_mosaico, fondo2_paleta);
    if (fondo2 == NULL)
    {
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
            imagen_destruir(teselas[i]);
        
        imagen_destruir(fondo1);
        
        return 1;
    }

    uint16_t *rom = malloc (229376 * sizeof(uint16_t));
    if(rom == NULL){
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++){
            imagen_destruir(teselas[i]);
        }
        imagen_destruir(fondo1);
        imagen_destruir(fondo2);
        fprintf(stderr, "memoria insuficiente para cargar las ROMs\n");
        return 1;
    }

    if(!ROM_leer_figuras(rom)){
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++){
        imagen_destruir(teselas[i]);
        }
        imagen_destruir(fondo1);
        imagen_destruir(fondo2);
        free(rom);

        fprintf(stderr, "no se pudieron leer las ROMs\n");
        return 1;
    }

    imagen_t *figuras_dibujos[13];
    if (!figuras_generar_imagenes(figuras_dibujos, rom)){
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++){
            imagen_destruir(teselas[i]);
        }
        imagen_destruir(fondo1);
        imagen_destruir(fondo2);
        free(rom);

        fprintf(stderr, "no se pudieron generar las figuras\n");
        return 1;
    }

    imagen_t * moto_figuras[7];
    if (!moto_leer_de_figuras(moto_figuras, figuras_dibujos)){
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++){
            imagen_destruir(teselas[i]);
        }
        imagen_destruir(fondo1);
        imagen_destruir(fondo2);
        free(rom);
        for (size_t i = 0; i < 13; i++){
            imagen_destruir(figuras_dibujos[i]);
        }
        fprintf(stderr, "no se leyó la figura de la moto");
        return 1;
    }
    moto_t *player = moto_init(moto_figuras);
        if (player == NULL)
    {
        for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
            imagen_destruir(teselas[i]);
        
        imagen_destruir(fondo1);
        imagen_destruir(fondo2);
        free(rom);
        for (size_t i = 0; i < 7; i++)
            imagen_destruir(moto_figuras[i]);
        for (size_t i = 4; i < 13; i++)
            imagen_destruir(figuras_dibujos[i]);
        return 1;
    }
//------------------------------------------------------------------------------------------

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

                        imagen_destruir(fondo1);
                        imagen_destruir(fondo2);
                        free(rom);
                        moto_destruir(player);
                        for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                            imagen_destruir(teselas[i]);
                        for(size_t i = 4; i < 13; i++)
                            imagen_destruir(figuras_dibujos[i]);
                        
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
        if (cuadro == NULL){
            break;
        }
        imagen_t *pasto = imagen_generar(1, 96, pixel12_crear(0, 13, 9));
        if (pasto == NULL){
            imagen_destruir (cuadro);
            break;
        }

        pixel_t colores_pasto[10] = {0x089, 0x099, 0x099, 0x0a9, 0x0a9, 0x0a9, 0x0b9, 0x0b9, 0x0c9, 0x0c9};
        for(size_t i = 0; i < 10; i++)
            imagen_set_pixel(pasto, 0, i, colores_pasto[i]);

        imagen_t *pasto_estirado = imagen_escalar(pasto, 320, 96);
            imagen_destruir(pasto);
                if (pasto_estirado == NULL){
            imagen_destruir (cuadro);
            //imagen_destruir(pasto);
            break;
        }


        //Esto es lo que hacen los controles cuando los tocas
        if(frenar)
            moto_frenar(player, 300/JUEGO_FPS);
        if(doblar_derecha)
        {
            moto_girar_derecha(player);

        }
        if(doblar_izquierda)
        {
            moto_girar_izquierda(player);

        }
        if(acelerar)
            moto_acelerar(player);


        float r=ruta_get_r(ruta[(size_t)moto_get_posicionx(player)]);
        xf1-=r;
        xf2-=(0.75*r);


        if (xf2 < -1216)
        {
            xf2 = 320;
            xf1 = 320;
        }
        if (xf2 > 320)
        {
            xf2 = -1216;
            xf1 = -1728;
        }
        //logica de la moto

        if(contador_partida>=0){
            moto_set_velocidad(player,0);
            moto_enderezar(player);
            if((contador_partida/JUEGO_FPS)>=2){
                dibujar_semaforo(cuadro, posicion_v(10), 0, figuras_dibujos, paleta_4[45], paleta_4[42], paleta_4[45]);
                
            }
            
            if((contador_partida/JUEGO_FPS)>=0&&(contador_partida/JUEGO_FPS<2)){
                dibujar_semaforo(cuadro, posicion_v(10), 0, figuras_dibujos, paleta_4[45], paleta_4[43], paleta_4[45]);
                    
            }

            

            contador_partida--;
        }



        if(moto_get_posicionx(player)>=4200){
        imprimir_goal(cuadro,teselas);
        imagen_destruir (cuadro);
        imagen_destruir(pasto);
        imagen_destruir(pasto_estirado);
        break;
        }
        //Hay que cortar la logica del juego(En una funcion?)
        

        if(tiempo<=1){
            moto_set_velocidad(player, 0);
            imprimir_gameover(cuadro,teselas);
            moto_enderezar (player);
            xf1 = 320;
            xf2 = 320;
        }else if(contador_partida <=0){
            tiempo--;
        }
        if (moto_get_posicionx(player)> 4150)
        {
            moto_set_velocidad(player, 0);
            imprimir_goal(cuadro, teselas);
            tiempo++;
            moto_enderezar (player);
            xf1 = 320;
            xf2 = 320;
        }
    // printf("%d  %lu\n", ruta_get_figura_actual(ruta[(size_t)moto_get_posicionx(player)]), imagen_get_ancho(figuras_dibujos[4+ruta_get_figura_actual(ruta[(size_t)moto_get_posicionx(player)])]));
        if (ruta_get_figura_actual(ruta[(size_t)moto_get_posicionx(player)])!=9999 && (((long)moto_get_posiciony(player) > get_posiciony_de_pegado(figuras_en_ruta, ruta[(size_t)moto_get_posicionx(player)]) - imagen_get_ancho(figuras_dibujos[4+figura_get_dibujo(figuras_en_ruta[ruta_get_figura_actual(ruta[(size_t)moto_get_posicionx(player)])])]) && moto_get_posiciony(player) > 0) || ((long)moto_get_posiciony(player) < get_posiciony_de_pegado(figuras_en_ruta, ruta[(size_t)moto_get_posicionx(player)]) + imagen_get_ancho(figuras_dibujos[4+figura_get_dibujo(figuras_en_ruta[ruta_get_figura_actual(ruta[(size_t)moto_get_posicionx(player)])])]) && moto_get_posiciony(player) < 0)))
            cuentachoque = 5*JUEGO_FPS;
        if (cuentachoque > 1)
        {
                moto_enderezar(player);
                moto_set_posiciony(player, 0);
                xf1 =320;
                xf2 =320;
                moto_set_velocidad(player, 0);
                cuentachoque--;
        }
        else if (cuentachoque > 0)
        {
            moto_set_velocidad(player, 1);
            cuentachoque--;
        }
        moto_avanzar(player);

        ymcurva(player, ruta_get_r(ruta[(size_t)moto_get_posicionx(player)]), moto_get_deltax(player));


        animacion=(((size_t)moto_get_posicionx(player)/4)%2);

        
        imagen_t *motarda = moto_dibujar(player, paleta_4[animacion + 2*moto_esta_frenando(player)]);
            if (motarda == NULL){
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++){
                    imagen_destruir(teselas[i]);
                }
                for(size_t i = 4; i < 13; i++){
                    imagen_destruir(figuras_dibujos[i]);
                }
                imagen_destruir(cuadro);
                return 1;
            }

        
            

        imagen_pegar(cuadro, pasto_estirado, 0, 128);
        imagen_pegar(cuadro, fondo2, xf2, 64);
        imagen_pegar (cuadro, fondo1, xf1, 112);

        imagen_destruir(pasto_estirado);

            //dibujar ruta
    
        imagen_t *ruta_imagen= imagen_generar(512,128,0);
        if (ruta_imagen == NULL)
            {
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                    imagen_destruir(teselas[i]);
                for(size_t i = 4; i < 13; i++)
                    imagen_destruir(figuras_dibujos[i]);
                imagen_destruir (motarda);
                
                imagen_destruir(cuadro);
                return 1;
            }     

            if (!leer_ruta("roms/6840.rom",ruta_imagen))
            {
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                    imagen_destruir(teselas[i]);
                for(size_t i = 4; i < 13; i++)
                    imagen_destruir(figuras_dibujos[i]);
                imagen_destruir (motarda);
                imagen_destruir(ruta_imagen);
                imagen_destruir(cuadro);
                return 1;
            }

        imagen_t *espejada=imagen_espejar(ruta_imagen);
        if (espejada == NULL){
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                    imagen_destruir(teselas[i]);
                for(size_t i = 4; i < 13; i++)
                    imagen_destruir(figuras_dibujos[i]);
                imagen_destruir (motarda);
                imagen_destruir(ruta_imagen);
                imagen_destruir(cuadro);
                return 1;
            }


        imagen_t *filaruta=imagen_generar(1024,1,0);
        if (filaruta== NULL){
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                    imagen_destruir(teselas[i]);
                for(size_t i = 4; i < 13; i++)
                    imagen_destruir(figuras_dibujos[i]);
                imagen_destruir (motarda);
                imagen_destruir(ruta_imagen);
                imagen_destruir(espejada);
                imagen_destruir(cuadro);
                return 1;
                
            }
                    imagen_t *rutaentera=imagen_generar(1024,128,0);
        if (filaruta== NULL){
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                    imagen_destruir(teselas[i]);
                for(size_t i = 4; i < 13; i++)
                    imagen_destruir(figuras_dibujos[i]);
                imagen_destruir (motarda);
                imagen_destruir(ruta_imagen);
                imagen_destruir(espejada);
                imagen_destruir(cuadro);
                return 1;
                
            }
            imagen_pegar(rutaentera, ruta_imagen, 0 ,0);
            imagen_pegar(rutaentera, espejada, 512-8,0);
            //imagen_t *rutaentera=imagen_espejar(rutaentera);
//pegar ruta por partes con movimiento

        float uc_anterior=0;
        //float posicionesur[96]={0};

        for(size_t f=0;f<96;f++){
            imagen_get_fila(rutaentera,filaruta,95-f);

            int ul=-moto_get_posiciony(player)*(96-f)/96;
            float uc = uc_anterior + ruta_get_r(ruta[(size_t)(moto_get_posicionx(player)+f)]) * exp(0.105 * (f) - 8.6);
            float ur = ul+uc;

            //posicionesur[f]=ur;
            uc_anterior = uc;

            imagen_pegar_con_paleta(cuadro,filaruta,-346+ur,223-f,colores_ruta[(((size_t)(moto_get_posicionx(player))-(size_t)(posicion_v (95-f)))/4)%4]);

            }



        imagen_destruir(rutaentera);
        imagen_destruir(ruta_imagen);
        imagen_destruir(espejada);
        imagen_destruir(filaruta);


        iterar_figuras(cuadro, player, figuras_dibujos+4);
        // imagen_pegar(cuadro, figura_actual, (int)posicion_u(get_posiciony_de_pegado(figuras_en_ruta, ruta[(size_t)moto_get_posicionx(player)]), 0, 0) , 112/*escribir posicion en X de las rutas que va imprimiendo*/);
        // printf ("la figura con y = %d se va a pegar en %.2f\n", 160+get_posiciony_de_pegado(figuras_en_ruta, ruta[(size_t)moto_get_posicionx(player)]), posicion_u(get_posiciony_de_pegado(figuras_en_ruta, ruta[(size_t)moto_get_posicionx(player)]), 0, 0));

        imprimir_textos(cuadro, teselas, player, tiempo, &scr);

            imagen_pegar(cuadro, motarda, 162-18, 140 );
        
        
        imagen_destruir(motarda);
        if((contador_partida/JUEGO_FPS)>=2)
                dibujar_semaforo(cuadro, posicion_v(10), 0, figuras_dibujos, paleta_4[45], paleta_4[42], paleta_4[45]);
            
        else if((contador_partida/JUEGO_FPS)>=0&&(contador_partida/JUEGO_FPS<2))
                dibujar_semaforo(cuadro, posicion_v(10), 0, figuras_dibujos, paleta_4[45], paleta_4[43], paleta_4[45]);
                    
        else if (moto_get_posicionx(player) < 10)
                dibujar_semaforo(cuadro, posicion_v(10-moto_get_posicionx(player)), 0, figuras_dibujos, paleta_4[45], paleta_4[44], paleta_4[45]);

        

        // Procedemos a dibujar a pantalla completa:
        imagen_t *cuadro_escalado = imagen_escalar(cuadro, VENTANA_ANCHO, VENTANA_ALTO);
        if (cuadro_escalado == NULL)
            {
                imagen_destruir(fondo1);
                imagen_destruir(fondo2);
                free(rom);
                moto_destruir(player);
                for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
                    imagen_destruir(teselas[i]);
                for(size_t i = 4; i < 13; i++)
                    imagen_destruir(figuras_dibujos[i]);
                imagen_destruir (motarda);
                imagen_destruir(ruta_imagen);
                imagen_destruir(cuadro);
                imagen_destruir(espejada);
                return 1;
            }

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
    //imagen_destruir(fondo1);
    //imagen_destruir(fondo2);
    free(rom);
    moto_destruir(player);
    for(size_t i = 0; i < CANTIDAD_TESELAS; i++)
        imagen_destruir(teselas[i]);
    for(size_t i = 4; i < 13; i++)
        imagen_destruir(figuras_dibujos[i]);

    // END código del alumno

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}




bool ROM_leer_figuras(uint16_t * output)
{
    char highnames[7][15] = {"roms/6820.rom", "roms/6822.rom", "roms/6824.rom", "roms/6826.rom", "roms/6828.rom", "roms/6830.rom", "roms/6846.rom"};
    char lownames[7][15] = {"roms/6819.rom", "roms/6821.rom", "roms/6823.rom", "roms/6825.rom", "roms/6827.rom", "roms/6829.rom", "roms/6845.rom"};
    size_t p = 0;

    for (size_t r = 0; r < 7; r++)
    {
        
        FILE *inputhigh = fopen(highnames[r], "rb");
        if(inputhigh == NULL)
        {
            free (output);
            return false;
        }

        FILE *inputlow = fopen(lownames[r], "rb");
        if (inputlow == NULL)
        {
            free (output);
            return false;
        }

        for (size_t i = 0; i < 32768; i++, p++)
        {
            uint16_t bufferh;
            uint8_t bufferl;

            if(!fread(&bufferh, sizeof(uint8_t), 1, inputhigh))
            {
                fclose(inputhigh);
                fclose(inputlow);
                free(output);
                return false;
            }

            if(!fread(&bufferl, sizeof(uint8_t), 1, inputlow))
            {
                fclose(inputhigh);
                fclose(inputlow);
                free(output);
                return false;
            }
            

            output[p] = (bufferh << 8) | bufferl;
        }
        fclose(inputhigh);
        fclose(inputlow);

    }

    return true;
}


bool leer_ruta(char *rom,imagen_t *ruta){
    uint8_t pixelaux, leidos, aux=0;

        FILE *archivo=fopen("roms/6840.rom","rb");
        if(archivo==NULL){
        return false;
        }

    for(size_t imagenes=0;imagenes<4;imagenes++){
        for(size_t fil=0;fil<16;fil++){
            for(size_t col=0;col<imagen_get_ancho(ruta)/8;col++){
                fread(&leidos,sizeof(uint8_t),1,archivo);
            }
        }

        for(size_t fil=0;fil<imagen_get_alto(ruta)-32;fil++){
            
            for(size_t col=0;col<imagen_get_ancho(ruta);col++){
            
                fread(&leidos,sizeof(uint8_t),1,archivo);
                for(size_t bits=0;bits<8;bits++, col++){

                    aux = imagen_get_pixel(ruta, col,fil);
                    pixelaux =(leidos & (0x80 >> (bits)))>>(7-bits);
                    aux |= (pixelaux<<(imagenes));
                    imagen_set_pixel(ruta, col, fil, aux);
                    
                }
                col--;
            }    
        }
        for(size_t fil=0;fil<16;fil++){
            for(size_t col=0;col<imagen_get_ancho(ruta)/8;col++){
                fread(&leidos,sizeof(uint8_t),1,archivo);
            }
        }
    }
    fclose(archivo);

    for(size_t fil=0;fil<imagen_get_alto(ruta);fil++){
        for(size_t col=0;imagen_get_pixel(ruta, col, fil)==0x00f;col++){
            imagen_set_pixel(ruta,col,fil,0);
        }
    }

        return true;
    }
bool figuras_generar_imagenes (imagen_t *output[13], uint16_t *input)
{
    size_t anchos[13] = {36, 36, 46, 60, 46, 96, 136, 63, 118, 144, 66, 244, 198};
    size_t altos[13] = {73, 70, 63, 54, 188, 112, 76, 146, 114, 110, 201, 48, 48};
    size_t ubicaciones[13] = {532, 5670, 11284, 17215, 50116, 37390, 69464, 82922, 89102, 119280, 108724, 114518, 127098};

    
    for (size_t i = 0; i < 13; i++)
    {
        output[i] = imagen_generar(anchos[i], altos[i], 0);
        if (output[i] == NULL)
        {
            for (size_t j = 0; j < i; j++)
            {
                imagen_destruir(output[j]);
            }
            return false;
        }

    }
    
    
    
     for(size_t n = 0; n < 13 ; n++)
    {
        // printf ("now on pic %lu\n", n);
        size_t actual = ubicaciones[n];
        
        for (size_t f = 0, c; f < altos[n]; f++)
        {
            // printf ("now on line %lu\n", f);
            for (c = 0;!((((input[actual] & 0xf) == 0xf) ) && ((input[actual - 1] & 0xf) != 0xf)); actual++)
            {
                
                for(size_t p = 0; p < 4; p++)
                {
                    if (((input[actual - 1] & 0xf) == 0xf) && ((input[actual] & 0xf) == 0xf))
                        break;

                    if ((input[actual] & (0xf000 >> (p * 4))) != (0xf000 >> (p * 4) ))
                        imagen_set_pixel(output[n], c, f, (input[actual] & (0xf000 >> (p * 4)))>>(12 - 4 * p));
                    // printf ("seteo pixel (%lu, %lu, %lu) como %x con input = %x y actual %lu    ", f, c, p, imagen_get_pixel(output[n], c, f), input[actual], actual);
                    c++;
                }
                // puts(" ");
            }

            for(size_t p = 0; p < 2; p++)
                {
                    if ((input[actual] & (0xf000 >> (p * 4))) != (0xf000 >> (p * 4) ))
                        imagen_set_pixel(output[n], c, f, (input[actual] & (0xf000 >> (p * 4)))>>(12 - 4 * p));
                    // printf ("seteo pixel (%lu, %lu, %lu) como %x con input = %x y actual %lu    ", f, c, p, imagen_get_pixel(output[n], c, f), input[actual], actual);

                    c++;
                }
                // puts(" ");
            actual++;
        }
    } 


    return true;
}


bool moto_leer_de_figuras(imagen_t *output[7], imagen_t *input[13])
{
    for (size_t i = 0; i < 4; i++)
    {
        output[i] = input[i];
        if (output [i] == NULL) return false;
    }

        for (size_t i = 1; i < 4; i++)
    {
        output[i+3] = imagen_espejar(input[i]);
        if (output[i+3] == NULL){
            for (size_t j = 0;j<i; j++ )
            {
                imagen_destruir(output[i+3]);
            }

            return NULL;
        }
    }

    return true;
}

void imprimir_textos(imagen_t* cuadro, imagen_t *teselas[],moto_t *player, float tiempo, size_t *scr)
{

    size_t letras[7] = {'S','P','E','E','D','K','M'};
    size_t iniciosx[7] =  {202, 210, 218, 226, 234, 276, 284};
    size_t iniciosy[7] = {24,24,24,24,24,24,24};

    for (size_t i = 0; i < 7; i++)
    {
        imagen_pegar_con_paleta(cuadro, teselas[letras[i]], iniciosx[i], iniciosy[i], paleta_3[6]);
    }

    char velocidad[5]={0};
    size_t variablesx[11]={252, 260, 268 ,276, 248, 256, 264, 272, 280, 288, 296};
    size_t variablesy[11]={24,24,24,24,8,8,8,8,8,8,8};
    int vel= moto_get_velocidad(player);
    sprintf(velocidad, "%i",vel );


    char score[15]={0};
    
    if (moto_get_velocidad(player) >=117){
        (*scr)+=(size_t)((3.13 * moto_get_velocidad(player) - 240)*moto_get_deltax(player));
    } 
    else if(moto_get_posiciony(player) < 215 && moto_get_posiciony(player) > -215){
        (*scr)+=125 * moto_get_deltax(player);
    }


    
    sprintf(score, "%zd", (*scr));

    for(size_t s =0;s<7;s++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)score[s]],variablesx[s+4],variablesy[s+4], paleta_3[6]);
    }


    for(size_t j =0;j<4;j++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)velocidad[j]],variablesx[j],variablesy[j], paleta_3[6]);
    }

    size_t scorex=192;
    size_t scorey=0;

    for(size_t scf=0;scf<7;scf++){
        imagen_pegar_con_paleta(cuadro, teselas[0xb3+scf],scorex+8*scf,scorey+8, paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0xb0],scorex,scorey, paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0xba],scorex,scorey+16, paleta_3[5]);

    for(size_t bordes=1;bordes<6;bordes++){
        imagen_pegar_con_paleta(cuadro, teselas[0xb1],scorex+8*bordes,scorey, paleta_3[5]);
        imagen_pegar_con_paleta(cuadro, teselas[0xbb],scorex+8*bordes,scorey+16, paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0xb2],scorex+6*8,scorey, paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0xbc],scorex+6*8,scorey+16, paleta_3[5]);

    size_t topfx=8;
    size_t topfy=0;

    for(size_t tpf=0;tpf<5;tpf++){
        imagen_pegar_con_paleta(cuadro, teselas[0x97+tpf],tpf*8+topfx,topfy+8, paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0x94],topfx,topfy, paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0x9c],topfx+16,topfy+16, paleta_3[5]);

    for(size_t bordes=1;bordes<4;bordes++){
        imagen_pegar_con_paleta(cuadro, teselas[0x95],topfx+8*bordes,topfy, paleta_3[5]);
        imagen_pegar_con_paleta(cuadro, teselas[0x9d],topfx+8*bordes,topfy+16, paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0x96],topfx+4*8,topfy, paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0x9e],topfx+4*8,topfy+16, paleta_3[5]);

    size_t postiempox= 136;
    size_t postiempoy= 0;
    for(size_t t=0;t<6;t++){
        imagen_pegar_con_paleta(cuadro, teselas[0xa3+t],postiempox+8*t,postiempoy+8, paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0xa0],postiempox,postiempoy, paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0xa9],postiempox+8,postiempoy+16, paleta_3[5]);

    for(size_t bordes=1;bordes<5;bordes++){
        imagen_pegar_con_paleta(cuadro, teselas[0xa1],postiempox+8*bordes,postiempoy, paleta_3[5]);
        imagen_pegar_con_paleta(cuadro, teselas[0x9d],postiempox+8*bordes,postiempoy+16, paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0xa2],postiempox+5*8,postiempoy, paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0xab],postiempox+5*8,postiempoy+16, paleta_3[5]);

    size_t topx=44;
    size_t topy=8;

    char top[15]={0};
    size_t topscore= 1000000;

    if((*scr)>topscore){
        topscore=(*scr);
    }
    sprintf(top, "%zd", topscore);

    for(size_t t =0;t<7;t++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)top[t]],topx+8*t,topy, paleta_3[6]);
    }

    size_t tiempox[4]={152, 152, 160, 160};
    size_t tiempoy[4]={24, 32, 24, 32};

    
    size_t tiempo1=(size_t)(tiempo/(JUEGO_FPS*10))%10;
    size_t tiempo2=(size_t)(tiempo/JUEGO_FPS)%10;

    imagen_pegar_con_paleta(cuadro, teselas[0x80+(2*tiempo1)],tiempox[0],tiempoy[0], paleta_3[6]);
    imagen_pegar_con_paleta(cuadro, teselas[0x81+(2*tiempo1)],tiempox[1],tiempoy[1], paleta_3[6]);

    imagen_pegar_con_paleta(cuadro, teselas[0x80+(2*tiempo2)],tiempox[2],tiempoy[2], paleta_3[6]);
    imagen_pegar_con_paleta(cuadro, teselas[0x81+(2*tiempo2)],tiempox[3],tiempoy[3], paleta_3[6]);

    //esto podria usar una funcion auxiliar pero hay muchos casos especiales

    /*void imprimirtextoespecial(size_t medio, size_t bordes, size_t cantteselas ,size_t posx[], size_t posy[],size_t tesmedio){
    
    for(size_t i=0;i<medio;i++){
        imagen_pegar_con_paleta(cuadro, teselas[tesmedio+i],topfijosx[i+cantteselas/3],topfijosy[i+cantteselas/3], paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[tesmedio-1],posx[0],posy[0], paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[tesmedio+((float)cantteselas/3)],posx[10],posy[10], paleta_3[5]);

    for(size_t bordes=1;bordes<4;bordes++){
        imagen_pegar_con_paleta(cuadro, teselas[0x95],posx[bordes],posy[bordes], paleta_3[5]);
        imagen_pegar_con_paleta(cuadro, teselas[0x9d],posx[10+bordes],posy[10+bordes], paleta_3[5]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[0x96],posx[4],posy[4], paleta_3[5]);
    imagen_pegar_con_paleta(cuadro, teselas[0x9e],posx[14],posy[14], paleta_3[5]);
    }*/


    //Por si queres ver la posicion x en lugar del top
    
    /*
    size_t posx[7]={44,52, 60, 68, 76, 84, 92};
    size_t posy[7]={8,8,8,8,8,8,8};

    char posicion[7]={0};
    size_t posicionx=(size_t)moto_get_posicionx(player);


    
    sprintf(posicion, "%zd", posicionx);

    for(size_t t =0;t<7;t++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)posicion[t]],posx[t],posy[t], paleta_3[6]);
    }*/
}

void imprimir_gameover(imagen_t* cuadro, imagen_t *teselas[]){

    for(size_t g=0;g<16;g++){
        imagen_pegar_con_paleta(cuadro, teselas[0x60+g],98+g*8,80, paleta_3[8]);
        imagen_pegar_con_paleta(cuadro, teselas[0x70+g],98+g*8,88, paleta_3[8]);
    }

}
void imprimir_goal(imagen_t* cuadro, imagen_t *teselas[]){

    imagen_t *goal=imagen_generar(64, 20,0);

    for(size_t g=0;g<8;g++){
        imagen_pegar_con_paleta(goal, teselas[0xe0+g],g*8,0, paleta_4[25]);
        imagen_pegar_con_paleta(goal, teselas[0xe8+g],g*8,8, paleta_4[25]);
    }
    imagen_t *goalesc=imagen_escalar(goal,160, 50);

    imagen_pegar(cuadro,goalesc,82,60);
    imagen_destruir(goal);
    imagen_destruir(goalesc);
}

void iterar_figuras(imagen_t *cuadro, moto_t *player, imagen_t **dibujos_figuras)
{
    float uc_anterior = 0;
    for (size_t i = 0; i < 61; i++)
    {
        size_t x_actual = (size_t)moto_get_posicionx(player)+i; 


        float uc = uc_anterior + ruta_get_r(ruta[(size_t)(moto_get_posicionx(player)+i)]) * exp(0.105 * (i) - 8.6);
        float ur= uc-moto_get_posiciony(player)*(96-i)/96;
        //float uc = desplazamiento_uc(uc_anterior, ruta_get_r(ruta[x_actual]), 96-i);
        //float ur = uc +(moto_get_posiciony(player)*(i)/96);;
        uc_anterior = uc;
        imagen_t *figura = dibujar_figura(figuras_en_ruta, ruta[x_actual], dibujos_figuras, paleta_4);
        size_t h = (size_t)altura_h(imagen_get_ancho(figura), posicion_v(i));
        imagen_t *figura_escalada;
        if (h < 3)
            figura_escalada = imagen_escalar(figura, 3, altura_h(imagen_get_alto(figura), posicion_v(i)));

        else
            figura_escalada = imagen_escalar(figura, h, altura_h(imagen_get_alto(figura), posicion_v(i)));

        // int posyfigura=get_posiciony_de_pegado(figuras_en_ruta, ruta[x_actual]);
        //int v=posicion_v (i);
        imagen_pegar(cuadro, figura_escalada, 162 +  posicion_u(get_posiciony_de_pegado(figuras_en_ruta, ruta[(size_t)moto_get_posicionx(player)+i]), posicion_v(i), ur) - imagen_get_ancho(figura_escalada)/2, /* posicion_v(i) + imagen_get_alto(figura_escalada)/2 */ posicion_v(i) +imagen_get_alto(figura_escalada)+60-i/*   - i  - imagen_get_alto(figura_escalada) */) ;
        
        
        // imagen_pegar(cuadro, figura_escalada,  162-(posyfigura*((96-i)/96)+ posyfigura * ((i) / 5000))+ur, 224-posicion_v(i));
        imagen_destruir(figura);
        imagen_destruir(figura_escalada);
    }   
        
}

void dibujar_semaforo(imagen_t *cuadro, float v, float ur ,imagen_t *figuras_dibujos[13], const pixel_t *paleta_viga, const pixel_t *paleta_semaforo, const pixel_t *paleta_cartel)
{
    imagen_t *semaforo_escalado = imagen_escalar(figuras_dibujos[10], altura_h(imagen_get_ancho(figuras_dibujos[10]), v), altura_h(imagen_get_alto(figuras_dibujos[10]), v));
    imagen_t *cartel_escalado = imagen_escalar(figuras_dibujos[11], altura_h(imagen_get_ancho(figuras_dibujos[11]), v), altura_h(imagen_get_alto(figuras_dibujos[11]), v));
    imagen_t *viga_escalada = imagen_escalar(figuras_dibujos[12], altura_h(imagen_get_ancho(figuras_dibujos[12]), v), altura_h(imagen_get_alto(figuras_dibujos[12]), v));

    imagen_pegar_con_paleta(cuadro, semaforo_escalado, 110+posicion_u(-145 -(long)imagen_get_ancho(semaforo_escalado) , v, ur), v+imagen_get_alto(viga_escalada), paleta_semaforo);
    imagen_pegar_con_paleta(cuadro, semaforo_escalado, 110+posicion_u(-145 -(long)imagen_get_ancho(semaforo_escalado) , v, ur)+ 2*imagen_get_ancho(viga_escalada)+imagen_get_ancho(cartel_escalado)-(long)imagen_get_ancho(semaforo_escalado)/* 160+imagen_get_ancho(semaforo_escalado)+posicion_u(-145-imagen_get_ancho(semaforo_escalado), v, ur) +imagen_get_ancho (cartel_escalado) + 2 * imagen_get_ancho(viga_escalada) */, v +imagen_get_alto(viga_escalada), paleta_semaforo);
    imagen_pegar_con_paleta(cuadro, viga_escalada, 110+posicion_u(-145-(long)imagen_get_ancho(semaforo_escalado), v, ur), v, paleta_viga);
    imagen_pegar_con_paleta(cuadro, viga_escalada, 110+posicion_u(-145-(long)imagen_get_ancho(semaforo_escalado), v, ur) +imagen_get_ancho (cartel_escalado) + imagen_get_ancho(viga_escalada), v, paleta_viga);
    imagen_pegar_con_paleta(cuadro, cartel_escalado, 110+posicion_u(-145-(long)imagen_get_ancho(semaforo_escalado), v, ur)+imagen_get_ancho (viga_escalada), v, paleta_cartel);
    

    imagen_destruir(semaforo_escalado);
    imagen_destruir(cartel_escalado);
    imagen_destruir(viga_escalada);

}

float posicion_v (float d)
{
    const float e = 2.718281;
    if (d > 0)
        return  96-(96 * powf(e, -0.11 * d));

    else return -1;
}


float altura_h (float h0, float v)
{
    return h0 * ((96 - v) / 96) + ((5 * v) / 96);
}

float desplazamiento_ul (float ym, float v)
{
    return -ym * ((96.0 - v) / 96.0);
}

float desplazamiento_uc (float uc_anterior, float r, float v)
{
    const float e = 2.718281;
    return uc_anterior + r * powf(e, 0.1050 * v - 8.6);
}

float posicion_u (float posicion_y, float v, float ur)
{
    return posicion_y * ((96 - v) / 96) + posicion_y * (v / 5000) + ur;
}

float distancia_de_moto (float v)
{
    if (v < 96)
        return -(1/11) * logf((96-v)/96);
    
    else return -1;
}

void ymcurva(moto_t *moto, float r, float deltax){
    moto_mover_posiciony(moto,-2.5*deltax*r);
}




//----EJ-4---------------------------------------------------------------------------------------------

bool leer_teselas(imagen_t *teselas[])
{
    FILE *inputr = fopen(ARCHIVO_ROM_R, "rb");
    if (inputr == NULL)
        return false;
    
    //aloco "una tesela" de memoria
    uint8_t *aux = malloc(ALTO_TESELA*sizeof(uint8_t));
    if (aux == NULL)
    {
        fclose(inputr);
        return false;
    }

    for (size_t n = 0;n < CANTIDAD_TESELAS; n++)
    {
        //leo una tesela
        size_t check = fread(aux, sizeof(uint8_t), ALTO_TESELA, inputr);
        if (check < ALTO_TESELA)
        {
            free (aux);
            fclose(inputr);
            return false;
        }

        for (size_t j = 0; j < ALTO_TESELA; j++)
        {
            for (size_t i = 0; i < ANCHO_TESELA; i++)
            {

                bool pixelcheck;
                if (i < 6)
                    pixelcheck = imagen_set_pixel(teselas[n], i, j, (aux[j] & (0x80 >> i)) >> (ANCHO_TESELA-3-i));
                else
                    pixelcheck = imagen_set_pixel(teselas[n], i, j, (aux[j] & (0x80 >> i)) << (i - 5));

                if (!pixelcheck)
                {
                    printf("fallo el pixel [%lu][%lu]\n", j, i);
                    free(aux);
                    fclose(inputr);
                    return false;
                }
            }
        }
    }
    fclose(inputr);

    FILE *inputg = fopen(ARCHIVO_ROM_G, "rb");
    if (inputg == NULL)
        return false;

    for (size_t n = 0;n < CANTIDAD_TESELAS; n++)
    {
        size_t check = fread(aux, sizeof(uint8_t), ALTO_TESELA, inputg);
        if (check < ALTO_TESELA)
        {
            free (aux);
            fclose(inputg);
            return false;
        }

        for (size_t j = 0; j < ALTO_TESELA; j++)
        {
            for (size_t i = 0; i < ANCHO_TESELA; i++)
            {
                pixel_t oldpx = imagen_get_pixel(teselas[n], i, j);
                 bool pixelcheck;
                if (i < 7)
                    pixelcheck = imagen_set_pixel(teselas[n], i, j, oldpx | ((aux[j] & (0x80 >> i)) >> (ANCHO_TESELA-2-i)));
                else
                    pixelcheck = imagen_set_pixel(teselas[n], i, j, oldpx | ((aux[j] & (0x80 >> i)) << (i - 6)));

                if (!pixelcheck)
                {
                    free(aux);
                    fclose(inputg);
                    return false;
                }
            }
        }
    }
    fclose(inputg);

    FILE *inputb = fopen(ARCHIVO_ROM_B, "rb");
    if (inputb == NULL)
        return false;

    for (size_t n = 0;n < CANTIDAD_TESELAS; n++)
    {
        size_t check = fread(aux, sizeof(uint8_t), ALTO_TESELA, inputb);
        if (check < ALTO_TESELA)
        {
            free (aux);
            fclose(inputb);
            return false;
        }

        for (size_t j = 0; j < ALTO_TESELA; j++)
        {
            for (size_t i = 0; i < ANCHO_TESELA; i++)
            {
                pixel_t oldpx = imagen_get_pixel(teselas[n], i, j);
                bool pixelcheck = imagen_set_pixel(teselas[n], i, j, oldpx | (aux[j] & (0x80 >> i)) >> (ANCHO_TESELA - (1 + i)));
                if (!pixelcheck)
                {
                    free(aux);
                    fclose(inputb);
                    return false;
                }
            }
        }
    }
    free(aux);
    fclose (inputb);
    return true;
}

imagen_t *generar_mosaico(imagen_t *teselas[], const pixel_t paleta[][8], size_t filas, size_t columnas, const uint16_t mosaico_teselas[filas][columnas], const uint8_t mosaico_paletas[filas][columnas])
{
    imagen_t *output = imagen_generar(columnas * ANCHO_TESELA, filas * ANCHO_TESELA, 0);
    for (size_t fil = 0; fil < filas; fil ++)
    {
        for (size_t col = 0; col < columnas; col ++)
        {
            for (size_t j = 0; j < ALTO_TESELA; j++)
            {
                for (size_t i = 0; i < ANCHO_TESELA; i++)
                {
                    imagen_set_pixel(output, i + (ANCHO_TESELA * col), j + (ALTO_TESELA * fil), imagen_get_pixel(teselas[mosaico_teselas[fil][col]], i, j));
                    pixel_t color = imagen_get_pixel(output, i + (ANCHO_TESELA * col), j + (ALTO_TESELA * fil));
                    imagen_set_pixel(output, i + (ANCHO_TESELA * col), j + (ALTO_TESELA * fil), paleta[mosaico_paletas[fil][col]][color]);
                }
            }
        }
    }
    return output;
}