#include <stdio.h>
#include <stdlib.h>
#define RUTA "E:\\usuario2\\Documentos\\MantenimientoVehicular\\autos.txt"

struct Auto
{
    char placa[10];
    char marca[20];
    char modelo[20];
    int anio;
    float km;
};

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
            return 1; // uno si la placa es repetida
        }
    }
    return 0; // cero si no lo es.
}

void guardar(struct Auto autos[], int n)
{
    FILE *archivo;
    int i;

    archivo = fopen(RUTA, "w");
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

int main()
{
    struct Auto autos[50]; //es como un cajon con 50 fichas vacias
    int n, op;

    n = cargar(autos); //devuelve cuantos autos estan registrados y ese numero queda en n

    do
    {
        printf("\n------SISTEMA DE MANTENIMIENTO VEHICULAR------\n\n");
        printf("1. Registrar automoviles (ingresa placa, marca, modelo, anio y km) \n");
        printf("2. Consultar automoviles (muestra los autos registrados) \n");
        printf("3. Modificar datos de un automovil\n");
        printf("4. Registrar mantenimientos y reparaciones\n");
        printf("5. Planificar revisiones\n");
        printf("6. Consultar historial de mantenimientos\n");
        printf("7. Controlar gastos\n");
        printf("8. Salir\n");
        printf("\nElija una opcion: ");
        scanf("%d", &op);

        system("cls");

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
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            printf("\nModulo en desarrollo\n");
            break;
        case 8:
            printf("\nPrograma finalizado\n");
            break;
        default:
            printf("\nOpcion no valida\n");
        }
    }
    while (op != 8);

    return 0;
}
