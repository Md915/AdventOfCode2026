// Day 1. Puzzle 1. Md915 && Special guest

/*

Parte 2 del puzle:
Tienes la misma lista de elementos, todos son números de 3 cifras, y debes filtrarlos de tal manera que encuentres los 3 MENOS comunes y los multipliques entre sí.

El resultado de esta multiplicación es la solución al segundo puzle del primer día de Advent Of Code.

Todo estará solucionado en mi GitHub. (https://www.github.com/Md915/AdventOfCode2026)

*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>   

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

    // Los 3 valores menos frecuentes y cuántas veces aparece cada uno
    int low_val[3] = {0, 0, 0};
    int low_cnt[3] = {INT_MAX, INT_MAX, INT_MAX};

    int i = 0;
    while (i < (int)n) {
        int j = i;
        while (j < (int)n && nums[j] == nums[i]) {
            j++;
        }
        int cnt = j - i;

        for (int k = 0; k < 3; k++) {
            if (cnt < low_cnt[k]) {            // < en vez de >
                for (int m = 2; m > k; m--) {
                    low_cnt[m] = low_cnt[m - 1];
                    low_val[m] = low_val[m - 1];
                }
                low_cnt[k] = cnt;
                low_val[k] = nums[i];
                break;
            }
        }
        i = j;
    }

    for (int k = 0; k < 3; k++) {
        printf("%d aparece %d veces\n", low_val[k], low_cnt[k]);
    }

    long long producto = (long long)low_val[0] * low_val[1] * low_val[2];
    printf("Producto: %lld\n", producto);
}