#include <stdio.h>
#include <string.h>

#define MAX 100

struct Producto {
    int id;
    char nombre[50];
    int stock;
    float precio;
};

int main() {
    struct Producto productos[MAX];
    int total = 0;
    float ganancias = 0;
    int opcion;

    do {
        printf("\nMENU:\n");
        printf("1. Registrar producto\n2. Vender producto\n3. Ver productos\n4. Ver ganancias\n5. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                if (total < MAX) {
                    printf("ID: ");
                    scanf("%d", &productos[total].id);
                    getchar();
                    printf("Nombre: ");
                    fgets(productos[total].nombre, 50, stdin);
                    productos[total].nombre[strcspn(productos[total].nombre, "\n")] = 0;
                    printf("Stock: ");
                    scanf("%d", &productos[total].stock);
                    printf("Precio: ");
                    scanf("%f", &productos[total].precio);
                    total++;
                    printf("Producto registrado.\n");
                } else {
                    printf("No se pueden registrar más productos.\n");
                }
                break;

            case 2:
                if (total == 0) {
                    printf("Primero registra al menos un producto.\n");
                } else {
                    int idBuscar, cant, i, encontrado = 0;
                    printf("ID del producto a vender: ");
                    scanf("%d", &idBuscar);

                    for (i = 0; i < total; i++) {
                        if (productos[i].id == idBuscar) {
                            encontrado = 1;
                            printf("Cuanto vender: ");
                            scanf("%d", &cant);
                            if (cant > 0 && cant <= productos[i].stock) {
                                productos[i].stock -= cant;
                                ganancias += cant * productos[i].precio;
                                printf("Venta realizada.\n");
                            } else {
                                printf("Stock insuficiente.\n");
                            }
                            break;
                        }
                    }
                    if (!encontrado) {
                        printf("Producto no encontrado.\n");
                    }
                }
                break;

            case 3:
                if (total == 0) {
                    printf("No hay productos registrados.\n");
                } else {
                    printf("\nLista de productos:\n");
                    for (int i = 0; i < total; i++) {
                        printf("ID: %d | Nombre: %s | Stock: %d | Precio: %.2f\n",
                               productos[i].id, productos[i].nombre, productos[i].stock, productos[i].precio);
                    }
                }
                break;

            case 4:
                printf("Ganancias totales: %.2f\n", ganancias);
                break;

            case 5:
                printf("Saliendo...\n");
                break;

            default:
                printf("Opcion invalida.\n");
        }

    } while (opcion != 5);

    return 0;
}