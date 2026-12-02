#include <stdlib.h>
#include <stdio.h>

#define LOOPS 100
#define MAXSIZE 256

/*
 * Version corregida de CWE-401 (Missing Release of Memory after Effective
 * Lifetime).
 *
 * La version vulnerable llama a malloc() dentro del bucle "for" en cada una
 * de las 100 iteraciones, pero guarda cada nueva direccion en la MISMA
 * variable "pointer", sobrescribiendo la direccion anterior. Como free()
 * solo se llama UNA vez, despues del bucle, solo se libera el ultimo bloque
 * asignado: los otros 99 bloques (99 * 256 = 25,344 bytes) quedan reservados
 * sin que ningun puntero los referencie, es decir, se vuelven irrecuperables
 * mientras el proceso siga vivo (memory leak).
 *
 * La correccion es la que la propia guia sugiere: mover la llamada a free()
 * DENTRO del bucle, inmediatamente despues de usar el bloque reservado en
 * esa misma iteracion, de modo que cada malloc() tenga su free() antes de
 * que "pointer" se reescriba con la siguiente direccion.
 */
int main(int argc, char **argv)
{
    int count = 0;
    char *pointer = NULL;

    for (count = 0; count < LOOPS; count++)
    {
        pointer = (char *)malloc(sizeof(char) * MAXSIZE);
        free(pointer);
        pointer = NULL;
    }

    return count;
}
