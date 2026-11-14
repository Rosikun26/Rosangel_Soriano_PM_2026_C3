#include <stdio.h>
#include <stdlib.h>
#define TAM_INICIAL 16

int main(void)
{
    FILE *archivo;
    char *texto;
    size_t capacidad = TAM_INICIAL;
    size_t longitud = 0;
    int c;
    int realocaciones = 0;

    archivo = fopen("texto.txt", "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir 'texto.txt'\n");
        return 1;
    }

    texto = (char *)malloc(capacidad * sizeof(char));
    if (texto == NULL) {
        printf("Error: malloc fallo\n");
        fclose(archivo);
        return 1;
    }
    printf("malloc: reservados %zu bytes\n", capacidad);

    while ((c = fgetc(archivo)) != EOF) {
        if (longitud + 1 >= capacidad) {
            capacidad *= 2;
            char *temp = (char *)realloc(texto, capacidad * sizeof(char));
            if (temp == NULL) {
                printf("Error: realloc fallo\n");
                free(texto);
                fclose(archivo);
                return 1;
            }
            texto = temp;
            realocaciones++;
            printf("realloc #%d: nueva capacidad = %zu bytes\n",
                   realocaciones, capacidad);
        }
        texto[longitud++] = (char)c;
    }
    texto[longitud] = '\0';

    char *ajustado = (char *)realloc(texto, longitud + 1);
    if (ajustado != NULL) {
        texto = ajustado;
    }

    printf("\n----- CONTENIDO DEL ARCHIVO -----\n%s\n", texto);
    printf("---------------------------------\n");
    printf("Caracteres leidos : %zu\n", longitud);
    printf("Veces que se uso realloc para crecer: %d\n", realocaciones);

    free(texto);
    fclose(archivo);
    return 0;
}
