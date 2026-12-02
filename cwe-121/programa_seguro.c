#include <stdio.h>
#include <string.h>

/*
 * Version corregida de CWE-121 (Stack-based Buffer Overflow).
 *
 * La version vulnerable usa gets(buf), que no conoce el tamanio de "buf" y
 * copia TODA la entrada del usuario sin validar su longitud. Esto permite
 * sobrescribir, mas alla de "buf", la variable "cookie", el puntero de pila
 * guardado (EBP) e incluso la direccion de retorno de main(), lo que hace
 * posible desviar el flujo de ejecucion hacia cualquier instruccion del
 * programa (en este caso, el printf("ganaste guillermo!\n") sin cumplir la
 * condicion original).
 *
 * La correccion:
 *   1. Elimina gets() (retirada de la propia glibc por insegura) y usa
 *      fgets(buf, sizeof(buf), stdin), que SI respeta el tamanio del
 *      buffer y nunca escribe mas alla de el.
 *   2. Quita el salto de linea que fgets conserva.
 *
 * Con este cambio, sin importar cuantos caracteres escriba el usuario,
 * "cookie", el EBP guardado y la direccion de retorno nunca pueden ser
 * modificados desde la entrada: ni el reto original ni el desvio del flujo
 * de ejecucion son posibles.
 */
int main()
{
    int cookie;
    char buf[10];

    printf("buf: %08x cookie: %08x\n", (unsigned int)&buf, (unsigned int)&cookie);

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 1;
    }
    buf[strcspn(buf, "\n")] = '\0';

    if (cookie == 0x000d0a00)
        printf("ganaste guillermo!\n");

    return 0;
}
