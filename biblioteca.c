#include <stdio.h>
#include <string.h>
#include "biblioteca.h"

void convertirMinusculas(char texto[]) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] += 32;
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
    int existe, valido;

    if (*n >= MAX_LIBROS) {
        printf("No se pueden registrar mas libros.\n");
        return;
    }

    /* ---------- ID ---------- */
    do {
        existe = 0;
        valido = 1;

        printf("ID del libro: ");
        if (scanf("%d", &libros[*n].id) != 1) {
            printf("Entrada invalida. Ingrese un numero.\n");
            while (getchar() != '\n');
            valido = 0;
        } else if (libros[*n].id <= 0) {
            printf("El ID debe ser un numero positivo.\n");
            valido = 0;
        } else {
            for (int i = 0; i < *n; i++) {
                if (libros[i].id == libros[*n].id) {
                    existe = 1;
                    printf("El ID ya existe.\n");
                }
            }
            if (existe) valido = 0;
        }
    } while (!valido);

    /* ---------- TITULO ---------- */
    printf("Titulo: ");
    scanf(" %[^\n]", libros[*n].titulo);

    /* ---------- AUTOR ---------- */
    printf("Autor: ");
    scanf(" %[^\n]", libros[*n].autor);

    /* ---------- AÑO ---------- */
    do {
        printf("Anio de publicacion: ");
        if (scanf("%d", &libros[*n].anio) != 1) {
            printf("Entrada invalida. Ingrese un numero.\n");
            while (getchar() != '\n');
            libros[*n].anio = -1;
        } else if (libros[*n].anio <= 0) {
            printf("Anio invalido. Debe ser positivo.\n");
        }
    } while (libros[*n].anio <= 0);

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
        printf(" | %4d | %s\n", libros[i].anio, libros[i].estado);
    }
}

void buscarLibro(struct Libro libros[], int n) {
    int opcion, id;
    char titulo[100];

    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    do {
        printf("Buscar por:\n1. ID\n2. Titulo\nOpcion: ");
        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            while (getchar() != '\n');
            opcion = 0;
        }
    } while (opcion != 1 && opcion != 2);

    if (opcion == 1) {
        do {
            printf("Ingrese ID: ");
            if (scanf("%d", &id) != 1) {
                printf("Entrada invalida.\n");
                while (getchar() != '\n');
                id = -1;
            }
        } while (id <= 0);

        for (int i = 0; i < n; i++) {
            if (libros[i].id == id) {
                mostrarLibros(&libros[i], 1);
                return;
            }
        }
        printf("Libro no encontrado.\n");

    } else {
        printf("Ingrese titulo: ");
        scanf(" %[^\n]", titulo);
        convertirMinusculas(titulo);

        for (int i = 0; i < n; i++) {
            char aux[100];
            strcpy(aux, libros[i].titulo);
            convertirMinusculas(aux);

            if (strcmp(aux, titulo) == 0) {
                mostrarLibros(&libros[i], 1);
                return;
            }
        }
        printf("Libro no encontrado.\n");
    }
}

void actualizarEstado(struct Libro libros[], int n) {
    int id;

    if (n == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    do {
        printf("Ingrese ID del libro: ");
        if (scanf("%d", &id) != 1) {
            printf("Entrada invalida.\n");
            while (getchar() != '\n');
            id = -1;
        }
    } while (id <= 0);

    for (int i = 0; i < n; i++) {
        if (libros[i].id == id) {
            if (strcmp(libros[i].estado, "Disponible") == 0)
                strcpy(libros[i].estado, "Prestado");
            else
                strcpy(libros[i].estado, "Disponible");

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

    do {
        printf("Ingrese ID del libro a eliminar: ");
        if (scanf("%d", &id) != 1) {
            printf("Entrada invalida.\n");
            while (getchar() != '\n');
            id = -1;
        }
    } while (id <= 0);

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
