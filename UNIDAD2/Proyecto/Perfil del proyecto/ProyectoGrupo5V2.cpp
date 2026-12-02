#include <stdio.h>

#define RUTA "E:\\usuario2\\Documentos\\MantenimientoVehicular\\autos.txt"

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

int placaRepetida(char placas[][10], int n, char p[])
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (iguales(placas[i], p))
        {
            return 1;
        }
    }
    return 0;
}

void guardar(char placas[][10], char marcas[][20], char modelos[][20], int anios[], float km[], int n)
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
        fprintf(archivo, "%s %s %s %d %f\n", placas[i], marcas[i], modelos[i], anios[i], km[i]);
    }
    fclose(archivo);
}

int cargar(char placas[][10], char marcas[][20], char modelos[][20], int anios[], float km[])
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
        fscanf(archivo, "%s %s %s %d %f", placas[i], marcas[i], modelos[i], &anios[i], &km[i]);
    }
    fclose(archivo);
    return n;
}

int main()
{
    char placas[50][10];
    char marcas[50][20];
    char modelos[50][20];
    int anios[50];
    float km[50];
    int n = 0, op;

    n = cargar(placas, marcas, modelos, anios, km);

    do
    {
        printf("\n   SISTEMA DE MANTENIMIENTO VEHICULAR\n\n");
        printf("1. Registrar automoviles\n");
        printf("2. Consultar automoviles\n");
        printf("3. Modificar datos de un automovil\n");
        printf("4. Registrar mantenimientos y reparaciones\n");
        printf("5. Planificar revisiones\n");
        printf("6. Consultar historial de mantenimientos\n");
        printf("7. Controlar gastos\n");
        printf("8. Salir\n");
        printf("Elija una opcion: ");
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
                scanf("%s", placas[n]);
                while (placaValida(placas[n]) == 0 || placaRepetida(placas, n, placas[n]) == 1)
                {
                    if (placaValida(placas[n]) == 0)
                    {
                        printf("La placa solo puede tener letras mayusculas y numeros. Ingrese otra: ");
                    }
                    else
                    {
                        printf("Esa placa ya esta registrada, ingrese otra: ");
                    }
                    scanf("%s", placas[n]);
                }

                printf("Ingrese la marca: ");
                scanf("%s", marcas[n]);

                printf("Ingrese el modelo: ");
                scanf("%s", modelos[n]);

                printf("Ingrese el anio: ");
                scanf("%d", &anios[n]);
                while (anios[n] < 1950 || anios[n] > 2026)
                {
                    printf("Anio no valido, ingreselo de nuevo: ");
                    scanf("%d", &anios[n]);
                }

                printf("Ingrese el kilometraje: ");
                scanf("%f", &km[n]);
                while (km[n] < 0)
                {
                    printf("Kilometraje no valido, ingreselo de nuevo: ");
                    scanf("%f", &km[n]);
                }

                n++;
                guardar(placas, marcas, modelos, anios, km, n);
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
