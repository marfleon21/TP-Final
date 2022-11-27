#include "imagen.h"

//#define MASK_TESELAS 0x80

struct imagen
{
    pixel_t **pixeles;
    size_t ancho, alto;
};

imagen_t *_imagen_crear(size_t ancho, size_t alto)
{
    imagen_t * output = malloc(sizeof(imagen_t));

    if (output == NULL)
        return output;

    output->pixeles = malloc(alto * sizeof(pixel_t*));

    if (output->pixeles == NULL)
    {
        free (output);
        return NULL;
    }
    output -> ancho = ancho;
    output -> alto = alto;
    
    for (size_t n = 0; n < alto; n++)
    {
        output->pixeles[n] = malloc(ancho * sizeof(pixel_t));
        if (output->pixeles[n] == NULL)
        {
            imagen_destruir(output);
        }
    }
    return output;

}

void imagen_destruir(imagen_t *imagen)
{
    size_t n;
    for (n = 0; n < (imagen->alto); n++)
        free(imagen->pixeles[n]);

    free(imagen->pixeles);
    free(imagen);
}

imagen_t *imagen_generar(size_t ancho, size_t alto, pixel_t valor)
{
    imagen_t * output = _imagen_crear(ancho, alto);
    if (output == NULL)
        return NULL;
    
    else
    {
        //uso j e i por los versores vertical y horizontal
        for (size_t j = 0; j < alto; j++)
        {
            for (size_t i = 0; i < ancho; i++)
                output->pixeles[j][i] = valor;
        }
        return output;
    } 
}

imagen_t *imagen_leer_pgm()
{
    char typecheck[10];
    fgets(typecheck, 5, stdin);
    if (strcmp(typecheck, "P2\n" ) != 0 || typecheck == NULL)
        return NULL;

    char input[20];
    fgets(input, 15, stdin);
        
    if (input[0] < '0' || input [0] > '9')
        return NULL;
        
    //hace que "n" valga la cantidad de digitos del numero ancho
    size_t n = 0;
    while(atoi(input) / (int)pow(10, n))
        n++;

    if (atoi(input) <= 0 || atoi(input + n) <= 0 || input == NULL)
        return NULL;
                
    //cuando llamo a "input + n" lo que pido es que mi funcion ignore todo lo que viene antes de n (o sea el primer numero ingresado)
    imagen_t *output = _imagen_crear ((size_t)atoi(input), (size_t)atoi(input + n));
    if (output == NULL)
        return NULL;

    fgets(typecheck, 5, stdin);

    if (input[0] < '0' || input [0] > '9' || input == NULL)
    {
        imagen_destruir(output);
        return NULL;
    }
                        
    for (size_t fil = 0; fil < output -> alto; fil++)
    {
        for (size_t col = 0; col < output -> ancho; col++)
        {
            fgets(input, 5, stdin);

            if (input[0] < '0' || input [0] > '9' || atoi (input) > atoi (typecheck))
            {
                imagen_destruir(output);
                return NULL;
            }

            output->pixeles[fil][col] = atoi(input);
        }
    }
    return output;
}

void imagen_imprimir_pgm(const imagen_t *imagen)
{
    //uso el literal 255 porque es el máximo valor que puede tener un pixel_t
    printf("P2\n%lu %lu\n255\n", imagen->ancho, imagen->alto);
 
    for (size_t fil = 0; fil < imagen -> alto; fil++)
    {
        for (size_t col = 0; col < imagen -> ancho; col++)
            printf("%d\n", imagen -> pixeles[fil][col]);
    }
}

imagen_t *imagen_escalar(const imagen_t *origen, size_t ancho_destino, size_t alto_destino)
{
    float escala_ancho = (float)origen -> ancho / ancho_destino;
    float escala_alto = (float)origen -> alto / alto_destino;

    imagen_t *output = _imagen_crear(ancho_destino, alto_destino);
    if (output == NULL)
        return NULL;
    
    for (size_t fil = 0; fil < alto_destino; fil++)
    {
        for (size_t col = 0; col < ancho_destino; col++)
            output -> pixeles[fil][col] = origen -> pixeles[(size_t)(fil * escala_alto)][(size_t)(col * escala_ancho)];
    }
    return output;
}

void imagen_pegar(imagen_t *destino, const imagen_t *origen, int x, int y){
    for(int fil = y >= 0 ? 0 : -y; fil < origen->alto && fil + y < destino->alto; fil++){
        for(int col = x >= 0 ? 0 : -x; col < origen->ancho && col + x < destino->ancho; col++){
        
            if (origen->pixeles[fil][col]!=0)
                destino -> pixeles[y+fil][x+col] = origen -> pixeles [fil] [col];
        }
    }
}

size_t imagen_get_ancho(const imagen_t *im)
{
    return im->ancho;
}
size_t imagen_get_alto(const imagen_t *im)
{
    return im->alto;
}
pixel_t imagen_get_pixel(const imagen_t *im, size_t x, size_t y)
{
    return im->pixeles[y][x];
}
bool imagen_set_pixel(const imagen_t *im, size_t x, size_t y, pixel_t p)
{
    if (x >= im ->ancho || y >= im->alto)
        return false;

    im -> pixeles[y][x] = p;
    return true;
}

void imagen_pegar_con_paleta(imagen_t *destino, const imagen_t *origen, int x, int y, const pixel_t paleta[]){
    for(int fil = y >= 0 ? 0 : -y; fil < origen->alto && fil + y < destino->alto; fil++){
        for(int col = x >= 0 ? 0 : -x; col < origen->ancho && col + x < destino->ancho; col++){
            if (origen->pixeles[fil][col]!=0){
                destino -> pixeles[fil+y][col+x] = paleta[origen -> pixeles [fil] [col]];
            }
        }
    }
}

void imagen_escribir_ppm(const imagen_t *im, FILE *fo, void (*pixel_a_rgb)(pixel_t, uint8_t *, uint8_t *, uint8_t *))
{   
    fprintf(fo, "P3\n%ld %ld\n255\n", im->ancho, im->alto);
    
    //uso 255 porque es el valor maximo de un uint8_t
    for (size_t j = 0; j < im->alto; j++)
    {
        for (size_t i = 0; i < im->ancho; i++)
        {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            pixel_a_rgb(im->pixeles[j][i], &r, &g, &b);
            fprintf(fo, "%d\n%d\n%d\n", r, g, b);
            
        }
    }
}

bool imagen_guardar_ppm(const imagen_t *im, const char *fn, void (*pixel_a_rgb)(pixel_t, uint8_t *, uint8_t *, uint8_t *))
{
    FILE *output = fopen(fn, "w");
    if (output == NULL)
    {
        puts("algo fallo");
        return false;
    }
    
    fprintf(output, "P3\n%ld %ld\n255\n", im->ancho, im->alto);
    //uso 255 porque es el valor maximo de un uint8_t
    for (size_t j = 0; j < im->alto; j++)
    {
        for (size_t i = 0; i < im->ancho; i++)
        {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            pixel_a_rgb(im->pixeles[j][i], &r, &g, &b);
            fprintf(output, "%d\n%d\n%d\n", r, g, b);
        }
    }
    fclose(output);
    return true;
}

void imagen_a_textura(imagen_t * im, uint16_t *tx)
{
    for (size_t j = 0; j < im ->alto; j++)
    {
        for (size_t i = 0; i < im ->ancho; i++)
            tx[(j * im ->ancho ) + i] = im ->pixeles[j][i];
    }
}

bool imagen_leer_ruta(char *rom,imagen_t *ruta,int shift){
    uint8_t pixelaux, leidos, aux=0;

        FILE *archivo=fopen("roms/6840.rom","rb");
        if(archivo==NULL){
        return false;
        }

    for(size_t imagenes=0;imagenes<4;imagenes++){
        for(size_t fil=0;fil<16;fil++){
            for(size_t col=0;col<ruta->ancho/8;col++){
                fread(&leidos,sizeof(uint8_t),1,archivo);
            }
        }

        for(size_t fil=0;fil<ruta->alto-32;fil++){
            
            for(size_t col=0;col<ruta->ancho;col++){
            
                fread(&leidos,sizeof(uint8_t),1,archivo);
                for(size_t bits=0;bits<8;bits++, col++){

                    aux = ruta->pixeles[fil][col];
                    pixelaux =(leidos & (0x80 >> (bits)))>>(7-bits);
                    aux |= (pixelaux<<(imagenes));
                    ruta->pixeles[fil][col]=aux;
                    
                }
                col--;
            }    
        }
        for(size_t fil=0;fil<16;fil++){
            for(size_t col=0;col<ruta->ancho/8;col++){
                fread(&leidos,sizeof(uint8_t),1,archivo);
            }
        }
    }
    fclose(archivo);

    for(size_t fil=0;fil<ruta->alto;fil++){
        for(size_t col=0;ruta->pixeles[fil][col]==0x00f;col++){
            ruta->pixeles[fil][col]=0;
        }
    }

        return true;
    }

    imagen_t *imagen_espejar(imagen_t *im){
        imagen_t *espejada = imagen_generar(im->ancho,im->alto,0);
        for(size_t fil = 0;fil<espejada->alto;fil++){
            for(size_t col=0;col<espejada->ancho;col++){
                espejada->pixeles[fil][col]=im->pixeles[fil][im->ancho-col-1];
            }
        }
        return espejada;
    }