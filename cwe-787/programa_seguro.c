#include <stdio.h>
#include <string.h>

/*
 * Version corregida de CWE-787 (Out-of-bounds Write).
 *
 * La version vulnerable usa gets(buf), que no conoce el tamanio de "buf" y
 * copia TODO lo que el usuario escriba, incluso mas alla del arreglo,
 * sobrescribiendo variables vecinas en la pila (en este caso "cookie").
 *
 * La correccion:
 *   1. Elimina gets() (eliminada del propio glibc por insegura) y usa
 *      fgets(buf, sizeof(buf), stdin), que SI respeta el tamanio del
 *      buffer y nunca escribe mas alla de el.
 *   2. Quita el salto de linea que fgets conserva.
 *
 * Con este cambio, sin importar cuantos caracteres escriba el usuario,
 * "cookie" nunca puede ser modificado desde la entrada: el reto
 * (lograr que cookie valga 0x41424344) ya no es posible.
 */
int main()
{
    int cookie;
    char buf[4];

    printf("buf: %08p cookie: %08p\n", &buf, &cookie);

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 1;
    }
    buf[strcspn(buf, "\n")] = '\0';

    if (cookie == 0x41424344)
        printf("\nGanaste!\n");
    else
        printf("\nPerdiste\n");

    return 0;
}
