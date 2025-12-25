#include <stdio.h>
#include "biblioteca.h"

int main() {
    struct Libro libros[MAX_LIBROS];
    int n = 0, opcion;

    do {
        printf("\n--- MENU BIBLIOTECA ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: registrarLibro(libros, &n); break;
            case 2: mostrarLibros(libros, n); break;
            case 3: buscarLibro(libros, n); break;
            case 4: actualizarEstado(libros, n); break;
            case 5: eliminarLibro(libros, &n); break;
            case 6: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida.\n");
        }

    } while (opcion != 6);

    return 0;
}
