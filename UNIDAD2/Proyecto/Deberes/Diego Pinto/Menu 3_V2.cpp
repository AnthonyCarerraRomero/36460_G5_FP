#include <stdio.h>
#include <stdlib.h>

int main() {
    int opc;

    // Bucle principal del menu para que se repita hasta elegir la opcion 4 (Salir)
    do {
        // Despliega el menu con las 4 opciones
        printf("Menu\n");
        printf("1. Validar fecha\n");
        printf("2. Desplegar serie de letras\n");
        printf("3. Desplegar serie de numero\n");
        printf("4: Salir\n");

        printf("Ingrese una opcion: ");
        scanf("%d", &opc);

        // Evalua que la opcion elegida por el usuario este entre las 4 opciones
        switch (opc) {
            case 1: {
                int anio, mes, dia, maxDias;
                const char *nombreMes;

                // Validacion del anio dentro del rango [1900, 2015]
                do {
                    printf("Ingrese el anio:\n");
                    scanf("%d", &anio);
                    if (anio < 1900 || anio > 2015) {
                        printf("Error: Anio fuera de intervalo. Intente de nuevo.\n");
                    }
                } while (anio < 1900 || anio > 2015);

                // Validacion del mes dentro del rango [1, 12]
                do {
                    printf("Ingrese el mes:\n");
                    scanf("%d", &mes);
                    if (mes < 1 || mes > 12) {
                        printf("Error: Mes fuera de intervalo. Intente de nuevo.\n");
                    }
                } while (mes < 1 || mes > 12);

                // Determinacion de dias maximos segun el mes
                if (mes == 2) {
                    maxDias = 29;
                } else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
                    maxDias = 30;
                } else {
                    maxDias = 31;
                }

                // Validacion del dia segun el limite del mes seleccionado
                do {
                    printf("Ingrese el dia (1 a %d): ", maxDias);
                    scanf("%d", &dia);
                    if (dia < 1 || dia > maxDias) {
                        printf("Error: Dia invalido para este mes. Intente de nuevo.\n");
                    }
                } while (dia < 1 || dia > maxDias);

                // Seleccion del nombre del mes en espanol
                switch (mes) {
                    case 1:  nombreMes = "enero"; break;
                    case 2:  nombreMes = "febrero"; break;
                    case 3:  nombreMes = "marzo"; break;
                    case 4:  nombreMes = "abril"; break;
                    case 5:  nombreMes = "mayo"; break;
                    case 6:  nombreMes = "junio"; break;
                    case 7:  nombreMes = "julio"; break;
                    case 8:  nombreMes = "agosto"; break;
                    case 9:  nombreMes = "septiembre"; break;
                    case 10: nombreMes = "octubre"; break;
                    case 11: nombreMes = "noviembre"; break;
                    case 12: nombreMes = "diciembre"; break;
                    default: nombreMes = "mes invalido"; break;
                }

                printf("\nLa fecha ingresada es: %d de %s de %d\n", dia, nombreMes, anio);
                getchar();
                getchar();
                system("cls");
                break;
            }

            case 2: {
                int n, i;
                char letraSup, letraInf;

                // Validacion de cantidad de terminos mayor que cero
                do {
                    printf("Ingrese la cantidad de terminos de la serie de letras: ");
                    scanf("%d", &n);
                    if (n <= 0) {
                        printf("Error: La cantidad debe ser mayor que cero. Intente de nuevo.\n");
                    }
                } while (n <= 0);

                printf("\n");

                // Fila superior: inicia en 'a' y avanza de 2 en 2 mientras sea <= 'z'
                letraSup = 'a';
                for (i = 0; i < n; i++) {
                    if (letraSup <= 'z') {
                        printf(" %c  ", letraSup);
                        letraSup += 2;
                    }
                }
                printf("\n");

                // Fila intermedia: un guion por cada termino
                for (i = 0; i < n; i++) {
                    if (('a' + i * 2) <= 'z' || ('b' + i * 2) <= 'z') {
                        printf("--- ");
                    }
                }
                printf("\n");

                // Fila inferior: inicia en 'b' y avanza de 2 en 2 mientras sea <= 'z'
                letraInf = 'b';
                for (i = 0; i < n; i++) {
                    if (letraInf <= 'z') {
                        printf(" %c  ", letraInf);
                        letraInf += 2;
                    }
                }
                printf("\n");

                getchar();
                getchar();
                system("cls");
                break;
            }

            case 3: {
                int n, i;
                int sub1 = 1, sub2 = 5; // Se reinician en cada ejecucion de la opcion 3

                // Validacion: se permite 0 y se repite solo si el valor es negativo
                do {
                    printf("Ingrese la cantidad de terminos de la serie numerica: ");
                    scanf("%d", &n);
                    if (n < 0) {
                        printf("Error: La cantidad no puede ser negativa. Intente de nuevo.\n");
                    }
                } while (n < 0);

                if (n > 0) {
                    printf("\nSerie: ");

                    // Imprimir parejas (sub1, sub2) avanzando de 2 en 2
                    for (i = 0; i + 1 < n; i += 2) {
                        printf("%d, %d", sub1, sub2);
                        if (i + 2 < n) {
                            printf(", ");
                        }
                        sub1 += 2;
                        sub2 += 2;
                    }

                    // Si la cantidad de terminos es impar, imprimir el termino restante de sub1
                    if (n % 2 != 0) {
                        if (n > 1) {
                            printf(", ");
                        }
                        printf("%d", sub1);
                    }
                    printf("\n");
                }

                getchar();
                getchar();
                system("cls");
                break;
            }

            case 4: {
                printf("Saliendo del programa...\n");
                getchar();
                getchar();
                system("cls");
                break;
            }

            default: {
                printf("Opcion invalida.\n");
                getchar();
                getchar();
                system("cls");
                break;
            }
        }
    } while (opc != 4);

    return 0;
}
