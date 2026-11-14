#include <stdio.h>
#include <stdlib.h>

void hanoi (int n, char origen, char destino, char auxiliar, int *contador)
{
    if (n == 1)
    {
        (*contador)++;
        printf("Movimiento %d: disco 1 de %c a %c\n", *contador, origen, destino);
        return;
    }

    hanoi(n - 1, origen, auxiliar, destino, contador);

    (*contador)++;
    printf("Movimiento %d: disco %d de %c a %c\n", *contador, n, origen, destino);

    hanoi(n-1, auxiliar, destino, origen, contador);
}

int main(void)
{
    int n, contador = 0;

    printf("=== TORRES DE HANOI ===\n");
    printf("Ingrese el numero de discos: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20)
    {
        printf("Ingrese un numero entre 1 y 20: \n");
        return 1;

    }

    printf("\nSolucion con %d discos (A -> C usando B): \n\n", n);
    hanoi(n, 'A', 'C', 'B', &contador);

    printf("\nTotal de movimientos: %d\n", contador);
    printf("Minimo teorico (2^n-1): %d\n", (1 << n) - 1);

    getchar();
    getchar();
    return 0;
}
