#include <stdio.h>
#include <stdlib.h>

/*
 * Version corregida de CWE-78 (OS Command Injection).
 *
 * La version vulnerable concatenaba la entrada del usuario (argv[1]) dentro
 * de una cadena de texto ("cat " + argv[1]) y la pasaba a system(), el cual
 * invoca /bin/sh -c "<cadena>". Como el shell interpreta metacaracteres como
 * ';', '|', '&&', etc., cualquier contenido adicional en argv[1] se ejecuta
 * como un comando independiente (por ejemplo, "texto.txt; ls -l" ejecuta
 * tambien "ls -l", y una entrada como ";rm -rf /" intenta borrar el sistema
 * de archivos completo).
 *
 * La correccion consiste en NO delegar nunca al shell el manejo de entrada
 * no confiable. En lugar de construir un comando "cat <archivo>" y pasarlo a
 * system(), el propio programa abre y lee el archivo usando llamadas de E/S
 * estandar (fopen/fread). De esta manera el contenido de argv[1] se usa
 * unicamente como un nombre de archivo, nunca como parte de un comando de
 * shell, por lo que ';', '|', '&&' y demas metacaracteres pierden cualquier
 * significado especial: dejan de ser inyectables.
 */
int main(int argc, char **argv)
{
    FILE *archivo;
    char buffer[4096];
    size_t leidos;

    if (argc < 2) {
        fprintf(stderr, "Uso: %s <archivo>\n", argv[0]);
        return 1;
    }

    archivo = fopen(argv[1], "rb");
    if (archivo == NULL) {
        perror("No se pudo abrir el archivo");
        return 1;
    }

    while ((leidos = fread(buffer, 1, sizeof(buffer), archivo)) > 0) {
        fwrite(buffer, 1, leidos, stdout);
    }

    fclose(archivo);
    return 0;
}
