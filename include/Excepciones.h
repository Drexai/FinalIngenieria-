#ifndef EXCEPCIONES_H
#define EXCEPCIONES_H

#include <exception>
#include <string>

// ============================================================================
// JERARQUÍA DE EXCEPCIONES PROPIAS DEL SISTEMA VETERINARIO
// Basado en el módulo "18 - Excepciones.pdf":
// En lugar de lanzar literales sueltos (char* o int), definimos clases que
// heredan de std::exception para poder capturar errores específicos o generales
// mediante bloques try / catch en orden de mayor a menor especificidad.
// ============================================================================

/**
 * Excepción base del dominio veterinario.
 * Permite capturar cualquier error propio del sistema con catch (const VeterinariaException& e).
 */
class VeterinariaException : public std::exception {
protected:
    std::string mensaje;

public:
    explicit VeterinariaException(const std::string& msg) : mensaje(msg) {}
    virtual ~VeterinariaException() noexcept {}

    const char* what() const noexcept override {
        return mensaje.c_str();
    }
};

/**
 * Se lanza cuando ocurre un error al abrir, leer o escribir un archivo de persistencia.
 */
class ArchivoException : public VeterinariaException {
public:
    explicit ArchivoException(const std::string& msg = "Error al operar con el archivo.")
        : VeterinariaException("[Archivo] " + msg) {}
};

/**
 * Se lanza cuando se intenta registrar un ID o matrícula que ya existe en el sistema.
 */
class IdDuplicadoException : public VeterinariaException {
public:
    explicit IdDuplicadoException(const std::string& msg = "El identificador ya se encuentra registrado.")
        : VeterinariaException("[ID Duplicado] " + msg) {}
};

/**
 * Se lanza ante datos fuera de dominio (edad negativa, fecha imposible, texto vacío, etc.).
 */
class DatoInvalidoException : public VeterinariaException {
public:
    explicit DatoInvalidoException(const std::string& msg = "El dato ingresado no es valido.")
        : VeterinariaException("[Dato Invalido] " + msg) {}
};

/**
 * Se lanza cuando no existe la mascota, veterinario o turno buscado (o está dado de baja).
 */
class EntidadNoEncontradaException : public VeterinariaException {
public:
    explicit EntidadNoEncontradaException(const std::string& msg = "Entidad no encontrada.")
        : VeterinariaException("[No Encontrado] " + msg) {}
};

/**
 * Se lanza al intentar asignar o reprogramar un turno en una fecha/hora ya ocupada
 * para el mismo veterinario o la misma mascota.
 */
class TurnoOcupadoException : public VeterinariaException {
public:
    explicit TurnoOcupadoException(const std::string& msg = "El turno solicitado presenta conflicto de horario.")
        : VeterinariaException("[Turno Ocupado] " + msg) {}
};

#endif // EXCEPCIONES_H
