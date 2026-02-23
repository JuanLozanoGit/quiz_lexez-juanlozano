#include <stdio.h>
#include <ctype.h>
#include <string.h>

/**
 * Función que implementa el AFD (Autómata Finito Determinista)
 * Retorna 1 si la cadena es ACEPTADA, 0 si es RECHAZADA.
 */
int analizar(char *cadena) {
    int estado = 0;
    int i = 0;
    int n = strlen(cadena);

    if (n == 0) return 0;

    for (i = 0; i < n; i++) {
        char c = cadena[i];

        switch (estado) {
            case 0: 
                if (isalpha(c)) {
                    estado = 1;      // ID
                } else if (isdigit(c)) {
                    estado = 2;      // ENTERO
                } else if (c == '+') {
                    estado = 3;      // SUMA
                } else {
                    return 0;        
                }
                break;

            case 1: 
                if (!isalnum(c)) return 0;
                break;

            case 2: 
                if (!isdigit(c)) return 0;
                break;

            case 3: 
                if (c == '+') {
                    estado = 4;      // INCREMENTO
                } else {
                    return 0; 
                }
                break;

            case 4: 
                return 0; // No se acepta nada después de ++
        }
    }
    return (estado >= 1 && estado <= 4);
}

int main(int argc, char *argv[]) {
    // Verificamos si el usuario pasó el nombre del archivo por terminal
    if (argc < 2) {
        printf("Error: Debes proporcionar el archivo de entrada.\n");
        printf("Ejemplo: %s entrada.txt\n", argv[0]);
        return 1;
    }

    // Abrimos el archivo que el usuario escribió en la terminal (argv[1])
    FILE *archivo = fopen(argv[1], "r");
    char linea[100];

    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo '%s'.\n", argv[1]);
        return 1;
    }

    printf("--- RESULTADOS DEL ANALIZADOR ---\n");

    while (fgets(linea, sizeof(linea), archivo)) {
        linea[strcspn(linea, "\r\n")] = 0;
        
        if (strlen(linea) > 0) {
            if (analizar(linea)) {
                printf("Cadena [%s]: ACEPTA\n", linea);
            } else {
                printf("Cadena [%s]: NO ACEPTA\n", linea);
            }
        }
    }

    fclose(archivo);
    printf("----------------------------------\n");

    return 0;
}