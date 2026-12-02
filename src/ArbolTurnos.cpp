#include "../include/ArbolTurnos.h"
#include "../include/Excepciones.h"
#include "../include/Validador.h"

ArbolTurnos::ArbolTurnos() : raiz(nullptr) {}

ArbolTurnos::~ArbolTurnos() {
    liberarRecursivo(raiz);
    raiz = nullptr;
}

NodoArbolTurno* ArbolTurnos::insertarRecursivo(NodoArbolTurno* nodo, const Turno& t) {
    if (nodo == nullptr) {
        return new NodoArbolTurno(t);
    }
    // Usa Turno::operator< (orden cronológico: 1ro fecha -> 2do hora -> 3ro id)
    if (t < nodo->dato) {
        nodo->izquierda = insertarRecursivo(nodo->izquierda, t);
    } else if (nodo->dato < t) {
        nodo->derecha = insertarRecursivo(nodo->derecha, t);
    } else {
        // Si ya existe el mismo turno, actualiza sus datos
        nodo->dato = t;
    }
    return nodo;
}

void ArbolTurnos::inOrdenRecursivo(NodoArbolTurno* nodo, ListaEnlazada<Turno>& salida) const {
    if (nodo == nullptr) return; // Caso base de la recursión
    inOrdenRecursivo(nodo->izquierda, salida);
    salida.agregarAlFinal(nodo->dato);
    inOrdenRecursivo(nodo->derecha, salida);
}

void ArbolTurnos::preOrdenGuardarRecursivo(NodoArbolTurno* nodo, std::ofstream& archivo) const {
    if (nodo == nullptr) return;
    // PreOrden: Raíz -> Izquierda -> Derecha permite reconstruir exactamente
    // la misma estructura del ABB al volver a insertar en ese orden.
    archivo << nodo->dato.serializar() << "\n";
    preOrdenGuardarRecursivo(nodo->izquierda, archivo);
    preOrdenGuardarRecursivo(nodo->derecha, archivo);
}

void ArbolTurnos::filtrarPorFechaRecursivo(NodoArbolTurno* nodo, const std::string& fecha,
                                           ListaEnlazada<Turno>& salida) const {
    if (nodo == nullptr) return;

    // Poda de ramas aprovechando la propiedad del ABB:
    // Si la fecha buscada es menor que la del nodo actual, solo puede estar a la izquierda
    // (o igual); si es mayor, solo a la derecha.
    if (fecha <= nodo->dato.getFecha()) {
        filtrarPorFechaRecursivo(nodo->izquierda, fecha, salida);
    }
    if (nodo->dato.getFecha() == fecha) {
        salida.agregarAlFinal(nodo->dato);
    }
    if (fecha >= nodo->dato.getFecha()) {
        filtrarPorFechaRecursivo(nodo->derecha, fecha, salida);
    }
}

const Turno* ArbolTurnos::buscarPorIdRecursivo(NodoArbolTurno* nodo, int id) const {
    if (nodo == nullptr) return nullptr;
    if (nodo->dato.getId() == id) {
        return &(nodo->dato);
    }
    const Turno* izq = buscarPorIdRecursivo(nodo->izquierda, id);
    if (izq != nullptr) return izq;
    return buscarPorIdRecursivo(nodo->derecha, id);
}

int ArbolTurnos::contarPorEstadoRecursivo(NodoArbolTurno* nodo, const std::string& estado) const {
    if (nodo == nullptr) return 0;
    int coincide = (nodo->dato.getEstado() == estado) ? 1 : 0;
    return coincide
         + contarPorEstadoRecursivo(nodo->izquierda, estado)
         + contarPorEstadoRecursivo(nodo->derecha, estado);
}

int ArbolTurnos::contarNodosRecursivo(NodoArbolTurno* nodo) const {
    if (nodo == nullptr) return 0;
    return 1 + contarNodosRecursivo(nodo->izquierda) + contarNodosRecursivo(nodo->derecha);
}

int ArbolTurnos::alturaRecursiva(NodoArbolTurno* nodo) const {
    if (nodo == nullptr) return 0;
    int altIzq = alturaRecursiva(nodo->izquierda);
    int altDer = alturaRecursiva(nodo->derecha);
    return 1 + (altIzq > altDer ? altIzq : altDer);
}

void ArbolTurnos::liberarRecursivo(NodoArbolTurno* nodo) {
    if (nodo == nullptr) return;
    liberarRecursivo(nodo->izquierda);
    liberarRecursivo(nodo->derecha);
    delete nodo;
}

void ArbolTurnos::insertar(const Turno& t) {
    raiz = insertarRecursivo(raiz, t);
}

void ArbolTurnos::limpiar() {
    liberarRecursivo(raiz);
    raiz = nullptr;
}

void ArbolTurnos::reconstruirDesdeLista(const ListaEnlazada<Turno>& turnos) {
    limpiar();
    NodoLista<Turno>* actual = turnos.getCabeza();
    while (actual != nullptr) {
        insertar(actual->dato);
        actual = actual->siguiente;
    }
}

void ArbolTurnos::obtenerOrdenados(ListaEnlazada<Turno>& salida) const {
    salida.limpiar();
    inOrdenRecursivo(raiz, salida);
}

void ArbolTurnos::obtenerPorFecha(const std::string& fecha, ListaEnlazada<Turno>& salida) const {
    salida.limpiar();
    filtrarPorFechaRecursivo(raiz, fecha, salida);
}

const Turno* ArbolTurnos::buscarPorId(int id) const {
    return buscarPorIdRecursivo(raiz, id);
}

int ArbolTurnos::contarPorEstado(const std::string& estado) const {
    return contarPorEstadoRecursivo(raiz, estado);
}

int ArbolTurnos::totalNodos() const {
    return contarNodosRecursivo(raiz);
}

int ArbolTurnos::altura() const {
    return alturaRecursiva(raiz);
}

void ArbolTurnos::guardarEstructura(const std::string& ruta) const {
    std::ofstream archivo(ruta.c_str(), std::ios::trunc);
    if (!archivo.is_open()) {
        throw ArchivoException("No se pudo guardar la estructura ABB en: " + ruta);
    }
    preOrdenGuardarRecursivo(raiz, archivo);
    archivo.close();
}

bool ArbolTurnos::cargarEstructura(const std::string& ruta) {
    std::ifstream archivo(ruta.c_str());
    if (!archivo.is_open()) {
        return false;
    }
    limpiar();
    std::string linea;
    while (std::getline(archivo, linea)) {
        linea = Validador::recortar(linea);
        if (linea.empty() || linea[0] == '#') continue;
        Turno t = Turno::deserializar(linea);
        insertar(t);
    }
    archivo.close();
    return true;
}
