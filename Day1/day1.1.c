// Day 1. Puzzle 1. Md915 && Special guest

/*

Explicación de este puzle:
Tienes una lista de elementos, todos son números de 3 cifras, y debes filtrarlos de tal manera que encuentres los 3 más comunes y los multipliques entre sí.

El resultado de esta multiplicación es la solución al primer puzle del primer día de Advent Of Code.

Todo estará solucionado en mi GitHub. (https://www.github.com/Md915/AdventOfCode2026)

*/

#include <stdio.h>
#include <stdlib.h>

#define MAX_N 1970

int comparar(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void){
    FILE *f = fopen("day1-input.txt", "r");
    if (!f){
        perror("No se pudo abrir el archivo");
        return EXIT_FAILURE;
    }

    int nums[MAX_N];
    size_t n = 0;

    while (n < MAX_N && fscanf(f, "%d", &nums[n]) == 1){ 
        // Por iteración, se lee un entero y se guarda en la posición nums[n].
        n++;
    }

    fclose(f);

    printf("Se han leído %zu números\n", n);

    qsort(nums, n, sizeof nums[0], comparar);

    // Los 3 valores más frecuentes y cuántas veces aparece cada uno
    int top_val[3] = {0, 0, 0};
    int top_cnt[3] = {0, 0, 0};

    int i = 0;
    while (i < n) {
        // j avanza hasta el final de la tanda de números iguales
        int j = i;
        while (j < n && nums[j] == nums[i]) {
            j++;
        }
        int cnt = j - i;

        // Si esta tanda entra en el top 3, la insertamos en su sitio
        for (int k = 0; k < 3; k++) {
            if (cnt > top_cnt[k]) {
                for (int m = 2; m > k; m--) {   // desplazamos los de abajo
                    top_cnt[m] = top_cnt[m - 1];
                    top_val[m] = top_val[m - 1];
                }
                top_cnt[k] = cnt;
                top_val[k] = nums[i];
                break;
            }
        }
        i = j;
    }

    for (int k = 0; k < 3; k++) {
        printf("%d aparece %d veces\n", top_val[k], top_cnt[k]);
    }

    long long producto = (long long)top_val[0] * top_val[1] * top_val[2];
    printf("Producto: %lld\n", producto);

    return EXIT_SUCCESS;

    return 0;
}