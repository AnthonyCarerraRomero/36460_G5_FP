// Programa que permite reguistrar el id, nombres, apellidos y tres notas para calcular un promedio y determinar si esta aprobado o reprobado
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>
//RF07: Centralizar rutas y nombres de carpeta/archivo en constantes
#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
//RF01: Agrupar los datos de una entidad en una estructura y asignar tamanos seguros
typedef struct {
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1;
    float notaP2;
    float notaP3;
    float promedio;
    char estado[15];
} Estudiante;

void crearCarpeta(void);
void limpiarBuffer(void);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);

int main(void) {
    char continuar;
//RF07: Crear/asegurar el directorio antes de registrar estudiantes 
    crearCarpeta();
//RF08: Permitir multiples registros en una misma ejecucion sin borrar previos
    do {
        registrarEstudiante();
        printf("\nDesea registrar otro estudiante? (S/N): ");
        if (scanf(" %c", &continuar) != 1) {
            continuar = 'N';
        }
        limpiarBuffer();
    } while (continuar == 'S' || continuar == 's');

    printf("\nFin del programa.\n");
    return 0;
}
//RF07: Aislar la creacion de la carpeta en una funcion dedicada
void crearCarpeta(void) {
    _mkdir(CARPETA);
}
//Limpiar lo que quedo sin leer en la entrada tras usar scanf para evitar que se salte la siguiente lectura
void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
//RF02: Validar longitud y prefijo antes de recorrer digitos; normalizar 'l' a 'L'
int validarID(char id[]) {
    int i;
    if (strlen(id) != 9) {
        return 0;
    }
    if (id[0] != 'L' && id[0] != 'l') {
        return 0;
    }
    for (i = 1; i < 9; i++) {
        if (!isdigit((unsigned char)id[i])) {
            return 0;
        }
    }
    id[0] = 'L';
    return 1;
}
//RF04: Comprobar longitud minima antes de leer el sufijo con strcmp
int validarCorreo(char correo[]) {
    char dominio[] = "@espe.edu.ec";
    int lc = (int)strlen(correo);
    int ld = (int)strlen(dominio);
    if (lc <= ld) {
        return 0;
    }
    return strcmp(correo + lc - ld, dominio) == 0;
}
//RF05] : Reutilizar una funcion y validar tanto lectura numerica como rango [0, 20]
float ingresarNota(char mensaje[]) {
    float nota;
    int leido;
    do {
        printf("%s", mensaje);
        leido = scanf("%f", &nota);
        limpiarBuffer();

        if (leido != 1 || nota < 0.0f || nota > 20.0f) {
            printf("ERROR: La nota debe estar entre 0 y 20.\n");
            nota = -1.0f;
        }
    } while (nota < 0.0f || nota > 20.0f);
    return nota;
}
//RF06: Usar constantes float (3.0f, 14.0f) y modificar por puntero
void calcularPromedio(Estudiante *e) {
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0f;
    if (e->promedio >= 14.0f) {
        strcpy(e->estado, "APROBADO");
    } else {
        strcpy(e->estado, "NO APROBADO");
    }
}

void registrarEstudiante(void) {
    FILE *archivo;
    //RF01: Declarar una variable estructurada por registro
    Estudiante e;
    int idValido;

    printf("\n========================================\n");
    printf("      REGISTRO DE ESTUDIANTE ESPE\n");
    printf("========================================\n");
//RF02: Limitar scanf a %9s y guardar el resultado en una variable
    do {
        printf("Ingrese ID (Ej. L00007077): ");
        scanf("%9s", e.id);
        limpiarBuffer();
        idValido = validarID(e.id);
        if (!idValido) {
            printf("ERROR: Formato de ID incorrecto.\n");
        }
    } while (!idValido);
//RF03: Usar fgets para nombres/apellidos con espacios y quitar '\n' con strcspn
    printf("Ingrese apellidos: ");
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")] = '\0';
//RF04: Reintentar hasta obtener un correo valido que termine en @espe.edu.ec
    do {
        printf("Ingrese correo institucional: ");
        fgets(e.correo, sizeof(e.correo), stdin);
        e.correo[strcspn(e.correo, "\n")] = '\0';
        if (!validarCorreo(e.correo)) {
            printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
        }
    } while (!validarCorreo(e.correo));
//RF05: Solicitar P1, P2 y P3 individualmente en orden
    e.notaP1 = ingresarNota("Ingrese Nota P1: ");
    e.notaP2 = ingresarNota("Ingrese Nota P2: ");
    e.notaP3 = ingresarNota("Ingrese Nota P3: ");
//RF06: Calcular promedio y estado antes de mostrar y guardar
    calcularPromedio(&e);

    printf("\nPromedio: %.2f\n", e.promedio);
    printf("Estado  : %s\n", e.estado);
//RF07 y RF08: Abrir en modo "a", verificar NULL, usar '|' y cerrar con fclose
    archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL) {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo,
            "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
            e.id,
            e.apellidos,
            e.nombres,
            e.correo,
            e.notaP1,
            e.notaP2,
            e.notaP3,
            e.promedio,
            e.estado);

    fclose(archivo);
    printf("Registro guardado correctamente.\n");
}
