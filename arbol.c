#include <stdio.h>
#include <stdlib.h>
#include "arbol.h"

int existeId(Nodo *raiz, int id) {
    if (raiz == NULL) return 0;
    if (id == raiz->dato.id) return 1;
    if (id < raiz->dato.id) return existeId(raiz->izquierdo, id);
    return existeId(raiz->derecho, id);
}

int generarIdUnico(Nodo *raiz) {
    int disponibles[100];
    int total = 0;
    for (int i = 1; i <= 100; i++) {
        if (!existeId(raiz, i)) disponibles[total++] = i;
    }
    if (total == 0) return -1;
    return disponibles[rand() % total];
}

int insertarContenedor(Nodo **raiz, Contenedor contenedor) {
    if (*raiz == NULL) {
        Nodo *nuevo = malloc(sizeof(Nodo));
        if (nuevo == NULL) return 0;
        nuevo->dato = contenedor;
        nuevo->izquierdo = NULL;
        nuevo->derecho = NULL;
        *raiz = nuevo;
        return 1;
    }
    if (contenedor.id == (*raiz)->dato.id) return 0;
    if (contenedor.id < (*raiz)->dato.id)
        return insertarContenedor(&(*raiz)->izquierdo, contenedor);
    return insertarContenedor(&(*raiz)->derecho, contenedor);
}

Nodo *buscarContenedor(Nodo *raiz, int id) {
    if (raiz == NULL || raiz->dato.id == id) return raiz;
    if (id < raiz->dato.id) return buscarContenedor(raiz->izquierdo, id);
    return buscarContenedor(raiz->derecho, id);
}

int actualizarEstado(Nodo *raiz, int id, int estado) {
    Nodo *encontrado = buscarContenedor(raiz, id);
    if (encontrado == NULL) return 0;
    encontrado->dato.estado = estado;
    return 1;
}

const char *nombreEstado(int estado) {
    switch (estado) {
        case 1: return "Recibido";
        case 2: return "En almacenamiento";
        case 3: return "Listo para embarque";
        case 4: return "Despachado";
        default: return "No valido";
    }
}

static void mostrarDato(Contenedor c) {
    printf("ID: %d | Peso: %.2f toneladas | Destino: %s | Estado: %s\n",
           c.id, c.peso, c.destino, nombreEstado(c.estado));
}

void mostrarPreorden(Nodo *raiz) {
    if (raiz == NULL) return;
    mostrarDato(raiz->dato);
    mostrarPreorden(raiz->izquierdo);
    mostrarPreorden(raiz->derecho);
}

void mostrarInorden(Nodo *raiz) {
    if (raiz == NULL) return;
    mostrarInorden(raiz->izquierdo);
    mostrarDato(raiz->dato);
    mostrarInorden(raiz->derecho);
}

void mostrarPostorden(Nodo *raiz) {
    if (raiz == NULL) return;
    mostrarPostorden(raiz->izquierdo);
    mostrarPostorden(raiz->derecho);
    mostrarDato(raiz->dato);
}

int contarContenedores(Nodo *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contarContenedores(raiz->izquierdo) + contarContenedores(raiz->derecho);
}

float calcularPesoTotal(Nodo *raiz) {
    if (raiz == NULL) return 0.0f;
    return raiz->dato.peso + calcularPesoTotal(raiz->izquierdo) + calcularPesoTotal(raiz->derecho);
}

static Nodo *minimoNodo(Nodo *raiz) {
    while (raiz != NULL && raiz->izquierdo != NULL) raiz = raiz->izquierdo;
    return raiz;
}

int eliminarContenedor(Nodo **raiz, int id) {
    if (*raiz == NULL) return 0;
    if (id < (*raiz)->dato.id) return eliminarContenedor(&(*raiz)->izquierdo, id);
    if (id > (*raiz)->dato.id) return eliminarContenedor(&(*raiz)->derecho, id);

    Nodo *temporal = *raiz;
    if (temporal->izquierdo == NULL) {
        *raiz = temporal->derecho;
        free(temporal);
    } else if (temporal->derecho == NULL) {
        *raiz = temporal->izquierdo;
        free(temporal);
    } else {
        Nodo *sucesor = minimoNodo(temporal->derecho);
        temporal->dato = sucesor->dato;
        eliminarContenedor(&temporal->derecho, sucesor->dato.id);
    }
    return 1;
}

void consultarIntervalo(Nodo *raiz, int minimo, int maximo, int *cantidad, float *peso) {
    if (raiz == NULL) return;
    if (raiz->dato.id > minimo) consultarIntervalo(raiz->izquierdo, minimo, maximo, cantidad, peso);
    if (raiz->dato.id >= minimo && raiz->dato.id <= maximo) {
        mostrarDato(raiz->dato);
        (*cantidad)++;
        *peso += raiz->dato.peso;
    }
    if (raiz->dato.id < maximo) consultarIntervalo(raiz->derecho, minimo, maximo, cantidad, peso);
}

Nodo *anteriorId(Nodo *raiz, int id) {
    Nodo *anterior = NULL;
    while (raiz != NULL) {
        if (raiz->dato.id < id) {
            anterior = raiz;
            raiz = raiz->derecho;
        } else raiz = raiz->izquierdo;
    }
    return anterior;
}

Nodo *siguienteId(Nodo *raiz, int id) {
    Nodo *siguiente = NULL;
    while (raiz != NULL) {
        if (raiz->dato.id > id) {
            siguiente = raiz;
            raiz = raiz->izquierdo;
        } else raiz = raiz->derecho;
    }
    return siguiente;
}

void liberarArbol(Nodo *raiz) {
    if (raiz == NULL) return;
    liberarArbol(raiz->izquierdo);
    liberarArbol(raiz->derecho);
    free(raiz);
}
