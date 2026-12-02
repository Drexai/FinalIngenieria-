#ifndef VETERINARIO_H
#define VETERINARIO_H

#include <string>
#include <iostream>

// ============================================================================
// ENTIDAD PRINCIPAL 2: VETERINARIO (compilada como librería libveterinario.a)
// Aplica encapsulamiento, constructores, destructor, miembro estático,
// baja lógica (activo), sobrecarga de operadores (==, <<) y función friend.
// ============================================================================

class Veterinario {
private:
    int id;
    std::string matricula;
    std::string nombre;
    std::string especialidad;
    std::string telefono;
    bool activo; // Soporta baja lógica para conservar el historial de turnos

    static int instanciasEnMemoria;

public:
    Veterinario();
    Veterinario(int id, const std::string& matricula, const std::string& nombre,
                const std::string& especialidad, const std::string& telefono,
                bool activo = true);
    Veterinario(const Veterinario& otro);
    Veterinario& operator=(const Veterinario& otro) = default;
    ~Veterinario();

    // Getters
    int getId() const;
    std::string getMatricula() const;
    std::string getNombre() const;
    std::string getEspecialidad() const;
    std::string getTelefono() const;
    bool isActivo() const;

    static int getInstanciasEnMemoria();

    // Setters con validación
    void setId(int id);
    void setMatricula(const std::string& matricula);
    void setNombre(const std::string& nombre);
    void setEspecialidad(const std::string& especialidad);
    void setTelefono(const std::string& telefono);
    void setActivo(bool activo);

    // Persistencia en formato delimitado por '|'
    std::string serializar() const;
    static Veterinario deserializar(const std::string& linea);

    // Sobrecarga de operador == (compara por ID)
    bool operator==(const Veterinario& otro) const;

    // Función friend justificada para impresión directa de atributos privados
    friend std::ostream& operator<<(std::ostream& os, const Veterinario& v);
};

#endif // VETERINARIO_H
