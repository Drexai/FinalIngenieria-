#include "../include/Validador.h"
#include <iostream>
#include <cctype>
#include <cstdlib>

std::string Validador::recortar(const std::string& texto) {
    size_t inicio = 0;
    while (inicio < texto.size() && std::isspace(static_cast<unsigned char>(texto[inicio]))) {
        inicio++;
    }
    size_t fin = texto.size();
    while (fin > inicio && std::isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        fin--;
    }
    return texto.substr(inicio, fin - inicio);
}

std::string Validador::aMinusculas(const std::string& texto) {
    std::string resultado = texto;
    for (size_t i = 0; i < resultado.size(); i++) {
        resultado[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(resultado[i])));
    }
    return resultado;
}

bool Validador::esEntero(const std::string& texto) {
    std::string limpio = recortar(texto);
    if (limpio.empty()) {
        return false;
    }
    size_t inicio = 0;
    if (limpio[0] == '-' || limpio[0] == '+') {
        if (limpio.size() == 1) {
            return false;
        }
        inicio = 1;
    }
    for (size_t i = inicio; i < limpio.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(limpio[i]))) {
            return false;
        }
    }
    return true;
}

bool Validador::esTextoValido(const std::string& texto) {
    std::string limpio = recortar(texto);
    if (limpio.empty()) {
        return false;
    }
    // Se prohíbe el separador '|' porque se utiliza como delimitador en archivos de texto.
    if (limpio.find('|') != std::string::npos) {
        return false;
    }
    return true;
}

bool Validador::esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

int Validador::diasDelMes(int mes, int anio) {
    switch (mes) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return esBisiesto(anio) ? 29 : 28;
        default:
            return 0;
    }
}

bool Validador::esFechaValida(const std::string& fecha) {
    // Formato estricto AAAA-MM-DD (10 caracteres), lo que además permite
    // comparar y ordenar fechas cronológicamente de forma lexicográfica en el ABB.
    std::string f = recortar(fecha);
    if (f.size() != 10 || f[4] != '-' || f[7] != '-') {
        return false;
    }
    for (size_t i = 0; i < f.size(); i++) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(f[i]))) {
            return false;
        }
    }
    int anio = std::atoi(f.substr(0, 4).c_str());
    int mes = std::atoi(f.substr(5, 2).c_str());
    int dia = std::atoi(f.substr(8, 2).c_str());

    if (anio < 1900 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;
    int maxDia = diasDelMes(mes, anio);
    return (dia >= 1 && dia <= maxDia);
}

bool Validador::esHoraValida(const std::string& hora) {
    // Formato estricto HH:MM (5 caracteres), rango 00:00 a 23:59.
    std::string h = recortar(hora);
    if (h.size() != 5 || h[2] != ':') {
        return false;
    }
    if (!std::isdigit(static_cast<unsigned char>(h[0])) ||
        !std::isdigit(static_cast<unsigned char>(h[1])) ||
        !std::isdigit(static_cast<unsigned char>(h[3])) ||
        !std::isdigit(static_cast<unsigned char>(h[4]))) {
        return false;
    }
    int hh = std::atoi(h.substr(0, 2).c_str());
    int mm = std::atoi(h.substr(3, 2).c_str());
    return (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59);
}

bool Validador::esTelefonoValido(const std::string& telefono) {
    std::string t = recortar(telefono);
    if (t.size() < 6 || t.size() > 20 || t.find('|') != std::string::npos) {
        return false;
    }
    int digitos = 0;
    for (size_t i = 0; i < t.size(); i++) {
        unsigned char c = static_cast<unsigned char>(t[i]);
        if (std::isdigit(c)) {
            digitos++;
        } else if (c != ' ' && c != '-' && c != '+' && c != '(' && c != ')') {
            return false;
        }
    }
    return digitos >= 6;
}

int Validador::leerEntero(const std::string& etiqueta, int minimo, int maximo) {
    std::string linea;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return minimo;
        }
        linea = recortar(linea);
        if (!esEntero(linea)) {
            std::cout << "  [!] Entrada invalida. Ingrese un numero entero.\n";
            continue;
        }
        long valor = std::atol(linea.c_str());
        if (valor < minimo || valor > maximo) {
            std::cout << "  [!] El valor debe estar entre " << minimo << " y " << maximo << ".\n";
            continue;
        }
        return static_cast<int>(valor);
    }
}

std::string Validador::leerTextoNoVacio(const std::string& etiqueta) {
    std::string linea;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return "";
        }
        linea = recortar(linea);
        if (!esTextoValido(linea)) {
            std::cout << "  [!] El campo no puede estar vacio ni contener el caracter '|'.\n";
            continue;
        }
        return linea;
    }
}

std::string Validador::leerTextoOpcional(const std::string& etiqueta, const std::string& valorActual) {
    std::string linea;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return valorActual;
        }
        linea = recortar(linea);
        if (linea.empty()) {
            return valorActual;
        }
        if (linea.find('|') != std::string::npos) {
            std::cout << "  [!] El texto no puede contener el caracter '|'.\n";
            continue;
        }
        return linea;
    }
}

std::string Validador::leerFecha(const std::string& etiqueta) {
    std::string linea;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return "2026-01-01";
        }
        linea = recortar(linea);
        if (!esFechaValida(linea)) {
            std::cout << "  [!] Fecha invalida. Use formato AAAA-MM-DD (ej. 2026-12-15) con dia y mes reales.\n";
            continue;
        }
        return linea;
    }
}

std::string Validador::leerHora(const std::string& etiqueta) {
    std::string linea;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return "09:00";
        }
        linea = recortar(linea);
        if (!esHoraValida(linea)) {
            std::cout << "  [!] Hora invalida. Use formato HH:MM en 24hs (ej. 09:30 o 16:45).\n";
            continue;
        }
        return linea;
    }
}

std::string Validador::leerTelefono(const std::string& etiqueta) {
    std::string linea;
    while (true) {
        std::cout << etiqueta;
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return "000000";
        }
        linea = recortar(linea);
        if (!esTelefonoValido(linea)) {
            std::cout << "  [!] Telefono invalido. Debe tener al menos 6 digitos y solo numeros, +, -, espacios.\n";
            continue;
        }
        return linea;
    }
}

bool Validador::leerConfirmacion(const std::string& pregunta) {
    std::string linea;
    while (true) {
        std::cout << pregunta << " (s/n): ";
        if (!std::getline(std::cin, linea)) {
            std::cin.clear();
            return false;
        }
        linea = aMinusculas(recortar(linea));
        if (linea == "s" || linea == "si") return true;
        if (linea == "n" || linea == "no") return false;
        std::cout << "  [!] Responda 's' para si o 'n' para no.\n";
    }
}
