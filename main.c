#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "arbol.h"

static int leerEntero(const char *mensaje, int minimo, int maximo) {
    char linea[100];
    int valor;
    char extra;
    while (1) {
        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) return minimo - 1;
        if (sscanf(linea, "%d %c", &valor, &extra) == 1 && valor >= minimo && valor <= maximo) return valor;
        printf("Entrada no valida. Ingrese un numero entre %d y %d.\n", minimo, maximo);
    }
}

static float leerPeso(void) {
    char linea[100];
    float valor;
    char extra;
    while (1) {
        printf("Peso en toneladas: ");
        if (fgets(linea, sizeof(linea), stdin) == NULL) return -1.0f;
        if (sscanf(linea, "%f %c", &valor, &extra) == 1 && valor > 0.0f) return valor;
        printf("Ingrese un peso numerico mayor que cero.\n");
    }
}

static void leerDestino(char destino[50]) {
    while (1) {
        printf("Puerto de destino: ");
        if (fgets(destino, 50, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }
        destino[strcspn(destino, "\n")] = '\0';
        if (strlen(destino) > 0) return;
        printf("El destino no puede quedar vacio.\n");
    }
}

static void imprimirContenedor(Nodo *nodo) {
    if (nodo == NULL) {
        printf("No se encontro un contenedor con ese identificador.\n");
        return;
    }
    printf("\nContenedor encontrado\nID: %d\nPeso: %.2f toneladas\nDestino: %s\nEstado: %s\n",
           nodo->dato.id, nodo->dato.peso, nodo->dato.destino, nombreEstado(nodo->dato.estado));
}

static void registrar(Nodo **raiz) {
    if (contarContenedores(*raiz) >= 100) {
        printf("No es posible registrar mas contenedores: se ocuparon los 100 identificadores.\n");
        return;
    }
    Contenedor nuevo;
    nuevo.id = generarIdUnico(*raiz);
    if (nuevo.id == -1) {
        printf("No hay identificadores disponibles.\n");
        return;
    }
    printf("Identificador unico generado: %d\n", nuevo.id);
    nuevo.peso = leerPeso();
    if (nuevo.peso <= 0.0f) return;
    leerDestino(nuevo.destino);
    nuevo.estado = leerEntero("Estado (1. Recibido, 2. En almacenamiento, 3. Listo para embarque, 4. Despachado): ", 1, 4);
    if (nuevo.estado < 1 || nuevo.estado > 4) return;
    if (insertarContenedor(raiz, nuevo)) printf("Contenedor registrado correctamente.\n");
    else printf("No fue posible registrar el contenedor.\n");
}

static void menu(void) {
    printf("\n========== GESTION DE CONTENEDORES ==========\n");
    printf("1. Registrar contenedor\n2. Buscar contenedor\n3. Actualizar estado\n");
    printf("4. Mostrar recorridos del arbol\n5. Contar contenedores\n6. Calcular peso total\n");
    printf("7. Eliminar contenedor\n8. Consultar intervalo de identificadores\n");
    printf("9. Consultar anterior y posterior\n0. Salir\n");
}

int main(void) {
    Nodo *raiz = NULL;
    int opcion;
    srand((unsigned int)time(NULL));
    do {
        menu();
        opcion = leerEntero("Seleccione una opcion: ", 0, 9);
        switch (opcion) {
            case 1:
                registrar(&raiz);
                break;
            case 2: {
                int id = leerEntero("Identificador que desea buscar (1-100): ", 1, 100);
                imprimirContenedor(buscarContenedor(raiz, id));
                break;
            }
            case 3: {
                int id = leerEntero("Identificador del contenedor: ", 1, 100);
                int estado = leerEntero("Nuevo estado (1. Recibido, 2. En almacenamiento, 3. Listo para embarque, 4. Despachado): ", 1, 4);
                if (actualizarEstado(raiz, id, estado)) printf("Estado actualizado correctamente.\n");
                else printf("No existe un contenedor con ese identificador.\n");
                break;
            }
            case 4:
                printf("\nPREORDEN (raiz, izquierda, derecha):\n");
                mostrarPreorden(raiz);
                printf("\nINORDEN (identificadores ordenados):\n");
                mostrarInorden(raiz);
                printf("\nPOSTORDEN (izquierda, derecha, raiz):\n");
                mostrarPostorden(raiz);
                break;
            case 5:
                printf("Total de contenedores registrados: %d\n", contarContenedores(raiz));
                break;
            case 6:
                printf("Peso total registrado: %.2f toneladas\n", calcularPesoTotal(raiz));
                break;
            case 7: {
                int id = leerEntero("Identificador que desea eliminar: ", 1, 100);
                if (eliminarContenedor(&raiz, id)) printf("Contenedor eliminado correctamente.\n");
                else printf("No existe un contenedor con ese identificador.\n");
                break;
            }
            case 8: {
                int minimo = leerEntero("Identificador minimo (1-100): ", 1, 100);
                int maximo = leerEntero("Identificador maximo (1-100): ", 1, 100);
                if (minimo > maximo) printf("El minimo no puede ser mayor que el maximo.\n");
                else {
                    int cantidad = 0;
                    float peso = 0.0f;
                    printf("\nContenedores encontrados en el intervalo:\n");
                    consultarIntervalo(raiz, minimo, maximo, &cantidad, &peso);
                    printf("Cantidad: %d\nPeso acumulado: %.2f toneladas\n", cantidad, peso);
                }
                break;
            }
            case 9: {
                int id = leerEntero("Identificador de referencia (1-100): ", 1, 100);
                Nodo *anterior = anteriorId(raiz, id);
                Nodo *siguiente = siguienteId(raiz, id);
                printf("Anterior inmediato: ");
                if (anterior == NULL) printf("no existe.\n");
                else printf("ID %d, destino %s.\n", anterior->dato.id, anterior->dato.destino);
                printf("Posterior inmediato: ");
                if (siguiente == NULL) printf("no existe.\n");
                else printf("ID %d, destino %s.\n", siguiente->dato.id, siguiente->dato.destino);
                break;
            }
            case 0:
                liberarArbol(raiz);
                raiz = NULL;
                printf("Memoria liberada. Programa finalizado.\n");
                break;
        }
    } while (opcion != 0);
    return 0;
}
