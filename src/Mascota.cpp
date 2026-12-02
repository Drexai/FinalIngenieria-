#include "../include/Mascota.h"
#include "../include/Excepciones.h"
#include "../include/Validador.h"
#include <sstream>
#include <cstdlib>

int Mascota::instanciasEnMemoria = 0;

Mascota::Mascota()
    : id(0), nombre(""), especie(""), raza(""), edad(0),
      nombreDuenio(""), telefonoDuenio(""), activo(true) {
    instanciasEnMemoria++;
}

Mascota::Mascota(int id, const std::string& nombre, const std::string& especie,
                 const std::string& raza, int edad, const std::string& nombreDuenio,
                 const std::string& telefonoDuenio, bool activo)
    : activo(activo) {
    // Se asigna mediante setters para garantizar la validación de todas las reglas.
    setId(id);
    setNombre(nombre);
    setEspecie(especie);
    setRaza(raza);
    setEdad(edad);
    setNombreDuenio(nombreDuenio);
    setTelefonoDuenio(telefonoDuenio);
    instanciasEnMemoria++;
}

Mascota::Mascota(const Mascota& otra)
    : id(otra.id), nombre(otra.nombre), especie(otra.especie), raza(otra.raza),
      edad(otra.edad), nombreDuenio(otra.nombreDuenio),
      telefonoDuenio(otra.telefonoDuenio), activo(otra.activo) {
    instanciasEnMemoria++;
}

Mascota::~Mascota() {
    instanciasEnMemoria--;
}

int Mascota::getId() const { return id; }
std::string Mascota::getNombre() const { return nombre; }
std::string Mascota::getEspecie() const { return especie; }
std::string Mascota::getRaza() const { return raza; }
int Mascota::getEdad() const { return edad; }
std::string Mascota::getNombreDuenio() const { return nombreDuenio; }
std::string Mascota::getTelefonoDuenio() const { return telefonoDuenio; }
bool Mascota::isActivo() const { return activo; }
int Mascota::getInstanciasEnMemoria() { return instanciasEnMemoria; }

void Mascota::setId(int id) {
    if (id <= 0) {
        throw DatoInvalidoException("El ID de la mascota debe ser mayor a 0.");
    }
    this->id = id;
}

void Mascota::setNombre(const std::string& nombre) {
    if (!Validador::esTextoValido(nombre)) {
        throw DatoInvalidoException("El nombre de la mascota no puede estar vacio.");
    }
    this->nombre = Validador::recortar(nombre);
}

void Mascota::setEspecie(const std::string& especie) {
    if (!Validador::esTextoValido(especie)) {
        throw DatoInvalidoException("La especie no puede estar vacia.");
    }
    this->especie = Validador::recortar(especie);
}

void Mascota::setRaza(const std::string& raza) {
    if (!Validador::esTextoValido(raza)) {
        throw DatoInvalidoException("La raza no puede estar vacia.");
    }
    this->raza = Validador::recortar(raza);
}

void Mascota::setEdad(int edad) {
    if (edad < 0 || edad > 50) {
        throw DatoInvalidoException("La edad de la mascota debe estar entre 0 y 50 anios.");
    }
    this->edad = edad;
}

void Mascota::setNombreDuenio(const std::string& nombreDuenio) {
    if (!Validador::esTextoValido(nombreDuenio)) {
        throw DatoInvalidoException("El nombre del duenio no puede estar vacio.");
    }
    this->nombreDuenio = Validador::recortar(nombreDuenio);
}

void Mascota::setTelefonoDuenio(const std::string& telefonoDuenio) {
    if (!Validador::esTelefonoValido(telefonoDuenio)) {
        throw DatoInvalidoException("El telefono del duenio tiene formato invalido.");
    }
    this->telefonoDuenio = Validador::recortar(telefonoDuenio);
}

void Mascota::setActivo(bool activo) {
    this->activo = activo;
}

std::string Mascota::serializar() const {
    std::ostringstream oss;
    oss << id << "|"
        << nombre << "|"
        << especie << "|"
        << raza << "|"
        << edad << "|"
        << nombreDuenio << "|"
        << telefonoDuenio << "|"
        << (activo ? "1" : "0");
    return oss.str();
}

Mascota Mascota::deserializar(const std::string& linea) {
    std::istringstream iss(linea);
    std::string campos[8];
    for (int i = 0; i < 8; i++) {
        if (!std::getline(iss, campos[i], '|')) {
            throw ArchivoException("Registro de mascota corrupto o incompleto: " + linea);
        }
    }
    if (!Validador::esEntero(campos[0]) || !Validador::esEntero(campos[4])) {
        throw ArchivoException("ID o edad invalida en archivo de mascotas.");
    }
    int idLeido = std::atoi(campos[0].c_str());
    int edadLeida = std::atoi(campos[4].c_str());
    bool activoLeido = (Validador::recortar(campos[7]) == "1");

    return Mascota(idLeido, campos[1], campos[2], campos[3],
                   edadLeida, campos[5], campos[6], activoLeido);
}

bool Mascota::operator==(const Mascota& otra) const {
    return this->id == otra.id;
}

std::ostream& operator<<(std::ostream& os, const Mascota& m) {
    os << "ID #" << m.id << " | " << m.nombre
       << " (" << m.especie << " - " << m.raza << ", " << m.edad << " anios)"
       << " | Duenio: " << m.nombreDuenio << " (" << m.telefonoDuenio << ")"
       << " | Estado: " << (m.activo ? "Activo" : "Baja");
    return os;
}
