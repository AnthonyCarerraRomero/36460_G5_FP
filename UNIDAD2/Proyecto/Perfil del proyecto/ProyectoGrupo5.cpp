#include <stdio.h>
#include <stdlib.h>

struct Auto {
    char placa[10];
    char marca[20];
    char modelo[20];
    int anio;
    float km;
};

int iguales(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    if (a[i] == b[i]) {
        return 1;
    }
    return 0;
}

int main() {
    struct Auto autos[50];
    int n = 0, op, i, repetida;

    do {
        printf("\n");
        printf("   BIENVENIDO AL SISTEMA DE MANTENIMIENTO VEHICULAR\n\n");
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

        system("cls");

        switch (op) {
            case 1:
                if (n == 50) {
                    printf("\nNo se pueden registrar mas automoviles\n");
                } else {
                    printf("\n--- REGISTRO DE AUTOMOVIL ---\n");

                    printf("Ingrese la placa: ");
                    scanf("%s", autos[n].placa);
                    repetida = 1;
                    while (repetida == 1) {
                        repetida = 0;
                        for (i = 0; i < n; i++) {
                            if (iguales(autos[i].placa, autos[n].placa)) {
                                repetida = 1;
                            }
                        }
                        if (repetida == 1) {
                            printf("Esa placa ya esta registrada, ingrese otra: ");
                            scanf("%s", autos[n].placa);
                        }
                    }

                    printf("Ingrese la marca: ");
                    scanf("%s", autos[n].marca);

                    printf("Ingrese el modelo: ");
                    scanf("%s", autos[n].modelo);

                    printf("Ingrese el anio: ");
                    scanf("%d", &autos[n].anio);
                    while (autos[n].anio < 1950 || autos[n].anio > 2026) {
                        printf("Anio no valido, ingreselo de nuevo: ");
                        scanf("%d", &autos[n].anio);
                    }

                    printf("Ingrese el kilometraje: ");
                    scanf("%f", &autos[n].km);
                    while (autos[n].km < 0) {
                        printf("Kilometraje no valido, ingreselo de nuevo: ");
                        scanf("%f", &autos[n].km);
                    }

                    n++;
                    printf("\nAutomovil registrado correctamente\n");
                }
                break;
            case 2:
                printf("\nModulo en desarrollo\n");
                break;
            case 3:
                printf("\nModulo en desarrollo\n");
                break;
            case 4:
                printf("\nModulo en desarrollo\n");
                break;
            case 5:
                printf("\nModulo en desarrollo\n");
                break;
            case 6:
                printf("\nModulo en desarrollo\n");
                break;
            case 7:
                printf("\nModulo en desarrollo\n");
                break;
            case 8:
                printf("\nPrograma finalizado\n");
                break;
            default:
                printf("\nOpcion no valida\n");
        }

    } while (op != 8);

    return 0;
}
