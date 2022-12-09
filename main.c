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

void imprimirtextoespecial(imagen_t* cuadro, imagen_t *teselas[],size_t medio, size_t posx, size_t posy,size_t tesarriba, size_t tesmedio, size_t tesabajo, size_t pal);

void imprimir_texto_regular(imagen_t* cuadro, imagen_t *teselas[],char texto[], size_t posx, size_t posy, size_t pal3);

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

void dibujar_semaforo_inicio(imagen_t *cuadro, float v, float ur ,imagen_t *figuras_dibujos[13], const pixel_t *paleta_viga, const pixel_t *paleta_semaforo, const pixel_t *paleta_cartel);

void dibujar_semaforo_final(imagen_t *cuadro, float v, float ur ,imagen_t *figuras_dibujos[13], const pixel_t *paleta_viga, const pixel_t *paleta_semaforo, const pixel_t *paleta_cartel);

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
    float contador_partida=4*JUEGO_FPS;
    float tiempo=75*JUEGO_FPS;
    float cuentachoque = 0;
    size_t scr=0;
    size_t xrutaanterior=0;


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
    imagen_guardar_ppm(figuras_dibujos[9], "delfincito.ppm", pixel12_a_rgb);
    imagen_t *delfinsote = imagen_generar (imagen_get_ancho((figuras_dibujos[9])), imagen_get_alto((figuras_dibujos[9])), 0);
    imagen_pegar_con_paleta(delfinsote, (figuras_dibujos[9]), 0, 0, paleta_4[35]);
    moto_t *player = moto_init(moto_figuras);
        imagen_guardar_ppm(delfinsote, "delfinsote.ppm", pixel12_a_rgb);
        imagen_destruir(delfinsote);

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
        if(acelerar){
            moto_acelerar(player);
        }
        
        //impresion de fondos
        size_t posxruta=(size_t)moto_get_posicionx(player);
        

        if(moto_get_deltax(player)!=0){
            for(size_t f=0;f<posxruta-xrutaanterior;f++){
                double r=ruta_get_r(ruta[posxruta-f]);
                xf1-=r;
                xf2-=(0.75*r);
                
            }
        xrutaanterior=posxruta;
        }
        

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

        imagen_pegar(cuadro, fondo2, xf2, 64);
        imagen_pegar (cuadro, fondo1, xf1, 112);

        //logica de la moto

        if(contador_partida>=0){
            moto_set_velocidad(player,0);
            moto_enderezar(player);


            

            contador_partida--;

        }else if(contador_partida<=0 && contador_partida>=-1){
            moto_set_velocidad(player,1);
            contador_partida--;
        }

        //logica de choques
        size_t xfigura=(size_t)moto_get_posicionx(player)+(77.5*(1/JUEGO_FPS)+1);
        long posy=(long)moto_get_posiciony(player);
        int yfigura=get_posiciony_de_pegado(figuras_en_ruta, ruta[xfigura]);
        
        if (ruta_get_figura_actual(ruta[xfigura])!=9999 && 
        ((posy > yfigura - imagen_get_ancho(figuras_dibujos[4+figura_get_dibujo(figuras_en_ruta[ruta_get_figura_actual(ruta[xfigura])])])/2 && posy < yfigura + imagen_get_ancho(figuras_dibujos[4+figura_get_dibujo(figuras_en_ruta[ruta_get_figura_actual(ruta[xfigura])])])/2)))

         
            cuentachoque = 5*JUEGO_FPS;
        if (cuentachoque > 1)
        {
            // imagen_get_ancho(figuras_dibujos[4+figura_get_dibujo(figuras_en_ruta[ruta_get_figura_actual(ruta[(size_t)moto_get_posicionx(player)])])])/2;
                moto_enderezar(player);
                moto_set_posiciony(player, 0);
                moto_set_velocidad(player, 0);
                cuentachoque--; 
                imprimir_texto_regular(cuadro, teselas,"CRASHED!",132,80,8);
        }
        else if (cuentachoque > 0)
        {
            moto_set_velocidad(player, 1);
            cuentachoque--;
        }
        //condiciones de fin del juego
        if(tiempo<=1){
            moto_set_velocidad(player, 0);
            imprimir_gameover(cuadro,teselas);
            moto_enderezar (player);
        }else if(contador_partida <=0){
            tiempo--;
        }
        if (moto_get_posicionx(player)>= 4200)
        {
            moto_set_velocidad(player, 0);
            imprimir_goal(cuadro, teselas);
            tiempo++;
            moto_enderezar (player);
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
            float uc = uc_anterior + ruta_get_r(ruta[(size_t)((moto_get_posicionx(player))+f)]) * exp(0.105 * (f) - 8.6);
            float ur = ul+uc;

            //posicionesur[f]=ur;
            uc_anterior = uc;

            imagen_pegar_con_paleta(cuadro,filaruta,-346+ur,223-f,colores_ruta[(((size_t)(moto_get_posicionx(player))-(size_t)(posicion_v (95-f)))/2)%4]);

            }



        imagen_destruir(rutaentera);
        imagen_destruir(ruta_imagen);
        imagen_destruir(espejada);
        imagen_destruir(filaruta);


        iterar_figuras(cuadro, player, figuras_dibujos+4);
        
        
        imprimir_textos(cuadro, teselas, player, tiempo, &scr);

            imagen_pegar(cuadro, motarda, 162-18, 140 );
        
        
        imagen_destruir(motarda);
        if((contador_partida/JUEGO_FPS)>=2)
                dibujar_semaforo_inicio(cuadro, posicion_v(10), 0, figuras_dibujos, paleta_4[45], paleta_4[42], paleta_4[45]);
            
        else if((contador_partida/JUEGO_FPS)>=0&&(contador_partida/JUEGO_FPS<2))
                dibujar_semaforo_inicio(cuadro, posicion_v(10), 0, figuras_dibujos, paleta_4[45], paleta_4[43], paleta_4[45]);
                    
        else if (moto_get_posicionx(player) < 10)
                dibujar_semaforo_inicio(cuadro, posicion_v(10-moto_get_posicionx(player)), 0, figuras_dibujos, paleta_4[45], paleta_4[44], paleta_4[45]);
                
        if (moto_get_posicionx(player) > 4200-60 && moto_get_posicionx(player) < 4200)
        {
            float ul = desplazamiento_ul(moto_get_posiciony(player), posicion_v(4200 - moto_get_posicionx(player)));
            dibujar_semaforo_final(cuadro, posicion_v(4200 - moto_get_posicionx(player)),ul, figuras_dibujos, paleta_4[45], paleta_4[42], paleta_4[46]);
        }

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
    free(rom);
    moto_destruir(player);
    for(size_t i = 0; i < CANTIDAD_TESELAS; i++){
        imagen_destruir(teselas[i]);
    }
    for(size_t i = 4; i < 13; i++){
        imagen_destruir(figuras_dibujos[i]);
    }
    imagen_destruir(fondo1);
    imagen_destruir(fondo2);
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
                    if (n == 9)
                     printf ("seteo pixel (%lu, %lu, %lu) como %x con input = %x y actual %lu    ", f, c, p, imagen_get_pixel(output[n], c, f), input[actual], actual);
                    c++;
                }
                if (n == 9)
                     puts(" ");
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

void imprimirtextoespecial(imagen_t* cuadro, imagen_t *teselas[],size_t medio, size_t posx, size_t posy,size_t tesarriba, size_t tesmedio, size_t tesabajo, size_t pal){
    
    for(size_t i=0;i<medio;i++){
        imagen_pegar_con_paleta(cuadro, teselas[tesmedio+i],posx+i*ANCHO_TESELA,posy+ALTO_TESELA, paleta_3[pal]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[tesarriba],posx,posy, paleta_3[pal]);
    imagen_pegar_con_paleta(cuadro, teselas[tesarriba+2],posx+ANCHO_TESELA*(medio-1),posy, paleta_3[pal]);

    for(size_t b=1;b<medio-1;b++){
        imagen_pegar_con_paleta(cuadro, teselas[tesarriba+1],posx+ANCHO_TESELA*b,posy, paleta_3[pal]);
        imagen_pegar_con_paleta(cuadro, teselas[tesabajo+1],posx+ANCHO_TESELA*b,posy+ALTO_TESELA*2, paleta_3[pal]);
    }

    imagen_pegar_con_paleta(cuadro, teselas[tesabajo],posx,posy+ALTO_TESELA*2, paleta_3[pal]);
    imagen_pegar_con_paleta(cuadro, teselas[tesabajo+2],posx+ANCHO_TESELA*(medio-1),posy+ALTO_TESELA*2, paleta_3[pal]);
}

void imprimir_texto_regular(imagen_t* cuadro, imagen_t *teselas[],char texto[], size_t posx, size_t posy, size_t pal3){
    for(size_t c=0;c<strlen(texto);c++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)(texto[c])],posx+c*ANCHO_TESELA,posy, paleta_3[pal3]);
    }
}

void imprimir_textos(imagen_t* cuadro, imagen_t *teselas[],moto_t *player, float tiempo, size_t *scr)
{

    //imprime SPEED
    imprimir_texto_regular(cuadro, teselas,"SPEED",202,24,6);
    //imprime KM
    imprimir_texto_regular(cuadro, teselas,"KM",276,24,6);


    //calculo de las variables
    char velocidad[5]={0};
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

    char top[15]={0};
    size_t topscore= 1000000;

    if((*scr)>topscore){
        topscore=(*scr);
    }
    sprintf(top, "%zd", topscore);


    //Impresion de las variables
    size_t speedx=252;
    size_t speedy=24;

    for(size_t j =0;j<4;j++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)velocidad[j]],speedx+ANCHO_TESELA*j,speedy, paleta_3[6]);
    }

    size_t scorex=248;
    size_t scorey=8;
    for(size_t s =0;s<7;s++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)score[s]],scorex+ANCHO_TESELA*s,scorey, paleta_3[6]);
    }

    size_t topx=44;
    size_t topy=8;
    for(size_t t =0;t<7;t++){
        imagen_pegar_con_paleta(cuadro, teselas[(size_t)top[t]],topx+8*t,topy, paleta_3[6]);
    }

    //score
    imprimirtextoespecial(cuadro, teselas,7, 192, 0, 0xb0, 0xb3, 0xba, 5);
    //top
    imprimirtextoespecial(cuadro, teselas,5, 8, 0, 0x94, 0x97, 0x9c, 5);
    //time
    imprimirtextoespecial(cuadro, teselas,6, 136, 0, 0xa0, 0xa3, 0xa9, 5);


    //imprime el timer

    size_t tiempox[4]={152, 152, 160, 160};
    size_t tiempoy[4]={24, 32, 24, 32};

    size_t tiempo1=(size_t)(tiempo/(JUEGO_FPS*10))%10;
    size_t tiempo2=(size_t)(tiempo/JUEGO_FPS)%10;

    imagen_pegar_con_paleta(cuadro, teselas[0x80+(2*tiempo1)],tiempox[0],tiempoy[0], paleta_3[6]);
    imagen_pegar_con_paleta(cuadro, teselas[0x81+(2*tiempo1)],tiempox[1],tiempoy[1], paleta_3[6]);

    imagen_pegar_con_paleta(cuadro, teselas[0x80+(2*tiempo2)],tiempox[2],tiempoy[2], paleta_3[6]);
    imagen_pegar_con_paleta(cuadro, teselas[0x81+(2*tiempo2)],tiempox[3],tiempoy[3], paleta_3[6]);

}


void imprimir_gameover(imagen_t* cuadro, imagen_t *teselas[]){

    for(size_t g=0;g<16;g++){
        imagen_pegar_con_paleta(cuadro, teselas[0x60+g],98+g*ANCHO_TESELA,80, paleta_3[8]);
        imagen_pegar_con_paleta(cuadro, teselas[0x70+g],98+g*ANCHO_TESELA,88, paleta_3[8]);
    }

}
void imprimir_goal(imagen_t* cuadro, imagen_t *teselas[]){

    imagen_t *goal=imagen_generar(64, 20,0);

    for(size_t g=0;g<8;g++){
        imagen_pegar_con_paleta(goal, teselas[0xe0+g],g*ANCHO_TESELA,0, paleta_4[25]);
        imagen_pegar_con_paleta(goal, teselas[0xe8+g],g*ANCHO_TESELA,8, paleta_4[25]);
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
        int v=posicion_v (i);

        float uc = uc_anterior + ruta_get_r(ruta[(size_t)(moto_get_posicionx(player)+v)]) * exp(0.105 * (v) - 8.6);
        float ur= uc-moto_get_posiciony(player)*(96-v)/96;

        uc_anterior = uc;
        imagen_t *figura = dibujar_figura(figuras_en_ruta, ruta[x_actual], dibujos_figuras/* , paleta_4 */);
        size_t h = (size_t)altura_h(imagen_get_ancho(figura), posicion_v(i));
        imagen_t *figura_escalada;
        if (h < 3)
            figura_escalada = imagen_escalar(figura, 3, altura_h(imagen_get_alto(figura), posicion_v(i)));

        else
            figura_escalada = imagen_escalar(figura, h, altura_h(imagen_get_alto(figura), posicion_v(i)));

        
        imagen_pegar_con_paleta(cuadro, figura_escalada, 
        162 + posicion_u(get_posiciony_de_pegado(figuras_en_ruta, ruta[x_actual]),v, ur) - imagen_get_ancho(figura_escalada)/2, 
        224-v-imagen_get_alto(figura_escalada), paleta_4[ruta_get_paleta(ruta[x_actual])]);
                
        imagen_destruir(figura);
        imagen_destruir(figura_escalada);
    }   
        
}

void dibujar_semaforo_inicio(imagen_t *cuadro, float v, float ur ,imagen_t *figuras_dibujos[13], const pixel_t *paleta_viga, const pixel_t *paleta_semaforo, const pixel_t *paleta_cartel)
{
    imagen_t *semaforo_escalado = imagen_escalar(figuras_dibujos[10], altura_h(imagen_get_ancho(figuras_dibujos[10]), v), altura_h(imagen_get_alto(figuras_dibujos[10]), v));
    imagen_t *cartel_escalado = imagen_escalar(figuras_dibujos[11], altura_h(imagen_get_ancho(figuras_dibujos[11]), v), altura_h(imagen_get_alto(figuras_dibujos[11]), v));
    imagen_t *viga_escalada = imagen_escalar(figuras_dibujos[12], altura_h(imagen_get_ancho(figuras_dibujos[12]), v), altura_h(imagen_get_alto(figuras_dibujos[12]), v));

    imagen_pegar_con_paleta(cuadro, semaforo_escalado, 110+posicion_u(-145 -(long)imagen_get_ancho(semaforo_escalado) , v, ur), v+imagen_get_alto(viga_escalada), paleta_semaforo);
    imagen_pegar_con_paleta(cuadro, semaforo_escalado, 110+posicion_u(-145 -(long)imagen_get_ancho(semaforo_escalado) , v, ur)+ 2*imagen_get_ancho(viga_escalada)+imagen_get_ancho(cartel_escalado)-(long)imagen_get_ancho(semaforo_escalado), v +imagen_get_alto(viga_escalada), paleta_semaforo);
    imagen_pegar_con_paleta(cuadro, viga_escalada, 110+posicion_u(-145-(long)imagen_get_ancho(semaforo_escalado), v, ur), v, paleta_viga);
    imagen_pegar_con_paleta(cuadro, viga_escalada, 110+posicion_u(-145-(long)imagen_get_ancho(semaforo_escalado), v, ur) +imagen_get_ancho (cartel_escalado) + imagen_get_ancho(viga_escalada), v, paleta_viga);
    imagen_pegar_con_paleta(cuadro, cartel_escalado, 110+posicion_u(-145-(long)imagen_get_ancho(semaforo_escalado), v, ur)+imagen_get_ancho (viga_escalada), v, paleta_cartel);
    

    imagen_destruir(semaforo_escalado);
    imagen_destruir(cartel_escalado);
    imagen_destruir(viga_escalada);

}

void dibujar_semaforo_final(imagen_t *cuadro, float v, float ur ,imagen_t *figuras_dibujos[13], const pixel_t *paleta_viga, const pixel_t *paleta_semaforo, const pixel_t *paleta_cartel)
{
    imagen_t *semaforo_escalado = imagen_escalar(figuras_dibujos[10], altura_h(imagen_get_ancho(figuras_dibujos[10]), v), altura_h(imagen_get_alto(figuras_dibujos[10]), v));
    imagen_t *cartel_escalado = imagen_escalar(figuras_dibujos[11], altura_h(imagen_get_ancho(figuras_dibujos[11]), v), altura_h(imagen_get_alto(figuras_dibujos[11]), v));
    imagen_t *viga_escalada = imagen_escalar(figuras_dibujos[12], altura_h(imagen_get_ancho(figuras_dibujos[12]), v), altura_h(imagen_get_alto(figuras_dibujos[12]), v));
    
    printf("%lu,    %.ld,   %.2f,   %.2f\n", (size_t)(160-imagen_get_ancho(semaforo_escalado)+posicion_u(-145-(long)imagen_get_ancho(figuras_dibujos[10]) , v, ur)),(long)imagen_get_ancho(semaforo_escalado), v, ur );
    //ya que el final de la pista es recto puedo tomar UR = UL
    imagen_pegar_con_paleta(cuadro, semaforo_escalado, (size_t)(160-imagen_get_ancho(semaforo_escalado)+posicion_u(-145-(long)imagen_get_ancho(figuras_dibujos[10]) , v, ur)), 20 + v+imagen_get_alto(viga_escalada), paleta_semaforo);
    imagen_pegar_con_paleta(cuadro, semaforo_escalado, (size_t)(160-imagen_get_ancho(semaforo_escalado)+posicion_u(-145-(long)imagen_get_ancho(figuras_dibujos[10]) , v, ur))+ 2*imagen_get_ancho(viga_escalada)+imagen_get_ancho(cartel_escalado)-(long)imagen_get_ancho(semaforo_escalado), 20 + v +imagen_get_alto(viga_escalada), paleta_semaforo);
    imagen_pegar_con_paleta(cuadro, viga_escalada, (size_t)(160-imagen_get_ancho(semaforo_escalado)+posicion_u(-145-(long)imagen_get_ancho(figuras_dibujos[10]) , v, ur)), v + 20, paleta_viga);
    imagen_pegar_con_paleta(cuadro, viga_escalada, (size_t)(160-imagen_get_ancho(semaforo_escalado)+posicion_u(-145-(long)imagen_get_ancho(figuras_dibujos[10]) , v, ur)) + imagen_get_ancho (cartel_escalado) + imagen_get_ancho(viga_escalada), 20 + v, paleta_viga);
    imagen_pegar_con_paleta(cuadro, cartel_escalado, (size_t)(160-imagen_get_ancho(semaforo_escalado)+posicion_u(-145-(long)imagen_get_ancho(figuras_dibujos[10]) , v, ur)) + imagen_get_ancho (viga_escalada), 20 + v, paleta_cartel);
    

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

bool leer_teselas(imagen_t *teselas[]){

    uint8_t leidos=0;
    uint8_t pixelaux=0;
    char *rom[]= {ARCHIVO_ROM_B, ARCHIVO_ROM_G, ARCHIVO_ROM_R};
    
    for(size_t r=0;r<3;r++){
        FILE *archivo=fopen(rom[r],"rb");
        if(archivo==NULL){
            return false;
        }
    

        for(size_t imagenes=0;imagenes<CANTIDAD_TESELAS;imagenes++){
            for(size_t fil=0;fil<ALTO_TESELA;fil++){

                fread(&leidos,sizeof(uint8_t),1,archivo);

                for(size_t col=0;col<ANCHO_TESELA;col++){

                    pixelaux = imagen_get_pixel(teselas[imagenes],col,fil);
                    pixelaux |=(((leidos & ((0x80 >> col)))>>(7-col))<<r);
                    imagen_set_pixel(teselas[imagenes],col,fil, pixelaux);
                }    
            }
        }
        fclose(archivo);
    }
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