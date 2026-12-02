#ifndef SISTEMA_VETERINARIA_H
#define SISTEMA_VETERINARIA_H

#include "Mascota.h"
#include "Veterinario.h"
#include "Turno.h"
#include "ListaEnlazada.h"
#include "RepositorioArchivo.h"
#include "ArbolTurnos.h"
#include <string>

// ============================================================================
// CONTROLADOR PRINCIPAL DEL SISTEMA: SistemaVeterinaria
// Coordina las entidades (Mascota, Veterinario), la relación (Turno),
// la persistencia genérica (RepositorioArchivo<T>), la estructura en memoria
// (ListaEnlazada<T> + ArbolTurnos) y todas las reglas de negocio.
// ============================================================================

class SistemaVeterinaria {
private:
    ListaEnlazada<Mascota> mascotas;
    ListaEnlazada<Veterinario> veterinarios;
    ListaEnlazada<Turno> turnos;
    ArbolTurnos arbolTurnos;

    RepositorioArchivo<Mascota> repoMascotas;
    RepositorioArchivo<Veterinario> repoVeterinarios;
    RepositorioArchivo<Turno> repoTurnos;
    std::string rutaArbolTurnos;

    // Métodos auxiliares internos
    void guardarMascotas();
    void guardarVeterinarios();
    void guardarTurnosYArbol();
    void validarDisponibilidadTurno(const Turno& candidato) const;
    bool existeMatricula(const std::string& matricula, int idExcluir = -1) const;
    std::string obtenerNombreMascota(int idMascota) const;
    std::string obtenerNombreVeterinario(int idVeterinario) const;

    void imprimirTablaMascotas(const ListaEnlazada<Mascota>& lista, bool incluirBajas) const;
    void imprimirTablaVeterinarios(const ListaEnlazada<Veterinario>& lista, bool incluirBajas) const;
    void imprimirTablaTurnos(const ListaEnlazada<Turno>& lista) const;

public:
    SistemaVeterinaria(const std::string& dirDatos = "data");
    ~SistemaVeterinaria();

    // Persistencia inicial y final
    void inicializarSistema();
    void guardarTodo();

    // --- ABML / CRUD Mascotas ---
    void altaMascota();
    void bajaLogicaMascota();
    void reactivarMascota();
    void modificarMascota();
    void listarMascotas(bool incluirBajas) const;
    void consultarMascota() const;

    // --- ABML / CRUD Veterinarios ---
    void altaVeterinario();
    void bajaLogicaVeterinario();
    void reactivarVeterinario();
    void modificarVeterinario();
    void listarVeterinarios(bool incluirBajas) const;
    void consultarVeterinario() const;

    // --- ABML / CRUD Turnos + Reglas de negocio ---
    void asignarTurno();
    void cancelarTurno();
    void marcarTurnoAtendido();
    void eliminarTurnoFisico();
    void reprogramarTurno();
    void listarTurnosCronologicos() const;
    void consultarTurno() const;

    // --- Reportes y Estadísticas ---
    void reporteTurnosPorFecha() const;
    void reporteTurnosPorMascota() const;
    void reporteTurnosPorVeterinario() const;
    void mostrarEstadisticasGenerales() const;
};

#endif // SISTEMA_VETERINARIA_H
