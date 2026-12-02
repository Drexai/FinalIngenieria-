#ifndef LISTA_ENLAZADA_H
#define LISTA_ENLAZADA_H

#include "Excepciones.h"

// ============================================================================
// ESTRUCTURA DE DATOS PROPIA: LISTA ENLAZADA GENÉRICA (TEMPLATE DE CLASE)
// Basada en "7 - Listas.pdf" y "17 - Templates de clases.pdf".
// Reemplaza el uso de contenedores STL (vector/list) implementando nodos
// enlazados dinámicamente con gestión explícita de memoria (new / delete).
// ============================================================================

template <typename T>
struct NodoLista {
    T dato;
    NodoLista<T>* siguiente;

    explicit NodoLista(const T& d) : dato(d), siguiente(nullptr) {}
};

template <typename T>
class ListaEnlazada {
private:
    NodoLista<T>* cabeza;
    NodoLista<T>* cola;
    int cantidad;

public:
    ListaEnlazada() : cabeza(nullptr), cola(nullptr), cantidad(0) {}

    // Constructor de copia (regla de tres: evita copias superficiales de punteros)
    ListaEnlazada(const ListaEnlazada<T>& otra) : cabeza(nullptr), cola(nullptr), cantidad(0) {
        NodoLista<T>* actual = otra.cabeza;
        while (actual != nullptr) {
            agregarAlFinal(actual->dato);
            actual = actual->siguiente;
        }
    }

    // Operador de asignación
    ListaEnlazada<T>& operator=(const ListaEnlazada<T>& otra) {
        if (this != &otra) {
            limpiar();
            NodoLista<T>* actual = otra.cabeza;
            while (actual != nullptr) {
                agregarAlFinal(actual->dato);
                actual = actual->siguiente;
            }
        }
        return *this;
    }

    // Destructor: libera todos los nodos reservados dinámicamente
    ~ListaEnlazada() {
        limpiar();
    }

    bool estaVacia() const {
        return cabeza == nullptr;
    }

    int tamanio() const {
        return cantidad;
    }

    NodoLista<T>* getCabeza() const {
        return cabeza;
    }

    void agregarAlFinal(const T& elemento) {
        NodoLista<T>* nuevo = new NodoLista<T>(elemento);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
        } else {
            cola->siguiente = nuevo;
            cola = nuevo;
        }
        cantidad++;
    }

    // Elimina el primer nodo cuya posición coincida con el índice indicado
    void eliminarEn(int indice) {
        if (indice < 0 || indice >= cantidad) {
            throw DatoInvalidoException("Indice de lista fuera de rango.");
        }
        NodoLista<T>* aBorrar = nullptr;
        if (indice == 0) {
            aBorrar = cabeza;
            cabeza = cabeza->siguiente;
            if (cabeza == nullptr) {
                cola = nullptr;
            }
        } else {
            NodoLista<T>* anterior = cabeza;
            for (int i = 0; i < indice - 1; i++) {
                anterior = anterior->siguiente;
            }
            aBorrar = anterior->siguiente;
            anterior->siguiente = aBorrar->siguiente;
            if (aBorrar == cola) {
                cola = anterior;
            }
        }
        delete aBorrar;
        cantidad--;
    }

    T& obtener(int indice) {
        if (indice < 0 || indice >= cantidad) {
            throw DatoInvalidoException("Indice de lista fuera de rango.");
        }
        NodoLista<T>* actual = cabeza;
        for (int i = 0; i < indice; i++) {
            actual = actual->siguiente;
        }
        return actual->dato;
    }

    const T& obtener(int indice) const {
        if (indice < 0 || indice >= cantidad) {
            throw DatoInvalidoException("Indice de lista fuera de rango.");
        }
        NodoLista<T>* actual = cabeza;
        for (int i = 0; i < indice; i++) {
            actual = actual->siguiente;
        }
        return actual->dato;
    }

    void limpiar() {
        NodoLista<T>* actual = cabeza;
        while (actual != nullptr) {
            NodoLista<T>* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        cabeza = nullptr;
        cola = nullptr;
        cantidad = 0;
    }
};

// ============================================================================
// FUNCIONES TEMPLATE REUTILIZABLES (basadas en "16 - Templates.pdf")
// Permiten buscar por ID o calcular el próximo ID autoincremental sobre
// cualquier entidad que implemente getId() sin duplicar código.
// ============================================================================

template <typename T>
T* buscarElementoPorId(ListaEnlazada<T>& lista, int id) {
    NodoLista<T>* actual = lista.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getId() == id) {
            return &(actual->dato);
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

template <typename T>
const T* buscarElementoPorIdConst(const ListaEnlazada<T>& lista, int id) {
    NodoLista<T>* actual = lista.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getId() == id) {
            return &(actual->dato);
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

template <typename T>
int calcularSiguienteId(const ListaEnlazada<T>& lista) {
    int maxId = 0;
    NodoLista<T>* actual = lista.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getId() > maxId) {
            maxId = actual->dato.getId();
        }
        actual = actual->siguiente;
    }
    return maxId + 1;
}

#endif // LISTA_ENLAZADA_H
