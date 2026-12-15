#include "../include/ConsolaUI.h"
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

void ConsolaUI::inicializarConsola() {
#ifdef _WIN32
    // Configura UTF-8 para acentos y eñes, y habilita códigos de color ANSI en Windows 10/11
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void ConsolaUI::limpiarPantalla() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        DWORD cells = static_cast<DWORD>(csbi.dwSize.X) * static_cast<DWORD>(csbi.dwSize.Y);
        DWORD written = 0;
        COORD home = {0, 0};
        FillConsoleOutputCharacterA(hOut, ' ', cells, home, &written);
        FillConsoleOutputAttribute(hOut, csbi.wAttributes, cells, home, &written);
        SetConsoleCursorPosition(hOut, home);
        return;
    }
#endif
    std::cout << "\033[2J\033[H";
}

void ConsolaUI::pausar() {
    std::cout << "\n" << Color::GRIS << "Presione ENTER para continuar..." << Color::RESET;
    std::string dummy;
    std::getline(std::cin, dummy);
}

void ConsolaUI::mostrarTitulo(const std::string& titulo) {
    std::cout << Color::CIAN << Color::BOLD;
    std::cout << "==============================================================================\n";
    std::cout << "  " << titulo << "\n";
    std::cout << "==============================================================================\n";
    std::cout << Color::RESET;
}

void ConsolaUI::mostrarSubtitulo(const std::string& subtitulo) {
    std::cout << "\n" << Color::AMARILLO << Color::BOLD << ">> " << subtitulo << Color::RESET << "\n";
    mostrarLinea(78, '-');
}

void ConsolaUI::mostrarLinea(int ancho, char caracter) {
    std::cout << Color::GRIS;
    for (int i = 0; i < ancho; i++) {
        std::cout << caracter;
    }
    std::cout << Color::RESET << "\n";
}

void ConsolaUI::mostrarExito(const std::string& mensaje) {
    std::cout << Color::VERDE << Color::BOLD << "[OK] " << Color::RESET << Color::VERDE << mensaje << Color::RESET << "\n";
}

void ConsolaUI::mostrarError(const std::string& mensaje) {
    std::cout << Color::ROJO << Color::BOLD << "[ERROR] " << Color::RESET << Color::ROJO << mensaje << Color::RESET << "\n";
}

void ConsolaUI::mostrarInfo(const std::string& mensaje) {
    std::cout << Color::CIAN << "[INFO] " << Color::RESET << mensaje << "\n";
}

void ConsolaUI::mostrarAdvertencia(const std::string& mensaje) {
    std::cout << Color::AMARILLO << "[AVISO] " << Color::RESET << mensaje << "\n";
}

std::string ConsolaUI::truncar(const std::string& texto, size_t maxAncho) {
    if (texto.size() <= maxAncho) {
        return texto;
    }
    if (maxAncho <= 3) {
        return texto.substr(0, maxAncho);
    }
    return texto.substr(0, maxAncho - 3) + "...";
}
