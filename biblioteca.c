#include <stdio.h>
#include <string.h>
#include "biblioteca.h"

void convertirMinusculas(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] + 32;
        }
    }
}

void imprimirColumna(char texto[], int ancho) {
    int i;

    for (i = 0; texto[i] != '\0' && i < ancho; i++) {
        printf("%c", texto[i]);
    }

    while (i < ancho) {
        printf(" ");
        i++;
    }
}

void registrarLibro(struct Libro libros[], int *n) {
    int id, existe = 0;

    if (*n >= MAX_LIBROS) {
        printf("No se pueden registrar mas libros.\n");
        return;
    }

    printf("ID del libro: ");
    if (scanf("%d", &id) != 1) {
        printf("Entrada invalida. Debe ingresar un numero.\n");
        while (getchar() != '\n');
        return;
    }

    if (id <= 0) {
        printf("El ID debe ser un numero positivo.\n");
        return;
    }

    for (int i = 0; i < *n; i++) {
        if (libros[i].id == id) {
            existe = 1;
        }
    }

    if (existe) {
        printf("El ID ya existe.\n");
        return;
    }

    libros[*n].id = id;

    printf("Titulo: ");
    scanf(" %[^\n]", libros[*n].titulo);

    printf("Autor: ");
    scanf(" %[^\n]", libros[*n].autor);

    printf("Anio de publicacion: ");
    if (scanf("%d", &libros[*n].anio) != 1) {
        printf("Entrada invalida. Debe ingresar un numero.\n");
        while (getchar() != '\n');
        return;
    }

    if (libros[*n].anio <= 0) {
        printf("Anio invalido.\n");
        return;
    }

    strcpy(libros[*n].estado, "Disponible");

    (*n)++;
    printf("Libro registrado correctamente.\n");
}

void mostrarLibros(struct Libro libros[], int n) {
    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("\nID   | ");
    imprimirColumna("Titulo", 25);
    printf(" | ");
    imprimirColumna("Autor", 25);
    printf(" | Anio | Estado\n");

    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-4d | ", libros[i].id);
        imprimirColumna(libros[i].titulo, 25);
        printf(" | ");
        imprimirColumna(libros[i].autor, 25);
        printf(" | %4d | %s\n",
               libros[i].anio,
               libros[i].estado);
    }
}

void buscarLibro(struct Libro libros[], int n) {
    int opcion, id;
    char titulo[100];

    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("Buscar por:\n");
    printf("1. ID\n");
    printf("2. Titulo\n");
    printf("Opcion: ");
    if (scanf("%d", &opcion) != 1) {
        printf("Entrada invalida.\n");
        while (getchar() != '\n');
        return;
    }

    switch (opcion) {
        case 1:
            printf("Ingrese ID: ");
            if (scanf("%d", &id) != 1) {
                printf("Entrada invalida.\n");
                while (getchar() != '\n');
                return;
            }

            for (int i = 0; i < n; i++) {
                if (libros[i].id == id) {
                    mostrarLibros(&libros[i], 1);
                    return;
                }
            }
            printf("Libro no encontrado.\n");
            break;

        case 2:
            printf("Ingrese titulo: ");
            scanf(" %[^\n]", titulo);
            convertirMinusculas(titulo);

            for (int i = 0; i < n; i++) {
                char tituloLibro[100];
                strcpy(tituloLibro, libros[i].titulo);
                convertirMinusculas(tituloLibro);

                if (strcmp(tituloLibro, titulo) == 0) {
                    mostrarLibros(&libros[i], 1);
                    return;
                }
            }
            printf("Libro no encontrado.\n");
            break;

        default:
            printf("Opcion invalida.\n");
    }
}

void actualizarEstado(struct Libro libros[], int n) {
    int id;

    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("Ingrese ID del libro: ");
    if (scanf("%d", &id) != 1) {
        printf("Entrada invalida.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < n; i++) {
        if (libros[i].id == id) {
            if (strcmp(libros[i].estado, "Disponible") == 0) {
                strcpy(libros[i].estado, "Prestado");
            } else {
                strcpy(libros[i].estado, "Disponible");
            }
            printf("Estado actualizado correctamente.\n");
            return;
        }
    }

    printf("Libro no encontrado.\n");
}
void eliminarLibro(struct Libro libros[], int *n) {
    int id;

    if (*n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("Ingrese ID del libro a eliminar: ");
    if (scanf("%d", &id) != 1) {
        printf("Entrada invalida.\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < *n; i++) {
        if (libros[i].id == id) {
            for (int j = i; j < *n - 1; j++) {
                libros[j] = libros[j + 1];
            }
            (*n)--;
            printf("Libro eliminado correctamente.\n");
            return;
        }
    }

    printf("Libro no encontrado.\n");
}
