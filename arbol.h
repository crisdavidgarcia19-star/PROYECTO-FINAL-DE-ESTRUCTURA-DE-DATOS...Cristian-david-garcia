#ifndef ARBOL_H
#define ARBOL_H

typedef struct Contenedor {
    int id;
    float peso;
    char destino[50];
    int estado;
} Contenedor;

typedef struct Nodo {
    Contenedor dato;
    struct Nodo *izquierdo;
    struct Nodo *derecho;
} Nodo;

int generarIdUnico(Nodo *raiz);
int existeId(Nodo *raiz, int id);
int insertarContenedor(Nodo **raiz, Contenedor contenedor);
Nodo *buscarContenedor(Nodo *raiz, int id);
int actualizarEstado(Nodo *raiz, int id, int estado);
void mostrarPreorden(Nodo *raiz);
void mostrarInorden(Nodo *raiz);
void mostrarPostorden(Nodo *raiz);
int contarContenedores(Nodo *raiz);
float calcularPesoTotal(Nodo *raiz);
int eliminarContenedor(Nodo **raiz, int id);
void consultarIntervalo(Nodo *raiz, int minimo, int maximo, int *cantidad, float *peso);
Nodo *anteriorId(Nodo *raiz, int id);
Nodo *siguienteId(Nodo *raiz, int id);
void liberarArbol(Nodo *raiz);
const char *nombreEstado(int estado);

#endif
