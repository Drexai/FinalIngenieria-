#ifndef MASCOTA_H
#define MASCOTA_H

#include <string>
#include <iostream>

// ============================================================================
// ENTIDAD PRINCIPAL 1: MASCOTA (compilada como librería libmascota.a)
// Aplica encapsulamiento, constructores sobrecargados, constructor de copia,
// destructor, miembro estático (instanciasActivas), sobrecarga de operadores
// (==, <<) y función friend justificada.
// ============================================================================

class Mascota {
private:
    int id;
    std::string nombre;
    std::string especie;
    std::string raza;
    int edad;
    std::string nombreDuenio;
    std::string telefonoDuenio;
    bool activo; // Soporta baja lógica sin perder integridad referencial en turnos

    // Contador estático de instancias en memoria (basado en "14 - Estaticos.pdf")
    static int instanciasEnMemoria;

public:
    // Constructores y destructor
    Mascota();
    Mascota(int id, const std::string& nombre, const std::string& especie,
            const std::string& raza, int edad, const std::string& nombreDuenio,
            const std::string& telefonoDuenio, bool activo = true);
    Mascota(const Mascota& otra);
    Mascota& operator=(const Mascota& otra) = default;
    ~Mascota();

    // Getters (const para respetar inmutabilidad en consultas)
    int getId() const;
    std::string getNombre() const;
    std::string getEspecie() const;
    std::string getRaza() const;
    int getEdad() const;
    std::string getNombreDuenio() const;
    std::string getTelefonoDuenio() const;
    bool isActivo() const;

    static int getInstanciasEnMemoria();

    // Setters con validación de invariantes (lanzan DatoInvalidoException)
    void setId(int id);
    void setNombre(const std::string& nombre);
    void setEspecie(const std::string& especie);
    void setRaza(const std::string& raza);
    void setEdad(int edad);
    void setNombreDuenio(const std::string& nombreDuenio);
    void setTelefonoDuenio(const std::string& telefonoDuenio);
    void setActivo(bool activo);

    // Persistencia en formato delimitado por '|'
    std::string serializar() const;
    static Mascota deserializar(const std::string& linea);

    // Sobrecarga de operador == para comparar mascotas por su ID único
    bool operator==(const Mascota& otra) const;

    // Función friend justificada: accede directamente a los atributos privados
    // para formatear la salida en consola sin invocar múltiples getters.
    friend std::ostream& operator<<(std::ostream& os, const Mascota& m);
};

#endif // MASCOTA_H
