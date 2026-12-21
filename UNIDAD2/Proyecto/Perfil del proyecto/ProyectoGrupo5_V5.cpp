#include <stdio.h>
#include <stdlib.h>
#include <direct.h> //este es para utilizar _mkdir para crear una carpeta
#include <string.h> //para strcpy (copiar la placa al mantenimiento)
#define RUTA "MantenimientoVehicular" //carpeta que se crea
#define ARCHIVO_RUTA "MantenimientoVehicular\\autos.txt" //archivo para los vehiculos
#define RUTA_MANT "MantenimientoVehicular\\mantenimientos.txt" //archivo para los mantenimientos
#define RUTA_REV "MantenimientoVehicular\\revisiones.txt"m // archivo de registro de revisiones

//REQ 1: esta es la estructura de los autos que se van registrando
struct Auto
{
    char placa[10];
    char tipo[20]; //modificación agregada
    char marca[20];
    char modelo[20];
    int anio;
    char color[20]; // modificación añadida
    float km;  
};

//REQ 4: ficha de un mantenimiento, la cual se une al auto por la placa
struct Mantenimiento
{
    char placa[10];
    int dia;
    int mes;
    int anio;
    char categoria[25];
    char tipo[20]; // ej: Aceite, Rotulas
    char clase[15]; // Preventivo o Correctivo
    char responsable[30];
    float costo;
};

// REQ 5: ficha de la proxima revision, se une al auto por la placa
struct Revision
{
    char placa[10];
    char tipo[20];
    float km;
    int dia;
    int mes;
    int anio;
};

void crearCarpeta(void)
{
    _mkdir(RUTA); //crea un directorio o carpeta
}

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

    archivo = fopen(ARCHIVO_RUTA, "w"); //abre el archivo a partir de la ruta y si no esta lo crea 'w'
    if (archivo == NULL)
    {
        printf("No se pudo guardar el archivo\n");
        return;
    }
    fprintf(archivo, "%d\n", n);
    for (i = 0; i < n; i++)
    {
        fprintf(archivo, "%s %s %s %s %d %s %.2f\n", autos[i].placa, autos[i].tipo, autos[i].marca, autos[i].modelo, autos[i].anio, autos[i].color, autos[i].km);
    }
    fclose(archivo);
}

int cargar(struct Auto autos[])
{
    FILE *archivo;
    int i, n = 0;

    archivo = fopen(ARCHIVO_RUTA, "r");
    if (archivo == NULL)
    {
        return 0;
    }
    fscanf(archivo, "%d", &n);
    for (i = 0; i < n; i++)
    {
        fscanf(archivo, "%s %s %s %s %d %s %f", autos[i].placa, autos[i].tipo, autos[i].marca, autos[i].modelo, &autos[i].anio, autos[i].color, &autos[i].km);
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
        fprintf(archivo, "%s %d %d %d %s %s %s %s %.2f\n", mants[i].placa, mants[i].dia, mants[i].mes, mants[i].anio, mants[i].categoria, mants[i].tipo, mants[i].clase, mants[i].responsable, mants[i].costo);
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
        fscanf(archivo, "%s %d %d %d %s %s %s %s %f", mants[i].placa, &mants[i].dia, &mants[i].mes, &mants[i].anio, mants[i].categoria, mants[i].tipo, mants[i].clase, mants[i].responsable, &mants[i].costo);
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
    fprintf(archivo, "%d\n", nr); //primero la cantidad
    for (i = 0; i < nr; i++)      //luego una linea por revision
    {
        fprintf(archivo, "%s %s %.0f %d %d %d\n", revs[i].placa, revs[i].tipo, revs[i].km, revs[i].dia, revs[i].mes, revs[i].anio);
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
        fscanf(archivo, "%s %s %f %d %d %d", revs[i].placa, revs[i].tipo, &revs[i].km, &revs[i].dia, &revs[i].mes, &revs[i].anio);
    }
    fclose(archivo);
    return nr;
}

int main()
{
    struct Auto autos[50]; //es como un cajon con 50 fichas vacias
    struct Mantenimiento mants[200]; //REQ 4: cajon de 200 mantenimientos
    struct Revision revs[200];  // REQ 5: una revision por auto como maximo
    int n, op, nm, pos, campo, nr, posR, i, cont, opTipo, opCat, opSub, opClase, opRev, faltan, kmInt;
    float total;
    char placaBuscada[10]; // placa que escribe el usuario para buscar

    // tabla del manual: que se revisa y cada cuantos km
    char nombres[6][20] = {"Aceite", "Filtro_aire", "Refrigerante", "Pastillas", "Inyectores", "Banda_distrib"};
    int intervalos[6] = {5000, 15000, 40000, 30000, 50000, 60000};

    n = cargar(autos); // REQ 1: devuelve cuantos autos estan registrados y ese numero queda en n
    nm = cargarMant(mants); // REQ 4: recupera los mantenimientos guardados
    nr = cargarRev(revs); // REQ 5: recupera las revisiones guardadas

    do
    {
        printf("\n------SISTEMA DE MANTENIMIENTO VEHICULAR------\n\n");
        printf("1. Registrar vehiculo (ingresa placa, tipo, marca, modelo, anio, color y km) \n");
        printf("2. Consultar vehiculo (muestra los vehiculos registrados) \n");
        printf("3. Modificar datos del vehiculo (cambia los datos de una placa) \n");
        printf("4. Registrar mantenimientos y reparaciones (anota fecha, tipo y costo) \n");
        printf("5. Planificar revisiones (define la fecha de la proxima revision) \n");
        printf("6. Consultar historial de mantenimientos y revisiones (servicios hechos a una placa\n");
        printf("7. Controlar gastos (suma los costos de los servicios) \n");
        printf("8. Salir (termina el programa) \n");
        printf("\nElija una opcion: ");
        scanf("%d", &op);

        crearCarpeta();

        switch (op)
        {
        case 1:
            if (n == 50)
            {
                printf("\nNo se pueden registrar mas vehiculos\n");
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

                printf("Tipo de vehiculo:\n");
                printf("1. Auto\n");
                printf("2. SUV\n");
                printf("3. Camioneta\n");
                printf("4. Furgoneta\n");
                printf("5. Moto\n");
                printf("6. Camion\n");
                printf("Elija una opcion: ");
                scanf("%d", &opTipo);
                while (opTipo < 1 || opTipo > 6)
                {
                    printf("Opcion no valida, elija de nuevo: ");
                    scanf("%d", &opTipo);
                }

                switch (opTipo)
                {
                case 1:
                    strcpy(autos[n].tipo, "Auto");
                    break;
                case 2:
                    strcpy(autos[n].tipo, "SUV");
                    break;
                case 3:
                    strcpy(autos[n].tipo, "Camioneta");
                    break;
                case 4:
                    strcpy(autos[n].tipo, "Furgoneta");
                    break;
                case 5:
                    strcpy(autos[n].tipo, "Moto");
                    break;
                case 6:
                    strcpy(autos[n].tipo, "Camion");
                    break;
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

                printf("Ingrese el color: ");
                scanf("%s", autos[n].color);

                printf("Ingrese el kilometraje: ");
                scanf("%f", &autos[n].km);
                while (autos[n].km < 0)
                {
                    printf("Kilometraje no valido, ingreselo de nuevo: ");
                    scanf("%f", &autos[n].km);
                }

                n++;
                guardar(autos, n);
                printf("\nVehiculo registrado correctamente\n");
            }
            break;
        case 2:
            printf("\n--- AUTOMOVILES REGISTRADOS ---\n\n");
            if (n == 0)
            {
                printf("No hay vehiculos registrados\n");
            }
            else
            {
                int i;
                for (i = 0; i < n; i++)
                {
                    printf("Vehiculo %d\n", i + 1);
                    printf("Placa: %s\n", autos[i].placa);
                    printf("Tipo: %s\n", autos[i].tipo);
                    printf("Marca: %s\n", autos[i].marca);
                    printf("Modelo: %s\n", autos[i].modelo);
                    printf("Anio: %d\n", autos[i].anio);
                    printf("Color: %s\n", autos[i].color);
                    printf("Kilometraje: %.2f\n\n", autos[i].km);
                }
            }
            break;
        case 3:
            printf("\n--- MODIFICAR AUTOMOVIL ---\n");
            if (n == 0)
            {
                printf("No hay vehiculos registrados\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo a modificar: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    printf("\nDatos actuales:\n");
                    printf("Tipo: %s\n", autos[pos].tipo);
                    printf("Marca: %s\n", autos[pos].marca);
                    printf("Modelo: %s\n", autos[pos].modelo);
                    printf("Anio: %d\n", autos[pos].anio);
                    printf("Color: %s\n", autos[pos].color);
                    printf("Kilometraje: %.2f\n\n", autos[pos].km);

                    printf("Que desea modificar?\n");
                    printf("1. Tipo\n");
                    printf("2. Marca\n");
                    printf("3. Modelo\n");
                    printf("4. Anio\n");
                    printf("5. Color\n");
                    printf("6. Kilometraje\n");
                    printf("7. Cancelar\n");
                    printf("Elija una opcion: ");
                    scanf("%d", &campo);

                    switch (campo)
                    {
                    case 1:
                        printf("1. Auto\n");
                        printf("2. SUV\n");
                        printf("3. Camioneta\n");
                        printf("4. Furgoneta\n");
                        printf("5. Moto\n");
                        printf("6. Camion\n");
                        printf("Ingrese el nuevo tipo: ");
                        scanf("%d", &opTipo);
                        while (opTipo < 1 || opTipo > 6)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opTipo);
                        }
                        switch (opTipo)
                        {
                        case 1:
                            strcpy(autos[pos].tipo, "Auto");
                            break;
                        case 2:
                            strcpy(autos[pos].tipo, "SUV");
                            break;
                        case 3:
                            strcpy(autos[pos].tipo, "Camioneta");
                            break;
                        case 4:
                            strcpy(autos[pos].tipo, "Furgoneta");
                            break;
                        case 5:
                            strcpy(autos[pos].tipo, "Moto");
                            break;
                        case 6:
                            strcpy(autos[pos].tipo, "Camion");
                            break;
                        }
                        break;
                    case 2:
                        printf("Ingrese la nueva marca: ");
                        scanf("%s", autos[pos].marca);
                        break;
                    case 3:
                        printf("Ingrese el nuevo modelo: ");
                        scanf("%s", autos[pos].modelo);
                        break;
                    case 4:
                        printf("Ingrese el nuevo anio: ");
                        scanf("%d", &autos[pos].anio);
                        while (autos[pos].anio < 1950 || autos[pos].anio > 2026)
                        {
                            printf("Anio no valido, ingreselo de nuevo: ");
                            scanf("%d", &autos[pos].anio);
                        }
                        break;
                    case 5:
                        printf("Ingrese el nuevo color: ");
                        scanf("%s", autos[pos].color);
                        break;
                    case 6:
                        printf("Ingrese el nuevo kilometraje: ");
                        scanf("%f", &autos[pos].km);
                        while (autos[pos].km < 0)
                        {
                            printf("Kilometraje no valido, ingreselo de nuevo: ");
                            scanf("%f", &autos[pos].km);
                        }
                        break;
                    case 7:
                        printf("\nNo se hicieron cambios\n");
                        break;
                    default:
                        printf("\nOpcion no valida\n");
                    }

                    if (campo >= 1 && campo <= 6)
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
                printf("Primero debe registrar un vehiculo\n");
            }
            else if (nm == 200)   // vector lleno
            {
                printf("No se pueden registrar mas vehiculos\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);   // el auto debe existir

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    printf("Vehiculo: %s %s\n\n", autos[pos].marca, autos[pos].modelo);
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

                    printf("\nCategoria del mantenimiento:\n");
                    printf("1. Fluidos y lubricantes\n");
                    printf("2. Frenos y neumatica\n");
                    printf("3. Suspension\n");
                    printf("4. Electronica y cableado electrico\n");
                    printf("5. Cambio de piezas\n");
                    printf("Elija una opcion: ");
                    scanf("%d", &opCat);

                    while (opCat < 1 || opCat > 5)
                    {
                        printf("Opcion no valida, elija de nuevo: ");
                        scanf("%d", &opCat);
                    }

                    switch (opCat)
                    {
                    case 1:
                        strcpy(mants[nm].categoria, "Fluidos");
                        printf("1. Aceite\n");
                        printf("2. Refrigerante\n");
                        printf("Elija una opcion: ");
                        scanf("%d", &opSub);

                        while (opSub < 1 || opSub > 2)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opSub);
                        }
                        if (opSub == 1)
                        {
                            strcpy(mants[nm].tipo, "Aceite");
                        }
                        else
                        {
                            strcpy(mants[nm].tipo, "Refrigerante");
                        }
                        break;
                    case 2:
                        strcpy(mants[nm].categoria, "Frenos_Neumatica");
                        printf("1. Llantas\n");
                        printf("2. Pastillas\n");
                        printf("Elija una opcion: ");
                        scanf("%d", &opSub);

                        while (opSub < 1 || opSub > 2)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opSub);
                        }
                        if (opSub == 1)
                        {
                            strcpy(mants[nm].tipo, "Llantas");
                        }
                        else
                        {
                            strcpy(mants[nm].tipo, "Pastillas");
                        }
                        break;
                    case 3:
                        strcpy(mants[nm].categoria, "Suspension");
                        printf("1. Rotulas\n");
                        printf("2. Amortiguadores\n");
                        printf("Elija una opcion: ");
                        scanf("%d", &opSub);

                        while (opSub < 1 || opSub > 2)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opSub);
                        }
                        if (opSub == 1)
                        {
                            strcpy(mants[nm].tipo, "Rotulas");
                        }
                        else
                        {
                            strcpy(mants[nm].tipo, "Amortiguadores");
                        }
                        break;
                    case 4:
                        strcpy(mants[nm].categoria, "Electronica");
                        printf("Ingrese el trabajo realizado (una palabra, ej: Cableado): ");
                        scanf("%s", mants[nm].tipo);
                        break;
                    case 5:
                        strcpy(mants[nm].categoria, "Piezas");
                        printf("Ingrese la pieza cambiada (una palabra, ej: Bujias): ");
                        scanf("%s", mants[nm].tipo);
                        break;
                    }

                    printf("Clase de mantenimiento:\n");
                    printf("1. Preventivo\n");
                    printf("2. Correctivo\n");
                    printf("Elija una opcion: ");
                    scanf("%d", &opClase);
                    while (opClase < 1 || opClase > 2)
                    {
                        printf("Opcion no valida, elija de nuevo: ");
                        scanf("%d", &opClase);
                    }
                    if (opClase == 1)
                    {
                        strcpy(mants[nm].clase, "Preventivo");
                    }
                    else
                    {
                        strcpy(mants[nm].clase, "Correctivo");
                    }

                    printf("Ingrese el responsable (taller o persona, una palabra, ej: TallerLopez): ");
                    scanf("%s", mants[nm].responsable);

                    printf("Ingrese el costo (USD): ");
                    scanf("%f", &mants[nm].costo);

                    while (mants[nm].costo < 0)   // el costo no puede ser negativo
                    {
                        printf("Costo no valido, ingreselo de nuevo: ");
                        scanf("%f", &mants[nm].costo);
                    }

                    nm++;  // ocupa la posicion
                    guardarMant(mants, nm);  // lo pasa al archivo
                    printf("\nMantenimiento registrado correctamente\n");
                }
            }
            break;
        case 5:
            // REQ 6: planificar revisiones segun el kilometraje
            printf("\n--- PLANIFICAR REVISION ---\n");
            if (n == 0)
            {
                printf("Primero debe registrar un vehiculo\n");
            }
            else if (nr == 200)   // el vector esta lleno
            {
                printf("No se pueden planificar mas revisiones\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);   // el vehiculo debe existir

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    printf("Vehiculo: %s %s (%.0f km)\n\n", autos[pos].marca, autos[pos].modelo, autos[pos].km);

                    kmInt = (int)autos[pos].km;   // km como entero para poder usar %

                    // se muestra la tabla del manual con los km que faltan
                    printf("Revisiones segun el manual:\n");
                    for (i = 0; i < 6; i++)
                    {
                        faltan = intervalos[i] - kmInt % intervalos[i];   // km que faltan para la proxima
                        printf("%d. %-15s cada %d km, faltan %d km", i + 1, nombres[i], intervalos[i], faltan);
                        if (faltan <= intervalos[i] / 10)   // si falta el 10 % o menos, alerta
                        {
                            printf("  ALERTA: ya toca");
                        }
                        printf("\n");
                    }

                    printf("\nElija la revision a planificar: ");
                    scanf("%d", &opRev);
                    while (opRev < 1 || opRev > 6)
                    {
                        printf("Opcion no valida, elija de nuevo: ");
                        scanf("%d", &opRev);
                    }

                    // km que faltan para la revision elegida
                    faltan = intervalos[opRev - 1] - kmInt % intervalos[opRev - 1];

                    strcpy(revs[nr].placa, placaBuscada);       // une la revision al vehiculo
                    strcpy(revs[nr].tipo, nombres[opRev - 1]);
                    revs[nr].km = autos[pos].km + faltan;       // km al que toca la revision

                    printf("Ingrese el dia de la revision: ");
                    scanf("%d", &revs[nr].dia);
                    while (revs[nr].dia < 1 || revs[nr].dia > 31)
                    {
                        printf("Dia no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[nr].dia);
                    }

                    printf("Ingrese el mes: ");
                    scanf("%d", &revs[nr].mes);
                    while (revs[nr].mes < 1 || revs[nr].mes > 12)
                    {
                        printf("Mes no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[nr].mes);
                    }

                    printf("Ingrese el anio: ");
                    scanf("%d", &revs[nr].anio);
                    while (revs[nr].anio < 2026 || revs[nr].anio > 2100)   // no puede ser un anio pasado
                    {
                        printf("Anio no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[nr].anio);
                    }

                    nr++;                  // ya hay una revision mas
                    guardarRev(revs, nr);  // se pasa al archivo
                    printf("\nRevision de %s planificada a los %.0f km, fecha %d/%d/%d\n", revs[nr - 1].tipo, revs[nr - 1].km, revs[nr - 1].dia, revs[nr - 1].mes, revs[nr - 1].anio);
                }
            }
            break;
        case 6:
            // Consultar historial de mantenimientos y revisiones de un vehiculo
            printf("\n--- HISTORIAL DE MANTENIMIENTOS ---\n");
            if (n == 0) // Verifica que exista al menos un vehiculo registrado en el sistema
            {
                printf("No hay vehiculos registrados\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada); // Guarda la placa ingresada en la cadena placaBuscada
                pos = buscarPlaca(autos, n, placaBuscada);  // Busca la placa; devuelve el indice del auto o -1 si no existe
                
                if (pos == -1) // Si la placa no se encontro en el arreglo de autos
                {
                    printf("\nNo existe un vehiculo con esa placa\n"); //caso cuando no existe la placa
                }
                else
                {
                    // Muestra los datos basicos del vehiculo encontrado
                    printf("\nVehiculo: %s %s (%s)\n\n", autos[pos].marca, autos[pos].modelo, autos[pos].placa); //se prosigue con el registro
                    cont = 0; // Reinicia el contador de servicios encontrados
                    total = 0; // Reinicia el acumulador de costos
                    
                    // Recorre todos los mantenimientos registrados (nm)
                    for (i = 0; i < nm; i++)
                    {
                        if (iguales(mants[i].placa, placaBuscada))   // Verifica si el mantenimiento pertenece a esta placa
                        {
                            cont++;
                            // Imprime numero, fecha (DD/MM/AAAA), tipo alineado a 12 espacios y costo con 2 decimales
                            printf("%d. %02d/%02d/%d  %-12s  $%.2f\n", cont, mants[i].dia, mants[i].mes, mants[i].anio, mants[i].tipo, mants[i].costo);
                            total = total + mants[i].costo; // Acumula el costo del servicio al total
                        }
                    }
                    
                    // Muestra el resumen de mantenimientos realizados
                    if (cont == 0)
                    {
                        printf("Este vehiculo no tiene mantenimientos registrados\n");
                    }
                    else
                    {
                        printf("\nTotal de servicios: %d\n", cont);
                        printf("Total gastado: $%.2f\n", total);
                    }
                    // Reinicia el contador para reutilizarlo en la busqueda de revisiones
                    cont = 0;
                    // Recorre todas las revisiones planificadas (nr)
                    for (i = 0; i < nr; i++)
                    {
                        if (iguales(revs[i].placa, placaBuscada)) // Compara la placa de la revision con la placa buscada
                        {
                            // Muestra tipo de revision, kilometraje sin decimales y fecha programada
                            printf("Revision: %s a los %.0f km, fecha %02d/%02d/%d\n", revs[i].tipo, revs[i].km, revs[i].dia, revs[i].mes, revs[i].anio);
                            cont++;
                        }
                    }
                    if (cont == 0) // Si no se encontro ninguna revision para esa placa
                    {
                        printf("Revisiones planificadas: ninguna\n");
                    }
                }
            }
            break;
        case 7:
            // REQ 8: control de gastos de un vehiculo
            printf("\n--- CONTROL DE GASTOS ---\n");
            if (nm == 0)
            {
                printf("No hay mantenimientos registrados\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);   // el vehiculo debe existir

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    total = 0;
                    cont = 0;

                    // se suman solo los costos de esa placa
                    for (i = 0; i < nm; i++)
                    {
                        if (iguales(mants[i].placa, placaBuscada))
                        {
                            total = total + mants[i].costo;
                            cont++;
                        }
                    }

                    printf("\nVehiculo: %s %s (%s)\n", autos[pos].marca, autos[pos].modelo, autos[pos].placa);
                    printf("Servicios realizados: %d\n", cont);
                    printf("Total gastado: $%.2f USD\n", total);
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
