#ifndef REPOSITORIO_ARCHIVO_H
#define REPOSITORIO_ARCHIVO_H

#include "ListaEnlazada.h"
#include "Excepciones.h"
#include "Validador.h"
#include <fstream>
#include <string>

// ============================================================================
// TEMPLATE DE CLASE: MANEJADOR GENÉRICO DE PERSISTENCIA EN ARCHIVOS
// Reutilizado para Mascota, Veterinario y Turno.
// Contrato esperado del tipo T:
//   - std::string T::serializar() const
//   - static T T::deserializar(const std::string& linea)
// ============================================================================

template <typename T>
class RepositorioArchivo {
private:
    std::string rutaArchivo;

public:
    explicit RepositorioArchivo(const std::string& ruta) : rutaArchivo(ruta) {}

    std::string getRuta() const {
        return rutaArchivo;
    }

    void guardar(const ListaEnlazada<T>& lista) const {
        std::ofstream archivo(rutaArchivo.c_str(), std::ios::trunc);
        if (!archivo.is_open()) {
            throw ArchivoException("No se pudo abrir para escritura: " + rutaArchivo);
        }

        NodoLista<T>* actual = lista.getCabeza();
        while (actual != nullptr) {
            archivo << actual->dato.serializar() << "\n";
            if (archivo.fail()) {
                throw ArchivoException("Error al escribir registro en: " + rutaArchivo);
            }
            actual = actual->siguiente;
        }
        archivo.close();
    }

    void cargar(ListaEnlazada<T>& lista) const {
        lista.limpiar();
        std::ifstream archivo(rutaArchivo.c_str());
        if (!archivo.is_open()) {
            throw ArchivoException("No existe o no se pudo abrir el archivo: " + rutaArchivo);
        }

        std::string linea;
        while (std::getline(archivo, linea)) {
            linea = Validador::recortar(linea);
            if (linea.empty() || linea[0] == '#') {
                continue; // Permite líneas vacías o comentarios en archivos de datos
            }
            T elemento = T::deserializar(linea);
            lista.agregarAlFinal(elemento);
        }
        archivo.close();
    }
};

#endif // REPOSITORIO_ARCHIVO_H
