#include "../include/Turno.h"
#include "../include/Excepciones.h"
#include "../include/Validador.h"
#include <sstream>
#include <cstdlib>

int Turno::instanciasEnMemoria = 0;

Turno::Turno()
    : id(0), idMascota(0), idVeterinario(0),
      fecha("2026-01-01"), hora("09:00"), motivo(""), estado("Programado") {
    instanciasEnMemoria++;
}

Turno::Turno(int id, int idMascota, int idVeterinario,
             const std::string& fecha, const std::string& hora,
             const std::string& motivo, const std::string& estado) {
    setId(id);
    setIdMascota(idMascota);
    setIdVeterinario(idVeterinario);
    setFecha(fecha);
    setHora(hora);
    setMotivo(motivo);
    setEstado(estado);
    instanciasEnMemoria++;
}

Turno::Turno(const Turno& otro)
    : id(otro.id), idMascota(otro.idMascota), idVeterinario(otro.idVeterinario),
      fecha(otro.fecha), hora(otro.hora), motivo(otro.motivo), estado(otro.estado) {
    instanciasEnMemoria++;
}

Turno::~Turno() {
    instanciasEnMemoria--;
}

int Turno::getId() const { return id; }
int Turno::getIdMascota() const { return idMascota; }
int Turno::getIdVeterinario() const { return idVeterinario; }
std::string Turno::getFecha() const { return fecha; }
std::string Turno::getHora() const { return hora; }
std::string Turno::getMotivo() const { return motivo; }
std::string Turno::getEstado() const { return estado; }

std::string Turno::getClaveCronologica() const {
    // Clave única ordenable lexicográficamente: "AAAA-MM-DD HH:MM #000001"
    std::ostringstream oss;
    oss << fecha << " " << hora << " #" << id;
    return oss.str();
}

int Turno::getInstanciasEnMemoria() { return instanciasEnMemoria; }

void Turno::setId(int id) {
    if (id <= 0) {
        throw DatoInvalidoException("El ID del turno debe ser mayor a 0.");
    }
    this->id = id;
}

void Turno::setIdMascota(int idMascota) {
    if (idMascota <= 0) {
        throw DatoInvalidoException("El ID de mascota debe ser mayor a 0.");
    }
    this->idMascota = idMascota;
}

void Turno::setIdVeterinario(int idVeterinario) {
    if (idVeterinario <= 0) {
        throw DatoInvalidoException("El ID de veterinario debe ser mayor a 0.");
    }
    this->idVeterinario = idVeterinario;
}

void Turno::setFecha(const std::string& fecha) {
    if (!Validador::esFechaValida(fecha)) {
        throw DatoInvalidoException("Fecha de turno invalida (use AAAA-MM-DD): " + fecha);
    }
    this->fecha = Validador::recortar(fecha);
}

void Turno::setHora(const std::string& hora) {
    if (!Validador::esHoraValida(hora)) {
        throw DatoInvalidoException("Hora de turno invalida (use HH:MM): " + hora);
    }
    this->hora = Validador::recortar(hora);
}

void Turno::setMotivo(const std::string& motivo) {
    if (!Validador::esTextoValido(motivo)) {
        throw DatoInvalidoException("El motivo del turno no puede estar vacio.");
    }
    this->motivo = Validador::recortar(motivo);
}

void Turno::setEstado(const std::string& estado) {
    std::string e = Validador::recortar(estado);
    if (e != "Programado" && e != "Cancelado" && e != "Atendido") {
        throw DatoInvalidoException("Estado de turno invalido: " + e);
    }
    this->estado = e;
}

std::string Turno::serializar() const {
    std::ostringstream oss;
    oss << id << "|"
        << idMascota << "|"
        << idVeterinario << "|"
        << fecha << "|"
        << hora << "|"
        << motivo << "|"
        << estado;
    return oss.str();
}

Turno Turno::deserializar(const std::string& linea) {
    std::istringstream iss(linea);
    std::string campos[7];
    for (int i = 0; i < 7; i++) {
        if (!std::getline(iss, campos[i], '|')) {
            throw ArchivoException("Registro de turno corrupto o incompleto: " + linea);
        }
    }
    if (!Validador::esEntero(campos[0]) ||
        !Validador::esEntero(campos[1]) ||
        !Validador::esEntero(campos[2])) {
        throw ArchivoException("IDs invalidos en archivo de turnos.");
    }
    int idLeido = std::atoi(campos[0].c_str());
    int idMascotaLeido = std::atoi(campos[1].c_str());
    int idVetLeido = std::atoi(campos[2].c_str());

    return Turno(idLeido, idMascotaLeido, idVetLeido,
                 campos[3], campos[4], campos[5], campos[6]);
}

bool Turno::operator==(const Turno& otro) const {
    return this->id == otro.id;
}

bool Turno::operator<(const Turno& otro) const {
    if (this->fecha != otro.fecha) return this->fecha < otro.fecha;
    if (this->hora != otro.hora) return this->hora < otro.hora;
    return this->id < otro.id;
}

std::ostream& operator<<(std::ostream& os, const Turno& t) {
    os << "Turno #" << t.id
       << " | " << t.fecha << " " << t.hora
       << " | Mascota ID: " << t.idMascota
       << " | Vet ID: " << t.idVeterinario
       << " | Motivo: " << t.motivo
       << " | Estado: " << t.estado;
    return os;
}

bool tienenConflictoHorario(const Turno& t1, const Turno& t2) {
    // Solo hay conflicto si ambos turnos están en estado "Programado"
    if (t1.estado != "Programado" || t2.estado != "Programado") {
        return false;
    }
    // No se compara un turno contra sí mismo (útil al reprogramar)
    if (t1.id == t2.id) {
        return false;
    }
    // Si coinciden fecha y hora, se verifica si comparten veterinario o mascota
    if (t1.fecha == t2.fecha && t1.hora == t2.hora) {
        return (t1.idVeterinario == t2.idVeterinario) || (t1.idMascota == t2.idMascota);
    }
    return false;
}
