#include <stdio.h> //para usar printf, scanf y trabajar con archivos
#include <stdlib.h> //libreria general, viene por defecto
#include <string.h> //para trabajar con textos (strlen, strcpy, etc.)
#include <ctype.h> //para usar isdigit y ver si algo es un numero
#include <direct.h> //para crear la carpeta con _mkdir

#define CARPETA "ESTUDIANTE_CRUD" //nombre de la carpeta
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt" //aqui se guardan los estudiantes

//este es nuestra estructura para los datos de estudiantes
typedef struct
{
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

void crearCarpeta(void)
{
    _mkdir(CARPETA); //crea un directorio o carpeta
}

//esta funcion sirve para vaciar lo que quedo pendiente en el teclado (generalmente el ENTER)
void limpiarBuffer(void)
{
    int c;
    //getchar lee un caracter del teclado
    //el ciclo se repite hasta encontrar el ENTER ('\n') o el fin de los datos (EOF)
    while((c=getchar()) != '\n' && c!=EOF)
    {

    }
}
//esta funcion sirve para verificar si el formato es el adecuado
int validarId (char id[])
{
    int i;

    //verifica cuantos caractacteres tiene el texto, si es distinto que 9 devuelve 0
    if (strlen(id) !=9)
        return 0;

    if (id[0] !='L' && id[0]!='l'){
        return 0; // si es distinto a 'L/l' significa que esta mal el formato de entrada
    }

    //en esta parte comensamos con el valor numero, nos saltamos la letra.
    for (i=1; i<9; i++){
         //!isdigit lo que hace es verificar si los datos son numero, si no lo son devuelve cero
        if (!isdigit(id[i]))
            return 0;
    }

    id[0] = 'L';
    return 1;
}

//revisa que el correo termine en @espe.edu.ec
int validarCorreo(char correo[])
{
    char dominio[]="@espe.edu.ec"; //con esto se compara el final del correo
    int lc = strlen (correo); //cuenta cuantos caracteres tiene el correo
    int ld = strlen (dominio); //cuenta cuantos caracteres tiene el dominio

    //si el correo es igual o mas corto que el dominio, no tiene nombre de usuario
    if (lc<=ld){
        return 0;
    }

    //correo + lc - ld salta hasta donde deberia empezar el dominio
    //strcmp compara los dos textos y da 0 si son iguales
    return strcmp(correo + lc - ld, dominio)==0;
}

//pide una nota y la repite hasta que este entre 0 y 20
float ingresarNota(char mensaje[])
{
    float nota;

    do{
        printf("%s", mensaje);
        scanf("%f", &nota);
        limpiarBuffer(); //descarta lo que haya quedado sin leer (generalmente el enter)

        if (nota < 0 || nota >20){
            printf("Error: la nota debe estar entre 0 y 20");
        }
    }while(nota < 0 || nota>20); //si la nota no es valida, la pide otra vez

    return nota;
}

//calcula el promedio de las 3 notas y dice si aprobo o no
void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3)/3.0;

    //strcpy lo qure hace es asignar el texto a una variable,
    // en este caso a nuestro vector estado[] de nunestra estructura
    if (e->promedio >= 14){
        strcpy (e->estado, "APROBADO"); //asignamos una cadena de caracteres en otro
    }else{
        strcpy(e->estado, "NO APROBADO");
    }

}

void registrarEstudiante(void)
{
    FILE *archivo;
    archivo = fopen(ARCHIVO, "a"); //"a" abre o crea para agregar y no borra el contenido anterior
    Estudiante e;

    printf("\n========================================\n");
    printf("      REGISTRO DE ESTUDIANTE ESPE\n");
    printf("========================================\n");

    do
    {
        printf("Ingrese ID (Ej. L00007077): ");
        scanf("%9s", e.id);
        limpiarBuffer();

        if (!validarId(e.id))
            printf("ERROR: Formato de ID incorrecto. \n");
    }while(!validarId(e.id));

    printf("Ingrese apellidos: ");
    //fgets: sirve para leer una linea de texto y guardarla en una variable
    //stdin: lee desde el teclado
    //estructura del fgets(donde_guardar, cuantos_caracteres_maximo, de_donde_leer)
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0'; //quita el Enter que fgets dejó al final del texto

    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")]='\0';

    do{
        printf("Ingrese correo institucional: ");
        fgets(e.correo, sizeof(e.correo), stdin);
        e.correo[strcspn(e.correo, "\n")]= '\0';

        if (!validarCorreo(e.correo))
            printf("ERRROR: El correo debe terminar en @espe.edu.ec\n");
    }while(!validarCorreo(e.correo));

    e.notaP1=ingresarNota("\nIngrese nota P1: ");
    e.notaP2=ingresarNota("Ingrese nota P2: ");
    e.notaP3=ingresarNota("Ingrese nota P3: ");

    calcularPromedio(&e);

    printf("\nPromedio: %.2f\n", e.promedio);
    printf("Estado : %s\n", e.estado);

    if (archivo==NULL){
        printf("ERROR: No se puedo abrir el archivo. \n");
        return;
    }

    //en esta parte lo que hace es guardar todos los datos del estudiante en el archivo de extensión .txt
    //fprintf: escribe texto en el archivo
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

    fclose(archivo);//cierra el archivo cuando termina de usarlo

    printf("Registro guardado correctamente. \n");

}

void ListarEstudiantes(Estudiante *e)
{
    FILE *archivo;
    int contador = 0;

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL)
    {
        printf("\nNo hay estudiantes registrados o no se pudo abrir el archivo.\n");
        return;
    }

    printf("\n========================================\n");
    printf("     LISTADO DE ESTUDIANTES ESPE\n");
    printf("========================================\n");

    while (fscanf(archivo, "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]\n",
                  e->id,
                  e->apellidos,
                  e->nombres,
                  e->correo,
                  &e->notaP1,
                  &e->notaP2,
                  &e->notaP3,
                  &e->promedio,
                  e->estado) == 9)
    {
        contador++;
        printf("\nEstudiante #%d\n", contador);
        printf("ID        : %s\n", e->id);
        printf("Apellidos : %s\n", e->apellidos);
        printf("Nombres   : %s\n", e->nombres);
        printf("Correo    : %s\n", e->correo);
        printf("Notas     : P1: %.2f | P2: %.2f | P3: %.2f\n", e->notaP1, e->notaP2, e->notaP3);
        printf("Promedio  : %.2f (%s)\n", e->promedio, e->estado);
        printf("----------------------------------------\n");
    }

    if (contador == 0)
    {
        printf("El archivo esta vacio.\n");
    }
    else
    {
        printf("Total de estudiantes registrados: %d\n", contador);
    }

    fclose(archivo);
}

void eliminarEstudiante(void)
{
    FILE *archivo, *temp;
    Estudiante e;
    char idBuscado[10];
    int encontrado = 0;
    int eliminado = 0;
    char confirmar;

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL)
    {
        printf("\nNo hay estudiantes registrados o no se pudo abrir el archivo.\n");
        return;
    }

    printf("\n========================================\n");
    printf("        ELIMINAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    do
    {
        printf("Ingrese el ID del estudiante a eliminar (Ej. L00007077): ");
        scanf("%9s", idBuscado);
        limpiarBuffer();

        if (!validarId(idBuscado))
            printf("ERROR: Formato de ID incorrecto.\n");
    } while (!validarId(idBuscado));

    temp = fopen("ESTUDIANTE_CRUD/temp.txt", "w");
    if (temp == NULL)
    {
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        fclose(archivo);
        return;
    }

    while (fscanf(archivo, "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]\n",
                  e.id,
                  e.apellidos,
                  e.nombres,
                  e.correo,
                  &e.notaP1,
                  &e.notaP2,
                  &e.notaP3,
                  &e.promedio,
                  e.estado) == 9)
    {
        if (strcmp(e.id, idBuscado) == 0)
        {
            encontrado = 1;
            printf("\nEstudiante encontrado:\n");
            printf("ID        : %s\n", e.id);
            printf("Nombre    : %s %s\n", e.apellidos, e.nombres);
            printf("Correo    : %s\n", e.correo);
            printf("Promedio  : %.2f (%s)\n", e.promedio, e.estado);

            printf("\nEsta seguro de eliminar este registro? (S/N): ");
            scanf("%c", &confirmar);
            limpiarBuffer();

            if (confirmar == 'S' || confirmar == 's')
            {
                eliminado = 1;
                // No se escribe en temp, por lo que queda eliminado
                continue;
            }
            else
            {
                printf("Eliminacion cancelada.\n");
            }
        }

        fprintf(temp, "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                e.id, e.apellidos, e.nombres, e.correo,
                e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
    }

    fclose(archivo);
    fclose(temp);

    if (encontrado && eliminado)
    {
        remove(ARCHIVO);
        rename("ESTUDIANTE_CRUD/temp.txt", ARCHIVO);
        printf("\nEstudiante eliminado correctamente.\n");
    }
    else
    {
        remove("ESTUDIANTE_CRUD/temp.txt");
        if (!encontrado)
            printf("\nNo se encontro ningun estudiante con el ID %s.\n", idBuscado);
    }
}

void editarEstudiante(void)
{
    FILE *archivo, *temp;
    Estudiante e;
    char idBuscado[10];
    int encontrado = 0;
    int opcEditar = 0;

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL)
    {
        printf("\nNo hay estudiantes registrados o no se pudo abrir el archivo.\n");
        return;
    }

    printf("\n========================================\n");
    printf("         EDITAR ESTUDIANTE ESPE\n");
    printf("========================================\n");

    do
    {
        printf("Ingrese el ID del estudiante a editar (Ej. L00007077): ");
        scanf("%9s", idBuscado);
        limpiarBuffer();

        if (!validarId(idBuscado))
            printf("ERROR: Formato de ID incorrecto.\n");
    } while (!validarId(idBuscado));

    temp = fopen("ESTUDIANTE_CRUD/temp.txt", "w");
    if (temp == NULL)
    {
        printf("ERROR: No se pudo crear el archivo temporal.\n");
        fclose(archivo);
        return;
    }

    while (fscanf(archivo, "%9[^|]|%49[^|]|%49[^|]|%79[^|]|%f|%f|%f|%f|%14[^\n]\n",
                  e.id,
                  e.apellidos,
                  e.nombres,
                  e.correo,
                  &e.notaP1,
                  &e.notaP2,
                  &e.notaP3,
                  &e.promedio,
                  e.estado) == 9)
    {
        if (strcmp(e.id, idBuscado) == 0)
        {
            encontrado = 1;
            printf("\nEstudiante encontrado:\n");
            printf("ID        : %s\n", e.id);
            printf("Nombre    : %s %s\n", e.apellidos, e.nombres);
            printf("Correo    : %s\n", e.correo);
            printf("Notas     : P1: %.2f | P2: %.2f | P3: %.2f\n", e.notaP1, e.notaP2, e.notaP3);
            printf("Promedio  : %.2f (%s)\n", e.promedio, e.estado);

            printf("\nQue desea editar?\n");
            printf("1. Apellidos y Nombres\n");
            printf("2. Correo institucional\n");
            printf("3. Notas (P1, P2, P3)\n");
            printf("4. Todo el registro (excepto ID)\n");
            printf("5. Cancelar\n");
            printf("Elija una opcion (1-5): ");
            scanf("%d", &opcEditar);
            limpiarBuffer();

            if (opcEditar == 1 || opcEditar == 4)
            {
                printf("Nuevos apellidos: ");
                fgets(e.apellidos, sizeof(e.apellidos), stdin);
                e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

                printf("Nuevos nombres: ");
                fgets(e.nombres, sizeof(e.nombres), stdin);
                e.nombres[strcspn(e.nombres, "\n")] = '\0';
            }

            if (opcEditar == 2 || opcEditar == 4)
            {
                do
                {
                    printf("Nuevo correo institucional: ");
                    fgets(e.correo, sizeof(e.correo), stdin);
                    e.correo[strcspn(e.correo, "\n")] = '\0';

                    if (!validarCorreo(e.correo))
                        printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
                } while (!validarCorreo(e.correo));
            }

            if (opcEditar == 3 || opcEditar == 4)
            {
                e.notaP1 = ingresarNota("Nueva nota P1: ");
                e.notaP2 = ingresarNota("Nueva nota P2: ");
                e.notaP3 = ingresarNota("Nueva nota P3: ");
                calcularPromedio(&e);
            }

            if (opcEditar == 5)
                printf("Edicion cancelada.\n");
            else if (opcEditar < 1 || opcEditar > 5)
                printf("Opcion no valida. No se realizaron cambios.\n");
        }

        fprintf(temp, "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                e.id, e.apellidos, e.nombres, e.correo,
                e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);
    }

    fclose(archivo);
    fclose(temp);

    if (encontrado)
    {
        remove(ARCHIVO);
        rename("ESTUDIANTE_CRUD/temp.txt", ARCHIVO);
        if (opcEditar >= 1 && opcEditar <= 4)
            printf("\nRegistro actualizado correctamente.\n");
    }
    else
    {
        remove("ESTUDIANTE_CRUD/temp.txt");
        printf("\nNo se encontro ningun estudiante con el ID %s.\n", idBuscado);
    }
}


void menu(void)
{
    int opc;
    Estudiante e;
    do{
        printf("Menu: \n");
        printf("1. Registrar estudiante: \n");
        printf("2. Lista de estudiantes registrados: \n");
        printf("3. Editar estudiante: \n");
        printf("4. Eliminar estudiante: \n");
        printf("5. Salir: \n");

        printf("Ingresar una opcion (1-5): ");
        scanf("%d", &opc);
        limpiarBuffer();

        switch(opc)
        {
        case 1:
            registrarEstudiante();
            break;
        case 2:
            ListarEstudiantes(&e);
            break;
        case 3:
            editarEstudiante();
            break;
        case 4:
            eliminarEstudiante();
            break;
        case 5:
            printf("Saliendo...");
            break;
        default:
            printf("\Error de formato");
        }

    }while(opc!=4);

}
int main()
{
    char continuar;

    crearCarpeta();

    do{
        menu(); //llama la funcion registrarEstudiante()

        printf("\nDesea registrar otro estudiante? (S/N): ");
        scanf("%c", &continuar);
        limpiarBuffer();
    }while(continuar=='S' || continuar=='s');

    printf("\nFin del programa.\n");
    return 0;


}
