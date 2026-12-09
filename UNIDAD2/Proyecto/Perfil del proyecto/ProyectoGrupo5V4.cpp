#include <stdio.h>
#include <stdlib.h>
#include <string.h> //para strcpy (copiar la placa al mantenimiento)
#define RUTA "E:\\usuario2\\Documentos\\MantenimientoVehicular\\autos.txt" //Hay de hacer que se cree la carpeta
#define RUTA_MANT "E:\\usuario2\\Documentos\\MantenimientoVehicular\\mantenimientos.txt"
#define RUTA_REV "E:\\usuario2\\Documentos\\MantenimientoVehicular\\revisiones.txt"

//REQ 1: esta es la estructura de los autos que se van registrando
struct Auto
{
    char placa[10];
    char marca[20];
    char modelo[20];
    int anio;
    float km;
};

//REQ 4: ficha de un mantenimiento, la cual se une al auto por la placa
struct Mantenimiento
{
    char placa[10];
    int dia;
    int mes;
    int anio;
    char tipo[20]; // ej: Aceite, Frenos
    float costo;
};

// REQ 5: ficha de la proxima revision, se une al auto por la placa
struct Revision
{
    char placa[10];
    int dia;
    int mes;
    int anio;
};

int placaValida(char p[])//lo que hace es verificar si la placa esta escrito en mayusculas y con numeros
{
    int i = 0;
    while (p[i] != '\0')
    {
        if ((p[i] < 'A' || p[i] > 'Z') && (p[i] < '0' || p[i] > '9'))
        {
            return 0;
        }
        i++;
    }
    return 1;
}

int iguales(char a[], char b[])//valida si la placa ingresada ya ha sido regristrada
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
        {
            return 0;
        }
        i++;
    }
    if (a[i] == b[i])
    {
        return 1;
    }
    return 0;
}

int placaRepetida(struct Auto autos[], int n, char p[])
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (iguales(autos[i].placa, p))
        {
            return 1; // uno si la placa es repetida
        }
    }
    return 0; // cero si no lo es.
}


// REQ 3 y 4: devuelve la posicion del auto con esa placa, o -1 si no existe
int buscarPlaca(struct Auto autos[], int n, char p[])
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (iguales(autos[i].placa, p))
        {
            return i;
        }
    }
    return -1;
}

void guardar(struct Auto autos[], int n)
{
    FILE *archivo;
    int i;

    archivo = fopen(RUTA, "w"); //abre el archivo a partir de la ruta y si no esta lo crea 'w'
    if (archivo == NULL)
    {
        printf("No se pudo guardar el archivo\n");
        return;
    }
    fprintf(archivo, "%d\n", n);
    for (i = 0; i < n; i++)
    {
        fprintf(archivo, "%s %s %s %d %.2f\n", autos[i].placa, autos[i].marca, autos[i].modelo, autos[i].anio, autos[i].km);
    }
    fclose(archivo);
}

int cargar(struct Auto autos[])
{
    FILE *archivo;
    int i, n = 0;

    archivo = fopen(RUTA, "r");
    if (archivo == NULL)
    {
        return 0;
    }
    fscanf(archivo, "%d", &n);
    for (i = 0; i < n; i++)
    {
        fscanf(archivo, "%s %s %s %d %f", autos[i].placa, autos[i].marca, autos[i].modelo, &autos[i].anio, &autos[i].km);
    }
    fclose(archivo);
    return n;
}

// REQ 4: escribe todos los mantenimientos en mantenimientos.txt
void guardarMant(struct Mantenimiento mants[], int nm)
{
    FILE *archivo;
    int i;

    archivo = fopen(RUTA_MANT, "w");
    if (archivo == NULL)
    {
        printf("No se pudo guardar el archivo\n");
        return;
    }
    fprintf(archivo, "%d\n", nm);   // primero la cantidad
    for (i = 0; i < nm; i++)        // luego una linea por mantenimiento
    {
        fprintf(archivo, "%s %d %d %d %s %.2f\n", mants[i].placa, mants[i].dia, mants[i].mes, mants[i].anio, mants[i].tipo, mants[i].costo);
    }
    fclose(archivo);
}

// REQ 4: lee mantenimientos.txt y llena el vector; devuelve cuantos leyo
int cargarMant(struct Mantenimiento mants[])
{
    FILE *archivo;
    int i, nm = 0;

    archivo = fopen(RUTA_MANT, "r");
    if (archivo == NULL)
    {
        return 0;   // primera vez: no hay archivo, sistema vacio
    }
    fscanf(archivo, "%d", &nm);
    for (i = 0; i < nm; i++)
    {
        fscanf(archivo, "%s %d %d %d %s %f", mants[i].placa, &mants[i].dia, &mants[i].mes, &mants[i].anio, mants[i].tipo, &mants[i].costo);
    }
    fclose(archivo);
    return nm;
}

// REQ 5: devuelve la posicion de la revision de esa placa, o -1 si no tiene
int buscarRev(struct Revision revs[], int nr, char p[])
{
    int i;
    for (i = 0; i < nr; i++)
    {
        if (iguales(revs[i].placa, p))
        {
            return i;
        }
    }
    return -1;
}

// REQ 5: escribe todas las revisiones en revisiones.txt
void guardarRev(struct Revision revs[], int nr)
{
    FILE *archivo;
    int i;

    archivo = fopen(RUTA_REV, "w");
    if (archivo == NULL)
    {
        printf("No se pudo guardar el archivo\n");
        return;
    }
    fprintf(archivo, "%d\n", nr);
    for (i = 0; i < nr; i++)
    {
        fprintf(archivo, "%s %d %d %d\n", revs[i].placa, revs[i].dia, revs[i].mes, revs[i].anio);
    }
    fclose(archivo);
}

// REQ 5: lee revisiones.txt y llena el vector; devuelve cuantas leyo
int cargarRev(struct Revision revs[])
{
    FILE *archivo;
    int i, nr = 0;

    archivo = fopen(RUTA_REV, "r");
    if (archivo == NULL)
    {
        return 0;
    }
    fscanf(archivo, "%d", &nr);
    for (i = 0; i < nr; i++)
    {
        fscanf(archivo, "%s %d %d %d", revs[i].placa, &revs[i].dia, &revs[i].mes, &revs[i].anio);
    }
    fclose(archivo);
    return nr;
}

int main()
{
    struct Auto autos[50]; //es como un cajon con 50 fichas vacias
    struct Mantenimiento mants[200]; //REQ 4: cajon de 200 mantenimientos
    struct Revision revs[50];  // REQ 5: una revision por auto como maximo
    int n, op, nm, pos, campo, nr, posR, i, cont, tipoGasto;
    float total;
    char placaBuscada[10]; // placa que escribe el usuario para buscar

    n = cargar(autos); // REQ 1: devuelve cuantos autos estan registrados y ese numero queda en n
    nm = cargarMant(mants); // REQ 4: recupera los mantenimientos guardados
    nr = cargarRev(revs); // REQ 5: recupera las revisiones guardadas

    do
    {
        printf("\n------SISTEMA DE MANTENIMIENTO VEHICULAR------\n\n");
        printf("1. Registrar automoviles (ingresa placa, marca, modelo, anio y km) \n");
        printf("2. Consultar automoviles (muestra los autos registrados) \n");
        printf("3. Modificar datos de un automovil (cambia los datos de una placa) \n");
        printf("4. Registrar mantenimientos y reparaciones (anota fecha, tipo y costo) \n");
        printf("5. Planificar revisiones (define la fecha de la proxima revision) \n");
        printf("6. Consultar historial de mantenimientos y revisiones (servicios hechos a una placa\n");
        printf("7. Controlar gastos (suma los costos de los servicios) \n");
        printf("8. Salir (termina el programa) \n");
        printf("\nElija una opcion: ");
        scanf("%d", &op);

        switch (op)
        {
        case 1:
            if (n == 50)
            {
                printf("\nNo se pueden registrar mas automoviles\n");
            }
            else
            {
                printf("\n--- REGISTRO DE AUTOMOVIL ---\n");

                printf("Ingrese la placa: ");
                scanf("%s", autos[n].placa);
                while (placaValida(autos[n].placa) == 0 || placaRepetida(autos, n, autos[n].placa) == 1)
                {
                    if (placaValida(autos[n].placa) == 0)
                    {
                        printf("La placa solo puede tener letras mayusculas y numeros. Ingrese otra: ");
                    }
                    else
                    {
                        printf("Esa placa ya esta registrada, ingrese otra: ");
                    }
                    scanf("%s", autos[n].placa);
                }

                printf("Ingrese la marca: ");
                scanf("%s", autos[n].marca);

                printf("Ingrese el modelo: ");
                scanf("%s", autos[n].modelo);

                printf("Ingrese el anio: ");
                scanf("%d", &autos[n].anio);
                while (autos[n].anio < 1950 || autos[n].anio > 2026)
                {
                    printf("Anio no valido, ingreselo de nuevo: ");
                    scanf("%d", &autos[n].anio);
                }

                printf("Ingrese el kilometraje: ");
                scanf("%f", &autos[n].km);
                while (autos[n].km < 0)
                {
                    printf("Kilometraje no valido, ingreselo de nuevo: ");
                    scanf("%f", &autos[n].km);
                }

                n++;
                guardar(autos, n);
                printf("\nAutomovil registrado correctamente\n");
            }
            break;
        case 2:
            printf("\n--- AUTOMOVILES REGISTRADOS ---\n\n");
            if (n == 0)
            {
                printf("No hay automoviles registrados\n");
            }
            else
            {
                int i;
                for (i = 0; i < n; i++)
                {
                    printf("Auto %d\n", i + 1);
                    printf("Placa: %s\n", autos[i].placa);
                    printf("Marca: %s\n", autos[i].marca);
                    printf("Modelo: %s\n", autos[i].modelo);
                    printf("Anio: %d\n", autos[i].anio);
                    printf("Kilometraje: %.2f\n\n", autos[i].km);
                }
            }
            break;
        case 3:
            printf("\n--- MODIFICAR AUTOMOVIL ---\n");
            if (n == 0)
            {
                printf("No hay automoviles registrados\n");
            }
            else
            {
                printf("Ingrese la placa del automovil a modificar: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);

                if (pos == -1)
                {
                    printf("\nNo existe un automovil con esa placa\n");
                }
                else
                {
                    printf("\nDatos actuales:\n");
                    printf("Marca: %s\n", autos[pos].marca);
                    printf("Modelo: %s\n", autos[pos].modelo);
                    printf("Anio: %d\n", autos[pos].anio);
                    printf("Kilometraje: %.2f\n\n", autos[pos].km);

                    printf("Que desea modificar?\n");
                    printf("1. Marca\n");
                    printf("2. Modelo\n");
                    printf("3. Anio\n");
                    printf("4. Kilometraje\n");
                    printf("5. Cancelar\n");
                    printf("Elija una opcion: ");
                    scanf("%d", &campo);

                    switch (campo)
                    {
                    case 1:
                        printf("Ingrese la nueva marca: ");
                        scanf("%s", autos[pos].marca);
                        break;
                    case 2:
                        printf("Ingrese el nuevo modelo: ");
                        scanf("%s", autos[pos].modelo);
                        break;
                    case 3:
                        printf("Ingrese el nuevo anio: ");
                        scanf("%d", &autos[pos].anio);
                        while (autos[pos].anio < 1950 || autos[pos].anio > 2026)
                        {
                            printf("Anio no valido, ingreselo de nuevo: ");
                            scanf("%d", &autos[pos].anio);
                        }
                        break;
                    case 4:
                        printf("Ingrese el nuevo kilometraje: ");
                        scanf("%f", &autos[pos].km);
                        while (autos[pos].km < 0)
                        {
                            printf("Kilometraje no valido, ingreselo de nuevo: ");
                            scanf("%f", &autos[pos].km);
                        }
                        break;
                    case 5:
                        printf("\nNo se hicieron cambios\n");
                        break;
                    default:
                        printf("\nOpcion no valida\n");
                    }

                    if (campo >= 1 && campo <= 4)
                    {
                        guardar(autos, n);
                        printf("\nDato modificado correctamente\n");
                    }
                }
            }
            break;
        case 4:
            //Registrar mantenimientos y reparaciones
            printf("\n--- REGISTRO DE MANTENIMIENTO ---\n");
            if (n == 0)   // no se puede registrar si no hay autos
            {
                printf("Primero debe registrar un automovil\n");
            }
            else if (nm == 200)   // vector lleno
            {
                printf("No se pueden registrar mas mantenimientos\n");
            }
            else
            {
                printf("Ingrese la placa del automovil: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);   // el auto debe existir

                if (pos == -1)
                {
                    printf("\nNo existe un automovil con esa placa\n");
                }
                else
                {
                    printf("Automovil: %s %s\n\n", autos[pos].marca, autos[pos].modelo);
                    strcpy(mants[nm].placa, placaBuscada);   // une el mantenimiento al auto

                    printf("Ingrese el dia: ");
                    scanf("%d", &mants[nm].dia);
                    while (mants[nm].dia < 1 || mants[nm].dia > 31)   // valida dia
                    {
                        printf("Dia no valido, ingreselo de nuevo: ");
                        scanf("%d", &mants[nm].dia);
                    }

                    printf("Ingrese el mes: ");
                    scanf("%d", &mants[nm].mes);
                    while (mants[nm].mes < 1 || mants[nm].mes > 12)   // valida mes
                    {
                        printf("Mes no valido, ingreselo de nuevo: ");
                        scanf("%d", &mants[nm].mes);
                    }

                    printf("Ingrese el anio: ");
                    scanf("%d", &mants[nm].anio);
                    while (mants[nm].anio < 1950 || mants[nm].anio > 2026)   // valida anio
                    {
                        printf("Anio no valido, ingreselo de nuevo: ");
                        scanf("%d", &mants[nm].anio);
                    }

                    printf("Ingrese el tipo (una palabra, ej: Aceite, Frenos): ");
                    scanf("%s", mants[nm].tipo);

                    printf("Ingrese el costo: ");
                    scanf("%f", &mants[nm].costo);
                    while (mants[nm].costo < 0)   // el costo no puede ser negativo
                    {
                        printf("Costo no valido, ingreselo de nuevo: ");
                        scanf("%f", &mants[nm].costo);
                    }

                    nm++;                        // ocupa la posicion
                    guardarMant(mants, nm);      // lo pasa al archivo
                    printf("\nMantenimiento registrado correctamente\n");
                }
            }
            break;
        case 5:
            //Planificar revisiones
            printf("\n--- PLANIFICAR REVISION ---\n");
            if (n == 0)
            {
                printf("Primero debe registrar un automovil\n");
            }
            else
            {
                printf("Ingrese la placa del automovil: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);   // el auto debe existir

                if (pos == -1)
                {
                    printf("\nNo existe un automovil con esa placa\n");
                }
                else
                {
                    printf("Automovil: %s %s\n\n", autos[pos].marca, autos[pos].modelo);
                    posR = buscarRev(revs, nr, placaBuscada);

                    if (posR != -1)   // ya tenia una revision: se reemplaza
                    {
                        printf("Revision actual: %d/%d/%d (se reemplazara)\n\n", revs[posR].dia, revs[posR].mes, revs[posR].anio);
                    }
                    else              // no tenia: se agrega al final
                    {
                        posR = nr;
                        strcpy(revs[posR].placa, placaBuscada);
                        nr++;
                    }

                    printf("Ingrese el dia de la proxima revision: ");
                    scanf("%d", &revs[posR].dia);
                    while (revs[posR].dia < 1 || revs[posR].dia > 31)
                    {
                        printf("Dia no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[posR].dia);
                    }

                    printf("Ingrese el mes: ");
                    scanf("%d", &revs[posR].mes);
                    while (revs[posR].mes < 1 || revs[posR].mes > 12)
                    {
                        printf("Mes no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[posR].mes);
                    }

                    printf("Ingrese el anio: ");
                    scanf("%d", &revs[posR].anio);
                    while (revs[posR].anio < 2026 || revs[posR].anio > 2100)   // no puede ser un anio pasado
                    {
                        printf("Anio no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[posR].anio);
                    }

                    guardarRev(revs, nr);   // lo pasa al archivo
                    printf("\nRevision planificada para el %d/%d/%d\n", revs[posR].dia, revs[posR].mes, revs[posR].anio);
                }
            }
            break;
        case 6:
            //Consultar historial de mantenimientos
            printf("\n--- HISTORIAL DE MANTENIMIENTOS ---\n");
            if (n == 0)
            {
                printf("No hay automoviles registrados\n");
            }
            else
            {
                printf("Ingrese la placa del automovil: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);   // el auto debe existir

                if (pos == -1)
                {
                    printf("\nNo existe un automovil con esa placa\n");
                }
                else
                {
                    printf("\nAutomovil: %s %s (%s)\n\n", autos[pos].marca, autos[pos].modelo, autos[pos].placa);
                    cont = 0;
                    total = 0;

                    for (i = 0; i < nm; i++)
                    {
                        if (iguales(mants[i].placa, placaBuscada))   // solo los de esa placa
                        {
                            cont++;
                            printf("%d. %02d/%02d/%d  %-12s  $%.2f\n", cont, mants[i].dia, mants[i].mes, mants[i].anio, mants[i].tipo, mants[i].costo);
                            total = total + mants[i].costo;
                        }
                    }

                    if (cont == 0)
                    {
                        printf("Este automovil no tiene mantenimientos registrados\n");
                    }
                    else
                    {
                        printf("\nTotal de servicios: %d\n", cont);
                        printf("Total gastado: $%.2f\n", total);
                    }

                    posR = buscarRev(revs, nr, placaBuscada);   // REQ 5: proxima revision
                    if (posR == -1)
                    {
                        printf("Proxima revision: no planificada\n");
                    }
                    else
                    {
                        printf("Proxima revision: %02d/%02d/%d\n", revs[posR].dia, revs[posR].mes, revs[posR].anio);
                    }
                }
            }
            break;
        case 7:
            printf("\n--- CONTROL DE GASTOS ---\n");
            if (nm == 0)
            {
                printf("No hay mantenimientos registrados\n");
            }
            else
            {
                printf("1. Gasto de un automovil\n");
                printf("2. Gasto general (todos los automoviles)\n");
                printf("Elija una opcion: ");
                scanf("%d", &tipoGasto);

                total = 0;
                cont = 0;

                if (tipoGasto == 1)
                {
                    printf("Ingrese la placa del automovil: ");
                    scanf("%s", placaBuscada);
                    pos = buscarPlaca(autos, n, placaBuscada);   // el auto debe existir

                    if (pos == -1)
                    {
                        printf("\nNo existe un automovil con esa placa\n");
                    }
                    else
                    {
                        for (i = 0; i < nm; i++)
                        {
                            if (iguales(mants[i].placa, placaBuscada))   // solo los de esa placa
                            {
                                total = total + mants[i].costo;
                                cont++;
                            }
                        }
                        printf("\nAutomovil: %s %s (%s)\n", autos[pos].marca, autos[pos].modelo, autos[pos].placa);
                        printf("Servicios realizados: %d\n", cont);
                        printf("Total gastado: $%.2f\n", total);
                    }
                }
                else if (tipoGasto == 2)
                {
                    for (i = 0; i < nm; i++)   // suma todos los mantenimientos
                    {
                        total = total + mants[i].costo;
                    }
                    printf("\nServicios realizados: %d\n", nm);
                    printf("Total gastado: $%.2f\n", total);
                    printf("Promedio por servicio: $%.2f\n", total / nm);
                }
                else
                {
                    printf("\nOpcion no valida\n");
                }
            }
            break;
        case 8:
            printf("\nPrograma finalizado\n");
            break;
        default:
            printf("\nOpcion no valida\n");
        }

        if (op != 8)
        {
            char respuesta;
            printf("\nDesea limpiar la pantalla? (s/n): ");
            scanf(" %c", &respuesta);
            if (respuesta == 's' || respuesta == 'S')
            {
                system("cls");
            }
        }

    }
    while (op != 8);

    return 0;
}
