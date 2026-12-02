#include "../include/Veterinario.h"
#include "../include/Excepciones.h"
#include "../include/Validador.h"
#include <sstream>
#include <cstdlib>

int Veterinario::instanciasEnMemoria = 0;

Veterinario::Veterinario()
    : id(0), matricula(""), nombre(""), especialidad(""), telefono(""), activo(true) {
    instanciasEnMemoria++;
}

Veterinario::Veterinario(int id, const std::string& matricula, const std::string& nombre,
                         const std::string& especialidad, const std::string& telefono,
                         bool activo)
    : activo(activo) {
    setId(id);
    setMatricula(matricula);
    setNombre(nombre);
    setEspecialidad(especialidad);
    setTelefono(telefono);
    instanciasEnMemoria++;
}

Veterinario::Veterinario(const Veterinario& otro)
    : id(otro.id), matricula(otro.matricula), nombre(otro.nombre),
      especialidad(otro.especialidad), telefono(otro.telefono), activo(otro.activo) {
    instanciasEnMemoria++;
}

Veterinario::~Veterinario() {
    instanciasEnMemoria--;
}

int Veterinario::getId() const { return id; }
std::string Veterinario::getMatricula() const { return matricula; }
std::string Veterinario::getNombre() const { return nombre; }
std::string Veterinario::getEspecialidad() const { return especialidad; }
std::string Veterinario::getTelefono() const { return telefono; }
bool Veterinario::isActivo() const { return activo; }
int Veterinario::getInstanciasEnMemoria() { return instanciasEnMemoria; }

void Veterinario::setId(int id) {
    if (id <= 0) {
        throw DatoInvalidoException("El ID del veterinario debe ser mayor a 0.");
    }
    this->id = id;
}

void Veterinario::setMatricula(const std::string& matricula) {
    if (!Validador::esTextoValido(matricula)) {
        throw DatoInvalidoException("La matricula del veterinario no puede estar vacia.");
    }
    this->matricula = Validador::recortar(matricula);
}

void Veterinario::setNombre(const std::string& nombre) {
    if (!Validador::esTextoValido(nombre)) {
        throw DatoInvalidoException("El nombre del veterinario no puede estar vacio.");
    }
    this->nombre = Validador::recortar(nombre);
}

void Veterinario::setEspecialidad(const std::string& especialidad) {
    if (!Validador::esTextoValido(especialidad)) {
        throw DatoInvalidoException("La especialidad no puede estar vacia.");
    }
    this->especialidad = Validador::recortar(especialidad);
}

void Veterinario::setTelefono(const std::string& telefono) {
    if (!Validador::esTelefonoValido(telefono)) {
        throw DatoInvalidoException("El telefono del veterinario tiene formato invalido.");
    }
    this->telefono = Validador::recortar(telefono);
}

void Veterinario::setActivo(bool activo) {
    this->activo = activo;
}

std::string Veterinario::serializar() const {
    std::ostringstream oss;
    oss << id << "|"
        << matricula << "|"
        << nombre << "|"
        << especialidad << "|"
        << telefono << "|"
        << (activo ? "1" : "0");
    return oss.str();
}

Veterinario Veterinario::deserializar(const std::string& linea) {
    std::istringstream iss(linea);
    std::string campos[6];
    for (int i = 0; i < 6; i++) {
        if (!std::getline(iss, campos[i], '|')) {
            throw ArchivoException("Registro de veterinario corrupto o incompleto: " + linea);
        }
    }
    if (!Validador::esEntero(campos[0])) {
        throw ArchivoException("ID invalido en archivo de veterinarios.");
    }
    int idLeido = std::atoi(campos[0].c_str());
    bool activoLeido = (Validador::recortar(campos[5]) == "1");

    return Veterinario(idLeido, campos[1], campos[2], campos[3], campos[4], activoLeido);
}

bool Veterinario::operator==(const Veterinario& otro) const {
    return this->id == otro.id;
}

std::ostream& operator<<(std::ostream& os, const Veterinario& v) {
    os << "ID #" << v.id << " | Mat: " << v.matricula
       << " | Dr./Dra. " << v.nombre
       << " | Esp: " << v.especialidad
       << " | Tel: " << v.telefono
       << " | Estado: " << (v.activo ? "Activo" : "Baja");
    return os;
}
