#include <stdio.h>
#include <string.h>

#define MAX_TITULO 100
#define MAX_AUTOR 50
#define MAX_LIBROS 10

typedef struct{
    int id;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    int anio;
    char estado[15];
}Libro;

// Funciones
void agregarLibro(Libro libros[], int *total);
void mostrarLibros(Libro libros[], int total);
void buscarLibro(Libro libros[], int total);
void cambiarEstado(Libro libros[], int total);
void eliminarLibro(Libro libros[], int *total);
int idExiste(Libro libros[], int total, int id);


void limpiarBuffer() {
    while (getchar()!= '\n');
}

int idExiste(Libro libros[], int total, int id) {
    for (int i = 0; i < total; i++) {
        if (libros[i].id == id) return 1;
    }
    return 0;
}

void agregarLibro(Libro libros[], int *total) {
    if (*total >= MAX_LIBROS) {
        printf("No se pueden agregar más libros (máximo %d)\n", MAX_LIBROS);
        return;
    }
    
    Libro nuevo;
    
    // ID único
    do {
        printf("ID del libro: ");
        scanf("%d", &nuevo.id);
        limpiarBuffer();
        
        if (idExiste(libros, *total, nuevo.id)) {
            printf("ID ya existe. Use otro.\n");
        }
    } while (idExiste(libros, *total, nuevo.id));
    
    // Título
    printf("Título: ");
    fgets(nuevo.titulo, MAX_TITULO, stdin);
    nuevo.titulo[strlen(nuevo.titulo)-1] = '\0';
    
    // Autor
    printf("Autor: ");
    fgets(nuevo.autor, MAX_AUTOR, stdin);
    nuevo.autor[strlen(nuevo.autor)-1] = '\0';
    
    // Año
    printf("Año de publicación: ");
    scanf("%d", &nuevo.anio);
    limpiarBuffer();
    
    // Estado inicial
    strcpy(nuevo.estado, "Disponible");
    
    libros[*total] = nuevo;
    (*total)++;
    printf("Libro agregado exitosamente.\n\n");
}

void mostrarLibros(Libro libros[], int total) {
    if (total == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    
    printf("\nLista de libros\n");
    printf("ID  Titulo                    Autor              Año  Estado\n");
    
    for (int i = 0; i < total; i++) {
        printf("%-3d %-25s %-18s %-4d %s\n",
               libros[i].id,
               libros[i].titulo,
               libros[i].autor,
               libros[i].anio,
               libros[i].estado);
    }
    printf("\n");
}

void buscarLibro(Libro libros[], int total) {
    if (total == 0) {
        printf("No hay libros para buscar.\n");
        return;
    }
    
    int opcion;
    printf("Buscar por:\n1. ID\n2. Título\nOpción: ");
    scanf("%d", &opcion);
    limpiarBuffer();
    
    if (opcion == 1) {
        int id;
        printf("ID: ");
        scanf("%d", &id);
        limpiarBuffer();
        
        for (int i = 0; i < total; i++) {
            if (libros[i].id == id) {
                printf("\nID: %d\n", libros[i].id);
                printf("Título: %s\n", libros[i].titulo);
                printf("Autor: %s\n", libros[i].autor);
                printf("Año: %d\n", libros[i].anio);
                printf("Estado: %s\n", libros[i].estado);
                return;
            }
        }
        printf("Libro no encontrado.\n");
        
    } else if (opcion == 2) {
        char titulo[MAX_TITULO];
        printf("Título: ");
        fgets(titulo, MAX_TITULO, stdin);
        titulo[strlen(titulo)-1] = '\0';
        
        for (int i = 0; i < total; i++) {
            if (strstr(libros[i].titulo, titulo) != NULL) {
                printf("\nID: %d\n", libros[i].id);
                printf("Título: %s\n", libros[i].titulo);
                printf("Autor: %s\n", libros[i].autor);
                printf("Año: %d\n", libros[i].anio);
                printf("Estado: %s\n", libros[i].estado);
                return;
            }
        }
        printf("Libro no encontrado.\n");
    }
    printf("\n");
}
/*
strstr() - Buscar un texto Dentro de otro o cadena dentro de otra cadena

Se usa para buscar si un texto aparece dentro de otro texto.

Si strstr() encuentra el texto, devuelve un puntero a donde lo encontró.
Si NO lo encuentra, devuelve NULL osea cero.

Tambien se usa el fgets para leer las cadenas de textos que contienen espacios, en este caso los nombres de los libros, ademas de que 
es necesario el limpiarBuffer antes del fgets para que limpie el residuo del scanf al leer el numeor y si no ponemos el LimpiarBuffer
el fgets lo leera y se saltara la pregunta sin dejar escribir nada
*/

void cambiarEstado(Libro libros[], int total) {
    if (total == 0) {
        printf("No hay libros para modificar.\n\n");
        return;
    }
    
    int id;
    printf("ID del libro: ");
    scanf("%d", &id);
    limpiarBuffer();
    
    for (int i = 0; i < total; i++) {
        if (libros[i].id == id) {
            printf("Estado actual: %s\n", libros[i].estado);
            
            if (strcmp(libros[i].estado, "Disponible") == 0) {
                strcpy(libros[i].estado, "Prestado");
            } else {
                strcpy(libros[i].estado, "Disponible");
            }
            
            printf("Nuevo estado: %s\n", libros[i].estado);
            return;
        }
    }
    printf("Libro no encontrado\n");
}

/*
strcpy() = Copiar texto
Se usa para copiar un texto en otro.
strcmp() = Comparar textos
Se usa para comparar si dos textos son iguales.
*/

void eliminarLibro(Libro libros[], int *total) {
    if (*total == 0) {
        printf("No hay libros para eliminar\n");
        return;
    }
    
    int id;
    printf("ID del libro a eliminar:");
    scanf("%d", &id);
    limpiarBuffer();
    
    for (int i = 0; i < *total; i++) {
        if (libros[i].id == id) {
            if (strcmp(libros[i].estado, "Prestado")==0){
                printf("No se puede eliminar un libro que esta prestado.\n");
                return;}
            // Mover libros
            for (int j = i; j < *total - 1; j++) {
                libros[j] = libros[j + 1];
            }
            (*total)--;
            printf("Libro eliminado.\n");
            return;
        }
    }
    printf("Libro no encontrado.\n\n");
}

int main() {
    Libro libros[MAX_LIBROS];
    int total = 0;
    int opcion;
    printf("Biblioteca\n"); 
    do {
        printf("\nMenu\n");
        printf("1)Agregar libro\n");
        printf("2)Mostrar libros\n");
        printf("3)Buscar libro\n");
        printf("4)Cambiar estado\n");
        printf("5)Eliminar libro\n");
        printf("6)Salir\n");
        printf("Seleccione una opción:");
        scanf("%d", &opcion);
        switch(opcion) {
            case 1: agregarLibro(libros, &total);
            break;
            case 2: mostrarLibros(libros, total);
            break;
            case 3: buscarLibro(libros, total);
            break;
            case 4: cambiarEstado(libros, total);
            break;
            case 5: eliminarLibro(libros, &total);
            break;
            case 6: printf("Saliendo del programa\n"); 
            break;
            default: printf("Opción inválida\n");
        }
    } while(opcion != 6);
    
    return 0;
}
