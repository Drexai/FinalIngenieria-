#ifndef VALIDADOR_H
#define VALIDADOR_H

#include <string>

// ============================================================================
// MÓDULO VALIDADOR DE ENTRADAS Y FORMATOS
// Centraliza la lectura segura desde consola (std::getline) y las validaciones
// de tipos, rangos, fechas reales (incluyendo bisiestos) y horarios.
// Evita que std::cin quede en estado de error ante letras en campos numéricos.
// ============================================================================

class Validador {
public:
    // Elimina espacios al inicio y al final de una cadena.
    static std::string recortar(const std::string& texto);

    // Convierte un texto a minúsculas para búsquedas insensibles a mayúsculas.
    static std::string aMinusculas(const std::string& texto);

    // Validaciones de formato (retornan true/false).
    static bool esEntero(const std::string& texto);
    static bool esTextoValido(const std::string& texto);
    static bool esBisiesto(int anio);
    static int diasDelMes(int mes, int anio);
    static bool esFechaValida(const std::string& fecha); // Formato AAAA-MM-DD
    static bool esHoraValida(const std::string& hora);   // Formato HH:MM (00:00 a 23:59)
    static bool esTelefonoValido(const std::string& telefono);

    // Lectura robusta desde consola (repite hasta recibir entrada válida).
    static int leerEntero(const std::string& etiqueta, int minimo, int maximo);
    static std::string leerTextoNoVacio(const std::string& etiqueta);
    static std::string leerTextoOpcional(const std::string& etiqueta, const std::string& valorActual);
    static std::string leerFecha(const std::string& etiqueta);
    static std::string leerHora(const std::string& etiqueta);
    static std::string leerTelefono(const std::string& etiqueta);
    static bool leerConfirmacion(const std::string& pregunta);
};

#endif // VALIDADOR_H
