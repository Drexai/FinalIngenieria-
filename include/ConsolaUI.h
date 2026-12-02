#ifndef CONSOLA_UI_H
#define CONSOLA_UI_H

#include <string>

// ============================================================================
// UTILIDADES DE INTERFAZ DE CONSOLA (COLORES ANSI, TABLAS, LIMPIEZA)
// Centraliza la presentación visual para mantener el código de negocio limpio.
// ============================================================================

namespace Color {
    const std::string RESET   = "\033[0m";
    const std::string BOLD    = "\033[1m";
    const std::string ROJO    = "\033[31m";
    const std::string VERDE   = "\033[32m";
    const std::string AMARILLO= "\033[33m";
    const std::string AZUL    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CIAN    = "\033[36m";
    const std::string GRIS    = "\033[90m";
}

class ConsolaUI {
public:
    static void inicializarConsola();
    static void limpiarPantalla();
    static void pausar();
    static void mostrarTitulo(const std::string& titulo);
    static void mostrarSubtitulo(const std::string& subtitulo);
    static void mostrarLinea(int ancho = 78, char caracter = '-');
    static void mostrarExito(const std::string& mensaje);
    static void mostrarError(const std::string& mensaje);
    static void mostrarInfo(const std::string& mensaje);
    static void mostrarAdvertencia(const std::string& mensaje);
    static std::string truncar(const std::string& texto, size_t maxAncho);
};

#endif // CONSOLA_UI_H
