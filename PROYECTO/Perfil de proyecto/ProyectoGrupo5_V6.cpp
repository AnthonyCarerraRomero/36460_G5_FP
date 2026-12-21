#include <stdio.h>
#include <stdlib.h>
#include <direct.h> // este es para utilizar _mkdir para crear una carpeta
#include <string.h> // para strcpy (copiar la placa al mantenimiento)

#define RUTA "MantenimientoVehicular"
#define ARCHIVO_RUTA "MantenimientoVehicular\\autos.txt"
#define RUTA_MANT "MantenimientoVehicular\\mantenimientos.txt"
#define RUTA_REV "MantenimientoVehicular\\revisiones.txt"

// REQ 1: estructura de los autos registrados
struct Auto
{
    char placa[10];
    char tipo[20];
    char marca[20];
    char modelo[20];
    int anio;
    char color[20];
    float km;
};

// REQ 4: ficha de un mantenimiento, unida al auto por la placa
struct Mantenimiento
{
    char placa[10];
    int dia;
    int mes;
    int anio;
    char categoria[25];
    char tipo[20];
    char clase[15];
    char responsable[30];
    float costo;
};

// REQ 5: ficha de la proxima revision, unida al auto por la placa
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
    _mkdir(RUTA);
}

int placaValida(char p[])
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

int iguales(char a[], char b[])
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
            return 1;
        }
    }
    return 0;
}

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

    archivo = fopen(ARCHIVO_RUTA, "w");
    if (archivo == NULL)
    {
        printf("No se pudo guardar el archivo\n");
        return;
    }
    fprintf(archivo, "%d\n", n);
    for (i = 0; i < n; i++)
    {
        fprintf(archivo, "%s %s %s %s %d %s %.2f\n",
                autos[i].placa, autos[i].tipo, autos[i].marca,
                autos[i].modelo, autos[i].anio, autos[i].color, autos[i].km);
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
        fscanf(archivo, "%s %s %s %s %d %s %f",
               autos[i].placa, autos[i].tipo, autos[i].marca,
               autos[i].modelo, &autos[i].anio, autos[i].color, &autos[i].km);
    }
    fclose(archivo);
    return n;
}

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
    fprintf(archivo, "%d\n", nm);
    for (i = 0; i < nm; i++)
    {
        fprintf(archivo, "%s %d %d %d %s %s %s %s %.2f\n",
                mants[i].placa, mants[i].dia, mants[i].mes, mants[i].anio,
                mants[i].categoria, mants[i].tipo, mants[i].clase,
                mants[i].responsable, mants[i].costo);
    }
    fclose(archivo);
}

int cargarMant(struct Mantenimiento mants[])
{
    FILE *archivo;
    int i, nm = 0;

    archivo = fopen(RUTA_MANT, "r");
    if (archivo == NULL)
    {
        return 0;
    }
    fscanf(archivo, "%d", &nm);
    for (i = 0; i < nm; i++)
    {
        fscanf(archivo, "%s %d %d %d %s %s %s %s %f",
               mants[i].placa, &mants[i].dia, &mants[i].mes, &mants[i].anio,
               mants[i].categoria, mants[i].tipo, mants[i].clase,
               mants[i].responsable, &mants[i].costo);
    }
    fclose(archivo);
    return nm;
}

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
        fprintf(archivo, "%s %s %.0f %d %d %d\n",
                revs[i].placa, revs[i].tipo, revs[i].km,
                revs[i].dia, revs[i].mes, revs[i].anio);
    }
    fclose(archivo);
}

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
        fscanf(archivo, "%s %s %f %d %d %d",
               revs[i].placa, revs[i].tipo, &revs[i].km,
               &revs[i].dia, &revs[i].mes, &revs[i].anio);
    }
    fclose(archivo);
    return nr;
}

// Elimina un auto por indice y limpia sus mantenimientos y revisiones asociados
void eliminarAutoPorIndice(struct Auto autos[], int *n,
                           struct Mantenimiento mants[], int *nm,
                           struct Revision revs[], int *nr,
                           int pos)
{
    int i, j;
    char placaElim[10];

    strcpy(placaElim, autos[pos].placa);

    // 1. Desplazar autos hacia la izquierda
    for (i = pos; i < (*n) - 1; i++)
    {
        autos[i] = autos[i + 1];
    }
    (*n)--;

    // 2. Eliminar mantenimientos asociados a esa placa
    i = 0;
    while (i < *nm)
    {
        if (iguales(mants[i].placa, placaElim))
        {
            for (j = i; j < (*nm) - 1; j++)
            {
                mants[j] = mants[j + 1];
            }
            (*nm)--;
        }
        else
        {
            i++;
        }
    }

    // 3. Eliminar revisiones asociadas a esa placa
    i = 0;
    while (i < *nr)
    {
        if (iguales(revs[i].placa, placaElim))
        {
            for (j = i; j < (*nr) - 1; j++)
            {
                revs[j] = revs[j + 1];
            }
            (*nr)--;
        }
        else
        {
            i++;
        }
    }
}

int main()
{
    struct Auto autos[50];
    struct Mantenimiento mants[200];
    struct Revision revs[200];
    int n, op, nm, pos, campo, nr, i, cont, opTipo, opCat, opSub, opClase, opRev, faltan, kmInt;
    int opElim, idxElim, j, encontrados;
    float total;
    char placaBuscada[10];
    char confirma;
    char respuesta;

    char nombres[6][20] = {"Aceite", "Filtro_aire", "Refrigerante", "Pastillas", "Inyectores", "Banda_distrib"};
    int intervalos[6] = {5000, 15000, 40000, 30000, 50000, 60000};

    n = cargar(autos);
    nm = cargarMant(mants);
    nr = cargarRev(revs);

    respuesta = 's';

    do
    {
        printf("\n------SISTEMA DE MANTENIMIENTO VEHICULAR------\n\n");
        printf("1. Registrar vehiculo (ingresa placa, tipo, marca, modelo, anio, color y km)\n");
        printf("2. Consultar vehiculo (muestra los vehiculos registrados)\n");
        printf("3. Modificar datos del vehiculo (cambia los datos de una placa)\n");
        printf("4. Registrar mantenimientos y reparaciones (anota fecha, tipo y costo)\n");
        printf("5. Planificar revisiones (define la fecha de la proxima revision)\n");
        printf("6. Consultar historial de mantenimientos y revisiones (servicios hechos a una placa)\n");
        printf("7. Controlar gastos (suma los costos de los servicios)\n");
        printf("8. Eliminar auto o mantenimiento (borra un registro y actualiza archivos)\n");
        printf("9. Salir (termina el programa)\n");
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
                printf("1. Auto\n2. SUV\n3. Camioneta\n4. Furgoneta\n5. Moto\n6. Camion\n");
                printf("Elija una opcion: ");
                scanf("%d", &opTipo);
                while (opTipo < 1 || opTipo > 6)
                {
                    printf("Opcion no valida, elija de nuevo: ");
                    scanf("%d", &opTipo);
                }

                switch (opTipo)
                {
                case 1: strcpy(autos[n].tipo, "Auto"); break;
                case 2: strcpy(autos[n].tipo, "SUV"); break;
                case 3: strcpy(autos[n].tipo, "Camioneta"); break;
                case 4: strcpy(autos[n].tipo, "Furgoneta"); break;
                case 5: strcpy(autos[n].tipo, "Moto"); break;
                case 6: strcpy(autos[n].tipo, "Camion"); break;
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
                    printf("Tipo: %s\nMarca: %s\nModelo: %s\nAnio: %d\nColor: %s\nKilometraje: %.2f\n\n",
                           autos[pos].tipo, autos[pos].marca, autos[pos].modelo,
                           autos[pos].anio, autos[pos].color, autos[pos].km);

                    printf("Que desea modificar?\n");
                    printf("1. Tipo\n2. Marca\n3. Modelo\n4. Anio\n5. Color\n6. Kilometraje\n7. Cancelar\n");
                    printf("Elija una opcion: ");
                    scanf("%d", &campo);

                    switch (campo)
                    {
                    case 1:
                        printf("1. Auto\n2. SUV\n3. Camioneta\n4. Furgoneta\n5. Moto\n6. Camion\n");
                        printf("Ingrese el nuevo tipo: ");
                        scanf("%d", &opTipo);
                        while (opTipo < 1 || opTipo > 6)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opTipo);
                        }
                        switch (opTipo)
                        {
                        case 1: strcpy(autos[pos].tipo, "Auto"); break;
                        case 2: strcpy(autos[pos].tipo, "SUV"); break;
                        case 3: strcpy(autos[pos].tipo, "Camioneta"); break;
                        case 4: strcpy(autos[pos].tipo, "Furgoneta"); break;
                        case 5: strcpy(autos[pos].tipo, "Moto"); break;
                        case 6: strcpy(autos[pos].tipo, "Camion"); break;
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
            printf("\n--- REGISTRO DE MANTENIMIENTO ---\n");
            if (n == 0)
            {
                printf("Primero debe registrar un vehiculo\n");
            }
            else if (nm == 200)
            {
                printf("No se pueden registrar mas mantenimientos\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    printf("Vehiculo: %s %s\n\n", autos[pos].marca, autos[pos].modelo);
                    strcpy(mants[nm].placa, placaBuscada);

                    printf("Ingrese el dia: ");
                    scanf("%d", &mants[nm].dia);
                    while (mants[nm].dia < 1 || mants[nm].dia > 31)
                    {
                        printf("Dia no valido, ingreselo de nuevo: ");
                        scanf("%d", &mants[nm].dia);
                    }

                    printf("Ingrese el mes: ");
                    scanf("%d", &mants[nm].mes);
                    while (mants[nm].mes < 1 || mants[nm].mes > 12)
                    {
                        printf("Mes no valido, ingreselo de nuevo: ");
                        scanf("%d", &mants[nm].mes);
                    }

                    printf("Ingrese el anio: ");
                    scanf("%d", &mants[nm].anio);
                    while (mants[nm].anio < 1950 || mants[nm].anio > 2026)
                    {
                        printf("Anio no valido, ingreselo de nuevo: ");
                        scanf("%d", &mants[nm].anio);
                    }

                    printf("\nCategoria del mantenimiento:\n");
                    printf("1. Fluidos y lubricantes\n2. Frenos y neumatica\n3. Suspension\n4. Electronica y cableado electrico\n5. Cambio de piezas\n");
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
                        printf("1. Aceite\n2. Refrigerante\nElija una opcion: ");
                        scanf("%d", &opSub);
                        while (opSub < 1 || opSub > 2)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opSub);
                        }
                        strcpy(mants[nm].tipo, (opSub == 1) ? "Aceite" : "Refrigerante");
                        break;
                    case 2:
                        strcpy(mants[nm].categoria, "Frenos_Neumatica");
                        printf("1. Llantas\n2. Pastillas\nElija una opcion: ");
                        scanf("%d", &opSub);
                        while (opSub < 1 || opSub > 2)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opSub);
                        }
                        strcpy(mants[nm].tipo, (opSub == 1) ? "Llantas" : "Pastillas");
                        break;
                    case 3:
                        strcpy(mants[nm].categoria, "Suspension");
                        printf("1. Rotulas\n2. Amortiguadores\nElija una opcion: ");
                        scanf("%d", &opSub);
                        while (opSub < 1 || opSub > 2)
                        {
                            printf("Opcion no valida, elija de nuevo: ");
                            scanf("%d", &opSub);
                        }
                        strcpy(mants[nm].tipo, (opSub == 1) ? "Rotulas" : "Amortiguadores");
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

                    printf("Clase de mantenimiento:\n1. Preventivo\n2. Correctivo\nElija una opcion: ");
                    scanf("%d", &opClase);
                    while (opClase < 1 || opClase > 2)
                    {
                        printf("Opcion no valida, elija de nuevo: ");
                        scanf("%d", &opClase);
                    }
                    strcpy(mants[nm].clase, (opClase == 1) ? "Preventivo" : "Correctivo");

                    printf("Ingrese el responsable (una palabra, ej: TallerLopez): ");
                    scanf("%s", mants[nm].responsable);

                    printf("Ingrese el costo (USD): ");
                    scanf("%f", &mants[nm].costo);
                    while (mants[nm].costo < 0)
                    {
                        printf("Costo no valido, ingreselo de nuevo: ");
                        scanf("%f", &mants[nm].costo);
                    }

                    nm++;
                    guardarMant(mants, nm);
                    printf("\nMantenimiento registrado correctamente\n");
                }
            }
            break;

        case 5:
            printf("\n--- PLANIFICAR REVISION ---\n");
            if (n == 0)
            {
                printf("Primero debe registrar un vehiculo\n");
            }
            else if (nr == 200)
            {
                printf("No se pueden planificar mas revisiones\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    printf("Vehiculo: %s %s (%.0f km)\n\n", autos[pos].marca, autos[pos].modelo, autos[pos].km);
                    kmInt = (int)autos[pos].km;

                    printf("Revisiones segun el manual:\n");
                    for (i = 0; i < 6; i++)
                    {
                        faltan = intervalos[i] - kmInt % intervalos[i];
                        printf("%d. %-15s cada %d km, faltan %d km", i + 1, nombres[i], intervalos[i], faltan);
                        if (faltan <= intervalos[i] / 10)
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

                    faltan = intervalos[opRev - 1] - kmInt % intervalos[opRev - 1];
                    strcpy(revs[nr].placa, placaBuscada);
                    strcpy(revs[nr].tipo, nombres[opRev - 1]);
                    revs[nr].km = autos[pos].km + faltan;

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
                    while (revs[nr].anio < 2026 || revs[nr].anio > 2100)
                    {
                        printf("Anio no valido, ingreselo de nuevo: ");
                        scanf("%d", &revs[nr].anio);
                    }

                    nr++;
                    guardarRev(revs, nr);
                    printf("\nRevision de %s planificada a los %.0f km, fecha %d/%d/%d\n",
                           revs[nr - 1].tipo, revs[nr - 1].km, revs[nr - 1].dia, revs[nr - 1].mes, revs[nr - 1].anio);
                }
            }
            break;

        case 6:
            printf("\n--- HISTORIAL DE MANTENIMIENTOS ---\n");
            if (n == 0)
            {
                printf("No hay vehiculos registrados\n");
            }
            else
            {
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    printf("\nVehiculo: %s %s (%s)\n\n", autos[pos].marca, autos[pos].modelo, autos[pos].placa);
                    cont = 0;
                    total = 0;

                    for (i = 0; i < nm; i++)
                    {
                        if (iguales(mants[i].placa, placaBuscada))
                        {
                            cont++;
                            printf("%d. %02d/%02d/%d  %-12s  $%.2f\n",
                                   cont, mants[i].dia, mants[i].mes, mants[i].anio, mants[i].tipo, mants[i].costo);
                            total += mants[i].costo;
                        }
                    }

                    if (cont == 0)
                    {
                        printf("Este vehiculo no tiene mantenimientos registrados\n");
                    }
                    else
                    {
                        printf("\nTotal de servicios: %d\n", cont);
                        printf("Total gastado: $%.2f\n", total);
                    }

                    cont = 0;
                    for (i = 0; i < nr; i++)
                    {
                        if (iguales(revs[i].placa, placaBuscada))
                        {
                            printf("Revision: %s a los %.0f km, fecha %02d/%02d/%d\n",
                                   revs[i].tipo, revs[i].km, revs[i].dia, revs[i].mes, revs[i].anio);
                            cont++;
                        }
                    }
                    if (cont == 0)
                    {
                        printf("Revisiones planificadas: ninguna\n");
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
                printf("Ingrese la placa del vehiculo: ");
                scanf("%s", placaBuscada);
                pos = buscarPlaca(autos, n, placaBuscada);

                if (pos == -1)
                {
                    printf("\nNo existe un vehiculo con esa placa\n");
                }
                else
                {
                    total = 0;
                    cont = 0;

                    for (i = 0; i < nm; i++)
                    {
                        if (iguales(mants[i].placa, placaBuscada))
                        {
                            total += mants[i].costo;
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
            printf("\n--- ELIMINAR AUTO O MANTENIMIENTO ---\n");
            printf("1. Eliminar un auto (y sus mantenimientos/revisiones)\n");
            printf("2. Eliminar un mantenimiento especifico\n");
            printf("3. Cancelar\n");
            printf("Elija una opcion: ");
            scanf("%d", &opElim);

            if (opElim == 1)
            {
                if (n == 0)
                {
                    printf("\nNo hay vehiculos registrados\n");
                }
                else
                {
                    printf("Ingrese la placa del auto a eliminar: ");
                    scanf("%s", placaBuscada);
                    pos = buscarPlaca(autos, n, placaBuscada);

                    if (pos == -1)
                    {
                        printf("\nNo existe un vehiculo con esa placa\n");
                    }
                    else
                    {
                        printf("\nVehiculo encontrado: %s %s (%s, anio %d)\n",
                               autos[pos].marca, autos[pos].modelo, autos[pos].placa, autos[pos].anio);
                        printf("Seguro que desea eliminarlo junto con su historial? (s/n): ");
                        scanf(" %c", &confirma);

                        if (confirma == 's' || confirma == 'S')
                        {
                            eliminarAutoPorIndice(autos, &n, mants, &nm, revs, &nr, pos);
                            guardar(autos, n);
                            guardarMant(mants, nm);
                            guardarRev(revs, nr);
                            printf("\nAuto y registros asociados eliminados correctamente\n");
                        }
                        else
                        {
                            printf("\nEliminacion cancelada\n");
                        }
                    }
                }
            }
            else if (opElim == 2)
            {
                if (nm == 0)
                {
                    printf("\nNo hay mantenimientos registrados\n");
                }
                else
                {
                    printf("Ingrese la placa del vehiculo: ");
                    scanf("%s", placaBuscada);
                    pos = buscarPlaca(autos, n, placaBuscada);

                    if (pos == -1)
                    {
                        printf("\nNo existe un vehiculo con esa placa\n");
                    }
                    else
                    {
                        encontrados = 0;
                        printf("\nMantenimientos de %s:\n", placaBuscada);
                        for (i = 0; i < nm; i++)
                        {
                            if (iguales(mants[i].placa, placaBuscada))
                            {
                                printf("ID [%d] -> %02d/%02d/%d | %-15s | %-10s | $%.2f\n",
                                       i, mants[i].dia, mants[i].mes, mants[i].anio,
                                       mants[i].tipo, mants[i].clase, mants[i].costo);
                                encontrados++;
                            }
                        }

                        if (encontrados == 0)
                        {
                            printf("Este vehiculo no tiene mantenimientos registrados\n");
                        }
                        else
                        {
                            printf("Ingrese el ID del mantenimiento a eliminar (-1 para cancelar): ");
                            scanf("%d", &idxElim);

                            if (idxElim == -1)
                            {
                                printf("\nEliminacion cancelada\n");
                            }
                            else if (idxElim < 0 || idxElim >= nm || !iguales(mants[idxElim].placa, placaBuscada))
                            {
                                printf("\nID no valido para esa placa\n");
                            }
                            else
                            {
                                printf("Seguro que desea eliminar el mantenimiento de %s ($%.2f)? (s/n): ",
                                       mants[idxElim].tipo, mants[idxElim].costo);
                                scanf(" %c", &confirma);

                                if (confirma == 's' || confirma == 'S')
                                {
                                    for (j = idxElim; j < nm - 1; j++)
                                    {
                                        mants[j] = mants[j + 1];
                                    }
                                    nm--;
                                    guardarMant(mants, nm);
                                    printf("\nMantenimiento eliminado correctamente\n");
                                }
                                else
                                {
                                    printf("\nEliminacion cancelada\n");
                                }
                            }
                        }
                    }
                }
            }
            else if (opElim == 3)
            {
                printf("\nOperacion cancelada\n");
            }
            else
            {
                printf("\nOpcion no valida\n");
            }
            break;

        case 9:
            printf("\nPrograma finalizado\n");
            respuesta = 'n';
            break;

        default:
            printf("\nOpcion no valida\n");
        }

        if (op != 9)
        {
            printf("\nDesea realizar otra operacion? (s/n): ");
            scanf(" %c", &respuesta);
        }

    } while (op != 9 && (respuesta == 's' || respuesta == 'S'));

    return 0;
}
