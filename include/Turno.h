#ifndef TURNO_H
#define TURNO_H

#include <string>
#include <iostream>

// ============================================================================
// CLASE DE RELACIÓN: TURNO (compilada como librería libturno.a)
// Vincula una Mascota (idMascota) con un Veterinario (idVeterinario) en una
// fecha (AAAA-MM-DD) y hora (HH:MM) determinadas.
// Incluye:
// - Sobrecarga de operadores: == (por ID), < (orden cronológico para ABB), <<
// - Función friend de negocio: tienenConflictoHorario(t1, t2) que compara
//   directamente atributos privados de ambos turnos para detectar solapamientos.
// ============================================================================

class Turno {
private:
    int id;
    int idMascota;
    int idVeterinario;
    std::string fecha;  // Formato AAAA-MM-DD
    std::string hora;   // Formato HH:MM
    std::string motivo;
    std::string estado; // "Programado", "Cancelado", "Atendido"

    static int instanciasEnMemoria;

public:
    Turno();
    Turno(int id, int idMascota, int idVeterinario,
          const std::string& fecha, const std::string& hora,
          const std::string& motivo, const std::string& estado = "Programado");
    Turno(const Turno& otro);
    Turno& operator=(const Turno& otro) = default;
    ~Turno();

    // Getters
    int getId() const;
    int getIdMascota() const;
    int getIdVeterinario() const;
    std::string getFecha() const;
    std::string getHora() const;
    std::string getMotivo() const;
    std::string getEstado() const;
    std::string getClaveCronologica() const;

    static int getInstanciasEnMemoria();

    // Setters con validación de dominio
    void setId(int id);
    void setIdMascota(int idMascota);
    void setIdVeterinario(int idVeterinario);
    void setFecha(const std::string& fecha);
    void setHora(const std::string& hora);
    void setMotivo(const std::string& motivo);
    void setEstado(const std::string& estado);

    // Persistencia en formato delimitado por '|'
    std::string serializar() const;
    static Turno deserializar(const std::string& linea);

    // Sobrecarga de operadores
    bool operator==(const Turno& otro) const;
    bool operator<(const Turno& otro) const; // Orden cronológico (fecha + hora + id)

    // Función friend para impresión directa
    friend std::ostream& operator<<(std::ostream& os, const Turno& t);

    // Función friend justificada (interacción entre dos objetos Turno):
    // Verifica si dos turnos activos ("Programado") se superponen en fecha y hora
    // para el mismo veterinario o para la misma mascota, accediendo directo
    // a sus miembros privados sin exponer lógica interna fuera de la relación.
    friend bool tienenConflictoHorario(const Turno& t1, const Turno& t2);
};

#endif // TURNO_H
