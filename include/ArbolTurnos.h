#ifndef ARBOL_TURNOS_H
#define ARBOL_TURNOS_H

#include "Turno.h"
#include "ListaEnlazada.h"
#include <string>
#include <fstream>

// ============================================================================
// ESTRUCTURA DE DATOS: ÁRBOL BINARIO DE BÚSQUEDA (ABB) DE TURNOS
// Basado en "9 - Arboles.pdf" y "8 - Recursion.pdf".
// Justificación:
//   Mantiene los turnos ordenados cronológicamente (fecha + hora + id usando
//   la sobrecarga Turno::operator<).
//   Permite:
//   - Listado cronológico automático mediante recorrido InOrden recursivo.
//   - Búsqueda rápida por fecha o por ID mediante recorridos recursivos.
//   - Cálculo recursivo de estadísticas (cantidad por estado y altura del ABB).
//   - Persistencia de la estructura completa en PreOrden para reconstruir la
//     misma topología de nodos al iniciar el programa.
// ============================================================================

struct NodoArbolTurno {
    Turno dato;
    NodoArbolTurno* izquierda;
    NodoArbolTurno* derecha;

    explicit NodoArbolTurno(const Turno& t)
        : dato(t), izquierda(nullptr), derecha(nullptr) {}
};

class ArbolTurnos {
private:
    NodoArbolTurno* raiz;

    // Métodos auxiliares recursivos privados
    NodoArbolTurno* insertarRecursivo(NodoArbolTurno* nodo, const Turno& t);
    void inOrdenRecursivo(NodoArbolTurno* nodo, ListaEnlazada<Turno>& salida) const;
    void preOrdenGuardarRecursivo(NodoArbolTurno* nodo, std::ofstream& archivo) const;
    void filtrarPorFechaRecursivo(NodoArbolTurno* nodo, const std::string& fecha,
                                  ListaEnlazada<Turno>& salida) const;
    const Turno* buscarPorIdRecursivo(NodoArbolTurno* nodo, int id) const;
    int contarPorEstadoRecursivo(NodoArbolTurno* nodo, const std::string& estado) const;
    int contarNodosRecursivo(NodoArbolTurno* nodo) const;
    int alturaRecursiva(NodoArbolTurno* nodo) const;
    void liberarRecursivo(NodoArbolTurno* nodo);

public:
    ArbolTurnos();
    ~ArbolTurnos();

    // Evita copias accidentales de punteros del árbol
    ArbolTurnos(const ArbolTurnos&) = delete;
    ArbolTurnos& operator=(const ArbolTurnos&) = delete;

    void insertar(const Turno& t);
    void limpiar();
    void reconstruirDesdeLista(const ListaEnlazada<Turno>& turnos);

    // Consultas y reportes basados en recursión
    void obtenerOrdenados(ListaEnlazada<Turno>& salida) const;
    void obtenerPorFecha(const std::string& fecha, ListaEnlazada<Turno>& salida) const;
    const Turno* buscarPorId(int id) const;
    int contarPorEstado(const std::string& estado) const;
    int totalNodos() const;
    int altura() const;

    // Persistencia de la estructura del árbol (recorrido PreOrden)
    void guardarEstructura(const std::string& ruta) const;
    bool cargarEstructura(const std::string& ruta);
};

#endif // ARBOL_TURNOS_H
