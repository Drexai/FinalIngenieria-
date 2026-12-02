#include "../include/SistemaVeterinaria.h"
#include "../include/ConsolaUI.h"
#include "../include/Validador.h"
#include "../include/Excepciones.h"
#include <iostream>
#include <iomanip>

SistemaVeterinaria::SistemaVeterinaria(const std::string& dirDatos)
    : repoMascotas(dirDatos + "/mascotas.txt"),
      repoVeterinarios(dirDatos + "/veterinarios.txt"),
      repoTurnos(dirDatos + "/turnos.txt"),
      rutaArbolTurnos(dirDatos + "/arbol_turnos.txt") {}

SistemaVeterinaria::~SistemaVeterinaria() {}

void SistemaVeterinaria::guardarMascotas() {
    repoMascotas.guardar(mascotas);
}

void SistemaVeterinaria::guardarVeterinarios() {
    repoVeterinarios.guardar(veterinarios);
}

void SistemaVeterinaria::guardarTurnosYArbol() {
    repoTurnos.guardar(turnos);
    arbolTurnos.reconstruirDesdeLista(turnos);
    arbolTurnos.guardarEstructura(rutaArbolTurnos);
}

void SistemaVeterinaria::inicializarSistema() {
    // 1. Cargar Mascotas
    try {
        repoMascotas.cargar(mascotas);
    } catch (const ArchivoException& e) {
        ConsolaUI::mostrarAdvertencia(std::string(e.what()) + " -> Se creara archivo nuevo de mascotas.");
        guardarMascotas();
    }

    // 2. Cargar Veterinarios
    try {
        repoVeterinarios.cargar(veterinarios);
    } catch (const ArchivoException& e) {
        ConsolaUI::mostrarAdvertencia(std::string(e.what()) + " -> Se creara archivo nuevo de veterinarios.");
        guardarVeterinarios();
    }

    // 3. Cargar Turnos
    try {
        repoTurnos.cargar(turnos);
    } catch (const ArchivoException& e) {
        ConsolaUI::mostrarAdvertencia(std::string(e.what()) + " -> Se creara archivo nuevo de turnos.");
        repoTurnos.guardar(turnos);
    }

    // 4. Cargar estructura persistida del ABB (o reconstruir si no existe / difiere)
    bool arbolCargado = false;
    try {
        arbolCargado = arbolTurnos.cargarEstructura(rutaArbolTurnos);
    } catch (const ArchivoException&) {
        arbolCargado = false;
    }

    if (!arbolCargado || arbolTurnos.totalNodos() != turnos.tamanio()) {
        arbolTurnos.reconstruirDesdeLista(turnos);
        try {
            arbolTurnos.guardarEstructura(rutaArbolTurnos);
        } catch (const ArchivoException& e) {
            ConsolaUI::mostrarAdvertencia(e.what());
        }
    }
}

void SistemaVeterinaria::guardarTodo() {
    guardarMascotas();
    guardarVeterinarios();
    guardarTurnosYArbol();
}

bool SistemaVeterinaria::existeMatricula(const std::string& matricula, int idExcluir) const {
    std::string matBuscada = Validador::aMinusculas(Validador::recortar(matricula));
    NodoLista<Veterinario>* actual = veterinarios.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getId() != idExcluir &&
            Validador::aMinusculas(actual->dato.getMatricula()) == matBuscada) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

std::string SistemaVeterinaria::obtenerNombreMascota(int idMascota) const {
    const Mascota* m = buscarElementoPorIdConst(mascotas, idMascota);
    if (m == nullptr) return "(Desconocida)";
    return m->isActivo() ? m->getNombre() : (m->getNombre() + " [Baja]");
}

std::string SistemaVeterinaria::obtenerNombreVeterinario(int idVeterinario) const {
    const Veterinario* v = buscarElementoPorIdConst(veterinarios, idVeterinario);
    if (v == nullptr) return "(Desconocido)";
    return v->isActivo() ? v->getNombre() : (v->getNombre() + " [Baja]");
}

void SistemaVeterinaria::validarDisponibilidadTurno(const Turno& candidato) const {
    // Regla 1: Verificar que la mascota exista y esté activa
    const Mascota* m = buscarElementoPorIdConst(mascotas, candidato.getIdMascota());
    if (m == nullptr) {
        throw EntidadNoEncontradaException("No existe una mascota con el ID ingresado.");
    }
    if (!m->isActivo()) {
        throw EntidadNoEncontradaException("La mascota '" + m->getNombre() + "' esta dada de baja logica.");
    }

    // Regla 2: Verificar que el veterinario exista y esté activo
    const Veterinario* v = buscarElementoPorIdConst(veterinarios, candidato.getIdVeterinario());
    if (v == nullptr) {
        throw EntidadNoEncontradaException("No existe un veterinario con el ID ingresado.");
    }
    if (!v->isActivo()) {
        throw EntidadNoEncontradaException("El veterinario '" + v->getNombre() + "' esta dado de baja logica.");
    }

    // Regla 3: Verificar conflicto de fecha/hora mediante la función friend tienenConflictoHorario
    NodoLista<Turno>* actual = turnos.getCabeza();
    while (actual != nullptr) {
        if (tienenConflictoHorario(candidato, actual->dato)) {
            if (actual->dato.getIdVeterinario() == candidato.getIdVeterinario()) {
                throw TurnoOcupadoException(
                    "El veterinario ya tiene un turno programado el " +
                    candidato.getFecha() + " a las " + candidato.getHora() + ".");
            } else {
                throw TurnoOcupadoException(
                    "La mascota ya tiene un turno programado el " +
                    candidato.getFecha() + " a las " + candidato.getHora() + ".");
            }
        }
        actual = actual->siguiente;
    }
}

// ============================================================================
// IMPRESIÓN DE TABLAS ALINEADAS
// ============================================================================

void SistemaVeterinaria::imprimirTablaMascotas(const ListaEnlazada<Mascota>& lista, bool incluirBajas) const {
    std::cout << Color::BOLD << std::left
              << std::setw(5)  << "ID"
              << std::setw(14) << "Nombre"
              << std::setw(11) << "Especie"
              << std::setw(14) << "Raza"
              << std::setw(6)  << "Edad"
              << std::setw(15) << "Duenio"
              << std::setw(14) << "Telefono"
              << std::setw(8)  << "Estado"
              << Color::RESET << "\n";
    ConsolaUI::mostrarLinea(87, '-');

    int mostradas = 0;
    NodoLista<Mascota>* actual = lista.getCabeza();
    while (actual != nullptr) {
        const Mascota& m = actual->dato;
        if (incluirBajas || m.isActivo()) {
            std::string colorEstado = m.isActivo() ? Color::VERDE : Color::ROJO;
            std::cout << std::left
                      << std::setw(5)  << m.getId()
                      << std::setw(14) << ConsolaUI::truncar(m.getNombre(), 13)
                      << std::setw(11) << ConsolaUI::truncar(m.getEspecie(), 10)
                      << std::setw(14) << ConsolaUI::truncar(m.getRaza(), 13)
                      << std::setw(6)  << m.getEdad()
                      << std::setw(15) << ConsolaUI::truncar(m.getNombreDuenio(), 14)
                      << std::setw(14) << ConsolaUI::truncar(m.getTelefonoDuenio(), 13)
                      << colorEstado << std::setw(8) << (m.isActivo() ? "Activo" : "Baja")
                      << Color::RESET << "\n";
            mostradas++;
        }
        actual = actual->siguiente;
    }
    if (mostradas == 0) {
        ConsolaUI::mostrarInfo("No hay mascotas para mostrar con el filtro seleccionado.");
    }
}

void SistemaVeterinaria::imprimirTablaVeterinarios(const ListaEnlazada<Veterinario>& lista, bool incluirBajas) const {
    std::cout << Color::BOLD << std::left
              << std::setw(5)  << "ID"
              << std::setw(12) << "Matricula"
              << std::setw(19) << "Nombre"
              << std::setw(18) << "Especialidad"
              << std::setw(15) << "Telefono"
              << std::setw(8)  << "Estado"
              << Color::RESET << "\n";
    ConsolaUI::mostrarLinea(77, '-');

    int mostrados = 0;
    NodoLista<Veterinario>* actual = lista.getCabeza();
    while (actual != nullptr) {
        const Veterinario& v = actual->dato;
        if (incluirBajas || v.isActivo()) {
            std::string colorEstado = v.isActivo() ? Color::VERDE : Color::ROJO;
            std::cout << std::left
                      << std::setw(5)  << v.getId()
                      << std::setw(12) << ConsolaUI::truncar(v.getMatricula(), 11)
                      << std::setw(19) << ConsolaUI::truncar(v.getNombre(), 18)
                      << std::setw(18) << ConsolaUI::truncar(v.getEspecialidad(), 17)
                      << std::setw(15) << ConsolaUI::truncar(v.getTelefono(), 14)
                      << colorEstado << std::setw(8) << (v.isActivo() ? "Activo" : "Baja")
                      << Color::RESET << "\n";
            mostrados++;
        }
        actual = actual->siguiente;
    }
    if (mostrados == 0) {
        ConsolaUI::mostrarInfo("No hay veterinarios para mostrar con el filtro seleccionado.");
    }
}

void SistemaVeterinaria::imprimirTablaTurnos(const ListaEnlazada<Turno>& lista) const {
    std::cout << Color::BOLD << std::left
              << std::setw(5)  << "ID"
              << std::setw(12) << "Fecha"
              << std::setw(7)  << "Hora"
              << std::setw(17) << "Mascota"
              << std::setw(18) << "Veterinario"
              << std::setw(18) << "Motivo"
              << std::setw(11) << "Estado"
              << Color::RESET << "\n";
    ConsolaUI::mostrarLinea(88, '-');

    if (lista.estaVacia()) {
        ConsolaUI::mostrarInfo("No hay turnos registrados para mostrar.");
        return;
    }

    NodoLista<Turno>* actual = lista.getCabeza();
    while (actual != nullptr) {
        const Turno& t = actual->dato;
        std::string colorEstado = Color::AMARILLO;
        if (t.getEstado() == "Programado") colorEstado = Color::VERDE;
        else if (t.getEstado() == "Cancelado") colorEstado = Color::ROJO;
        else if (t.getEstado() == "Atendido") colorEstado = Color::CIAN;

        std::string nomMascota = "#" + std::to_string(t.getIdMascota()) + " " + obtenerNombreMascota(t.getIdMascota());
        std::string nomVet = "#" + std::to_string(t.getIdVeterinario()) + " " + obtenerNombreVeterinario(t.getIdVeterinario());

        std::cout << std::left
                  << std::setw(5)  << t.getId()
                  << std::setw(12) << t.getFecha()
                  << std::setw(7)  << t.getHora()
                  << std::setw(17) << ConsolaUI::truncar(nomMascota, 16)
                  << std::setw(18) << ConsolaUI::truncar(nomVet, 17)
                  << std::setw(18) << ConsolaUI::truncar(t.getMotivo(), 17)
                  << colorEstado << std::setw(11) << t.getEstado()
                  << Color::RESET << "\n";
        actual = actual->siguiente;
    }
}

// ============================================================================
// ABML MASCOTAS
// ============================================================================

void SistemaVeterinaria::altaMascota() {
    ConsolaUI::mostrarSubtitulo("ALTA DE MASCOTA");
    try {
        int nuevoId = calcularSiguienteId(mascotas);
        std::cout << "ID asignado automaticamente: #" << nuevoId << "\n";

        // Doble control por seguridad (demuestra uso de IdDuplicadoException)
        if (buscarElementoPorId(mascotas, nuevoId) != nullptr) {
            throw IdDuplicadoException("El ID de mascota ya existe.");
        }

        std::string nombre = Validador::leerTextoNoVacio("Nombre de la mascota: ");
        std::string especie = Validador::leerTextoNoVacio("Especie (Perro, Gato, Ave, etc.): ");
        std::string raza = Validador::leerTextoNoVacio("Raza: ");
        int edad = Validador::leerEntero("Edad en anios (0-50): ", 0, 50);
        std::string duenio = Validador::leerTextoNoVacio("Nombre del duenio: ");
        std::string telefono = Validador::leerTelefono("Telefono de contacto: ");

        Mascota nueva(nuevoId, nombre, especie, raza, edad, duenio, telefono, true);
        mascotas.agregarAlFinal(nueva);
        guardarMascotas();

        ConsolaUI::mostrarExito("Mascota registrada correctamente.");
        std::cout << "  " << nueva << "\n";
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::bajaLogicaMascota() {
    ConsolaUI::mostrarSubtitulo("BAJA LOGICA DE MASCOTA");
    try {
        listarMascotas(false);
        if (mascotas.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID de mascota a dar de baja (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Mascota* m = buscarElementoPorId(mascotas, id);
        if (m == nullptr) {
            throw EntidadNoEncontradaException("No se encontro una mascota con ID #" + std::to_string(id));
        }
        if (!m->isActivo()) {
            ConsolaUI::mostrarAdvertencia("La mascota ya se encuentra dada de baja.");
            return;
        }

        std::cout << "Seleccionada: " << *m << "\n";
        if (!Validador::leerConfirmacion("Confirma la baja logica de esta mascota?")) {
            ConsolaUI::mostrarInfo("Operacion cancelada.");
            return;
        }

        m->setActivo(false);
        guardarMascotas();
        ConsolaUI::mostrarExito("Mascota dada de baja logica (sus turnos historicos se conservan).");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::reactivarMascota() {
    ConsolaUI::mostrarSubtitulo("REACTIVAR MASCOTA DADA DE BAJA");
    try {
        listarMascotas(true);
        int id = Validador::leerEntero("\nIngrese ID de mascota a reactivar (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Mascota* m = buscarElementoPorId(mascotas, id);
        if (m == nullptr) {
            throw EntidadNoEncontradaException("No se encontro una mascota con ID #" + std::to_string(id));
        }
        if (m->isActivo()) {
            ConsolaUI::mostrarInfo("La mascota ya se encuentra activa.");
            return;
        }
        m->setActivo(true);
        guardarMascotas();
        ConsolaUI::mostrarExito("Mascota reactivada correctamente.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::modificarMascota() {
    ConsolaUI::mostrarSubtitulo("MODIFICACION DE MASCOTA");
    try {
        listarMascotas(true);
        if (mascotas.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID de mascota a modificar (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Mascota* m = buscarElementoPorId(mascotas, id);
        if (m == nullptr) {
            throw EntidadNoEncontradaException("No existe mascota con ID #" + std::to_string(id));
        }

        std::cout << "Datos actuales: " << *m << "\n";
        ConsolaUI::mostrarInfo("Deje el campo vacio y presione ENTER para conservar el valor actual.");

        std::string nombre = Validador::leerTextoOpcional("Nuevo nombre [" + m->getNombre() + "]: ", m->getNombre());
        std::string especie = Validador::leerTextoOpcional("Nueva especie [" + m->getEspecie() + "]: ", m->getEspecie());
        std::string raza = Validador::leerTextoOpcional("Nueva raza [" + m->getRaza() + "]: ", m->getRaza());

        std::cout << "Desea cambiar la edad actual (" << m->getEdad() << ")?";
        int edad = m->getEdad();
        if (Validador::leerConfirmacion("")) {
            edad = Validador::leerEntero("Nueva edad (0-50): ", 0, 50);
        }

        std::string duenio = Validador::leerTextoOpcional("Nuevo duenio [" + m->getNombreDuenio() + "]: ", m->getNombreDuenio());
        std::string telefono = m->getTelefonoDuenio();
        std::string telEntrada = Validador::leerTextoOpcional("Nuevo telefono [" + telefono + "]: ", telefono);
        if (telEntrada != telefono) {
            if (!Validador::esTelefonoValido(telEntrada)) {
                throw DatoInvalidoException("El telefono ingresado no es valido.");
            }
            telefono = telEntrada;
        }

        m->setNombre(nombre);
        m->setEspecie(especie);
        m->setRaza(raza);
        m->setEdad(edad);
        m->setNombreDuenio(duenio);
        m->setTelefonoDuenio(telefono);

        guardarMascotas();
        ConsolaUI::mostrarExito("Mascota actualizada: " + m->getNombre());
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::listarMascotas(bool incluirBajas) const {
    ConsolaUI::mostrarSubtitulo(incluirBajas ? "LISTADO COMPLETO DE MASCOTAS" : "LISTADO DE MASCOTAS ACTIVAS");
    imprimirTablaMascotas(mascotas, incluirBajas);
}

void SistemaVeterinaria::consultarMascota() const {
    ConsolaUI::mostrarSubtitulo("CONSULTA / BUSQUEDA DE MASCOTA");
    std::cout << "1. Buscar por ID\n2. Buscar por nombre de mascota o duenio\n";
    int opcion = Validador::leerEntero("Opcion: ", 1, 2);

    try {
        if (opcion == 1) {
            int id = Validador::leerEntero("Ingrese ID de mascota: ", 1, 999999);
            const Mascota* m = buscarElementoPorIdConst(mascotas, id);
            if (m == nullptr) {
                throw EntidadNoEncontradaException("No se encontro mascota con ID #" + std::to_string(id));
            }
            std::cout << "\n" << *m << "\n";
        } else {
            std::string texto = Validador::aMinusculas(Validador::leerTextoNoVacio("Texto a buscar: "));
            ListaEnlazada<Mascota> coincidencias;
            NodoLista<Mascota>* actual = mascotas.getCabeza();
            while (actual != nullptr) {
                std::string nom = Validador::aMinusculas(actual->dato.getNombre());
                std::string due = Validador::aMinusculas(actual->dato.getNombreDuenio());
                if (nom.find(texto) != std::string::npos || due.find(texto) != std::string::npos) {
                    coincidencias.agregarAlFinal(actual->dato);
                }
                actual = actual->siguiente;
            }
            imprimirTablaMascotas(coincidencias, true);
        }
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

// ============================================================================
// ABML VETERINARIOS
// ============================================================================

void SistemaVeterinaria::altaVeterinario() {
    ConsolaUI::mostrarSubtitulo("ALTA DE VETERINARIO");
    try {
        int nuevoId = calcularSiguienteId(veterinarios);
        std::cout << "ID asignado automaticamente: #" << nuevoId << "\n";

        std::string matricula = Validador::leerTextoNoVacio("Matricula profesional (ej. MP-1024): ");
        if (existeMatricula(matricula)) {
            throw IdDuplicadoException("Ya existe un veterinario con la matricula '" + matricula + "'.");
        }

        std::string nombre = Validador::leerTextoNoVacio("Nombre y apellido: ");
        std::string especialidad = Validador::leerTextoNoVacio("Especialidad (Clinica, Cirugia, Dermatologia, etc.): ");
        std::string telefono = Validador::leerTelefono("Telefono de contacto: ");

        Veterinario nuevo(nuevoId, matricula, nombre, especialidad, telefono, true);
        veterinarios.agregarAlFinal(nuevo);
        guardarVeterinarios();

        ConsolaUI::mostrarExito("Veterinario registrado correctamente.");
        std::cout << "  " << nuevo << "\n";
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::bajaLogicaVeterinario() {
    ConsolaUI::mostrarSubtitulo("BAJA LOGICA DE VETERINARIO");
    try {
        listarVeterinarios(false);
        if (veterinarios.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID de veterinario a dar de baja (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Veterinario* v = buscarElementoPorId(veterinarios, id);
        if (v == nullptr) {
            throw EntidadNoEncontradaException("No existe veterinario con ID #" + std::to_string(id));
        }
        if (!v->isActivo()) {
            ConsolaUI::mostrarAdvertencia("El veterinario ya se encuentra dado de baja.");
            return;
        }

        std::cout << "Seleccionado: " << *v << "\n";
        if (!Validador::leerConfirmacion("Confirma la baja logica de este veterinario?")) {
            ConsolaUI::mostrarInfo("Operacion cancelada.");
            return;
        }

        v->setActivo(false);
        guardarVeterinarios();
        ConsolaUI::mostrarExito("Veterinario dado de baja logica.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::reactivarVeterinario() {
    ConsolaUI::mostrarSubtitulo("REACTIVAR VETERINARIO");
    try {
        listarVeterinarios(true);
        int id = Validador::leerEntero("\nIngrese ID de veterinario a reactivar (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Veterinario* v = buscarElementoPorId(veterinarios, id);
        if (v == nullptr) {
            throw EntidadNoEncontradaException("No existe veterinario con ID #" + std::to_string(id));
        }
        if (v->isActivo()) {
            ConsolaUI::mostrarInfo("El veterinario ya esta activo.");
            return;
        }
        v->setActivo(true);
        guardarVeterinarios();
        ConsolaUI::mostrarExito("Veterinario reactivado correctamente.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::modificarVeterinario() {
    ConsolaUI::mostrarSubtitulo("MODIFICACION DE VETERINARIO");
    try {
        listarVeterinarios(true);
        if (veterinarios.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID de veterinario a modificar (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Veterinario* v = buscarElementoPorId(veterinarios, id);
        if (v == nullptr) {
            throw EntidadNoEncontradaException("No existe veterinario con ID #" + std::to_string(id));
        }

        std::cout << "Datos actuales: " << *v << "\n";
        ConsolaUI::mostrarInfo("Deje el campo vacio y presione ENTER para conservar el valor actual.");

        std::string matricula = Validador::leerTextoOpcional("Nueva matricula [" + v->getMatricula() + "]: ", v->getMatricula());
        if (existeMatricula(matricula, v->getId())) {
            throw IdDuplicadoException("La matricula '" + matricula + "' pertenece a otro veterinario.");
        }

        std::string nombre = Validador::leerTextoOpcional("Nuevo nombre [" + v->getNombre() + "]: ", v->getNombre());
        std::string especialidad = Validador::leerTextoOpcional("Nueva especialidad [" + v->getEspecialidad() + "]: ", v->getEspecialidad());
        std::string telefono = v->getTelefono();
        std::string telEntrada = Validador::leerTextoOpcional("Nuevo telefono [" + telefono + "]: ", telefono);
        if (telEntrada != telefono) {
            if (!Validador::esTelefonoValido(telEntrada)) {
                throw DatoInvalidoException("El telefono ingresado no es valido.");
            }
            telefono = telEntrada;
        }

        v->setMatricula(matricula);
        v->setNombre(nombre);
        v->setEspecialidad(especialidad);
        v->setTelefono(telefono);

        guardarVeterinarios();
        ConsolaUI::mostrarExito("Veterinario actualizado correctamente.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::listarVeterinarios(bool incluirBajas) const {
    ConsolaUI::mostrarSubtitulo(incluirBajas ? "LISTADO COMPLETO DE VETERINARIOS" : "LISTADO DE VETERINARIOS ACTIVOS");
    imprimirTablaVeterinarios(veterinarios, incluirBajas);
}

void SistemaVeterinaria::consultarVeterinario() const {
    ConsolaUI::mostrarSubtitulo("CONSULTA / BUSQUEDA DE VETERINARIO");
    std::cout << "1. Buscar por ID\n2. Buscar por nombre, matricula o especialidad\n";
    int opcion = Validador::leerEntero("Opcion: ", 1, 2);

    try {
        if (opcion == 1) {
            int id = Validador::leerEntero("Ingrese ID de veterinario: ", 1, 999999);
            const Veterinario* v = buscarElementoPorIdConst(veterinarios, id);
            if (v == nullptr) {
                throw EntidadNoEncontradaException("No se encontro veterinario con ID #" + std::to_string(id));
            }
            std::cout << "\n" << *v << "\n";
        } else {
            std::string texto = Validador::aMinusculas(Validador::leerTextoNoVacio("Texto a buscar: "));
            ListaEnlazada<Veterinario> coincidencias;
            NodoLista<Veterinario>* actual = veterinarios.getCabeza();
            while (actual != nullptr) {
                std::string nom = Validador::aMinusculas(actual->dato.getNombre());
                std::string mat = Validador::aMinusculas(actual->dato.getMatricula());
                std::string esp = Validador::aMinusculas(actual->dato.getEspecialidad());
                if (nom.find(texto) != std::string::npos ||
                    mat.find(texto) != std::string::npos ||
                    esp.find(texto) != std::string::npos) {
                    coincidencias.agregarAlFinal(actual->dato);
                }
                actual = actual->siguiente;
            }
            imprimirTablaVeterinarios(coincidencias, true);
        }
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

// ============================================================================
// ABML TURNOS Y REGLAS DE NEGOCIO
// ============================================================================

void SistemaVeterinaria::asignarTurno() {
    ConsolaUI::mostrarSubtitulo("ASIGNAR NUEVO TURNO");
    try {
        if (mascotas.estaVacia() || veterinarios.estaVacia()) {
            ConsolaUI::mostrarAdvertencia("Debe haber al menos una mascota y un veterinario registrados.");
            return;
        }

        listarMascotas(false);
        int idMascota = Validador::leerEntero("\nID de Mascota (0 para cancelar): ", 0, 999999);
        if (idMascota == 0) return;

        // Validación temprana de mascota activa antes de pedir todo lo demás
        const Mascota* m = buscarElementoPorIdConst(mascotas, idMascota);
        if (m == nullptr || !m->isActivo()) {
            throw EntidadNoEncontradaException("Mascota inexistente o dada de baja logica.");
        }

        listarVeterinarios(false);
        int idVet = Validador::leerEntero("\nID de Veterinario (0 para cancelar): ", 0, 999999);
        if (idVet == 0) return;

        const Veterinario* v = buscarElementoPorIdConst(veterinarios, idVet);
        if (v == nullptr || !v->isActivo()) {
            throw EntidadNoEncontradaException("Veterinario inexistente o dado de baja logica.");
        }

        std::string fecha = Validador::leerFecha("Fecha del turno (AAAA-MM-DD): ");
        std::string hora = Validador::leerHora("Hora del turno (HH:MM): ");
        std::string motivo = Validador::leerTextoNoVacio("Motivo de la consulta: ");

        int nuevoId = calcularSiguienteId(turnos);
        Turno candidato(nuevoId, idMascota, idVet, fecha, hora, motivo, "Programado");

        // Verifica existencia y no superposición de horario (veterinario y mascota)
        validarDisponibilidadTurno(candidato);

        turnos.agregarAlFinal(candidato);
        guardarTurnosYArbol();

        ConsolaUI::mostrarExito("Turno #" + std::to_string(nuevoId) + " asignado correctamente.");
        std::cout << "  " << candidato << "\n";
    } catch (const TurnoOcupadoException& e) {
        ConsolaUI::mostrarError(e.what());
    } catch (const EntidadNoEncontradaException& e) {
        ConsolaUI::mostrarError(e.what());
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::cancelarTurno() {
    ConsolaUI::mostrarSubtitulo("CANCELAR TURNO");
    try {
        listarTurnosCronologicos();
        if (turnos.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID del turno a cancelar (0 para volver): ", 0, 999999);
        if (id == 0) return;

        Turno* t = buscarElementoPorId(turnos, id);
        if (t == nullptr) {
            throw EntidadNoEncontradaException("No existe un turno con ID #" + std::to_string(id));
        }
        if (t->getEstado() == "Cancelado") {
            ConsolaUI::mostrarAdvertencia("El turno ya se encuentra cancelado.");
            return;
        }

        std::cout << "Turno seleccionado: " << *t << "\n";
        if (!Validador::leerConfirmacion("Confirma la cancelacion de este turno?")) {
            ConsolaUI::mostrarInfo("Operacion cancelada.");
            return;
        }

        t->setEstado("Cancelado");
        guardarTurnosYArbol();
        ConsolaUI::mostrarExito("Turno cancelado. El horario quedo liberado.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::marcarTurnoAtendido() {
    ConsolaUI::mostrarSubtitulo("MARCAR TURNO COMO ATENDIDO");
    try {
        listarTurnosCronologicos();
        if (turnos.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID del turno atendido (0 para volver): ", 0, 999999);
        if (id == 0) return;

        Turno* t = buscarElementoPorId(turnos, id);
        if (t == nullptr) {
            throw EntidadNoEncontradaException("No existe un turno con ID #" + std::to_string(id));
        }
        if (t->getEstado() == "Cancelado") {
            throw DatoInvalidoException("No se puede marcar como atendido un turno cancelado.");
        }

        t->setEstado("Atendido");
        guardarTurnosYArbol();
        ConsolaUI::mostrarExito("Turno #" + std::to_string(id) + " marcado como Atendido.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::eliminarTurnoFisico() {
    ConsolaUI::mostrarSubtitulo("ELIMINACION FISICA DE TURNO");
    try {
        listarTurnosCronologicos();
        if (turnos.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID del turno a eliminar definitivamente (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        int indice = -1;
        for (int i = 0; i < turnos.tamanio(); i++) {
            if (turnos.obtener(i).getId() == id) {
                indice = i;
                break;
            }
        }
        if (indice == -1) {
            throw EntidadNoEncontradaException("No existe un turno con ID #" + std::to_string(id));
        }

        std::cout << "Se eliminara: " << turnos.obtener(indice) << "\n";
        if (!Validador::leerConfirmacion("Esta seguro? Esta accion elimina el registro del archivo.")) {
            ConsolaUI::mostrarInfo("Operacion cancelada.");
            return;
        }

        turnos.eliminarEn(indice);
        guardarTurnosYArbol();
        ConsolaUI::mostrarExito("Turno eliminado fisicamente y ABB actualizado.");
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::reprogramarTurno() {
    ConsolaUI::mostrarSubtitulo("REPROGRAMAR / MODIFICAR TURNO");
    try {
        listarTurnosCronologicos();
        if (turnos.estaVacia()) return;

        int id = Validador::leerEntero("\nIngrese ID del turno a reprogramar (0 para cancelar): ", 0, 999999);
        if (id == 0) return;

        Turno* t = buscarElementoPorId(turnos, id);
        if (t == nullptr) {
            throw EntidadNoEncontradaException("No existe un turno con ID #" + std::to_string(id));
        }

        std::cout << "Turno actual: " << *t << "\n";
        std::string nuevaFecha = Validador::leerFecha("Nueva fecha (AAAA-MM-DD): ");
        std::string nuevaHora = Validador::leerHora("Nueva hora (HH:MM): ");

        int nuevoIdVet = t->getIdVeterinario();
        if (Validador::leerConfirmacion("Desea cambiar tambien el veterinario?")) {
            listarVeterinarios(false);
            nuevoIdVet = Validador::leerEntero("Nuevo ID de Veterinario: ", 1, 999999);
        }

        std::string nuevoMotivo = Validador::leerTextoOpcional("Nuevo motivo [" + t->getMotivo() + "]: ", t->getMotivo());

        // Se construye un candidato con el mismo ID para validar reglas antes de aplicar cambios
        Turno candidato(t->getId(), t->getIdMascota(), nuevoIdVet,
                        nuevaFecha, nuevaHora, nuevoMotivo, "Programado");
        validarDisponibilidadTurno(candidato);

        *t = candidato;
        guardarTurnosYArbol();
        ConsolaUI::mostrarExito("Turno #" + std::to_string(id) + " reprogramado correctamente.");
    } catch (const TurnoOcupadoException& e) {
        ConsolaUI::mostrarError(e.what());
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

void SistemaVeterinaria::listarTurnosCronologicos() const {
    ConsolaUI::mostrarSubtitulo("LISTADO DE TURNOS (ORDEN CRONOLOGICO VIA ABB INORDEN)");
    ListaEnlazada<Turno> ordenados;
    arbolTurnos.obtenerOrdenados(ordenados);
    imprimirTablaTurnos(ordenados);
}

void SistemaVeterinaria::consultarTurno() const {
    ConsolaUI::mostrarSubtitulo("CONSULTA / BUSQUEDA DE TURNOS");
    std::cout << "1. Buscar por ID (recursivo en ABB)\n"
              << "2. Buscar por fecha (recursivo en ABB)\n"
              << "3. Buscar por ID de Mascota\n"
              << "4. Buscar por ID de Veterinario\n";
    int op = Validador::leerEntero("Opcion: ", 1, 4);

    try {
        if (op == 1) {
            int id = Validador::leerEntero("Ingrese ID del turno: ", 1, 999999);
            const Turno* t = arbolTurnos.buscarPorId(id);
            if (t == nullptr) {
                throw EntidadNoEncontradaException("No se encontro turno con ID #" + std::to_string(id));
            }
            std::cout << "\n" << *t
                      << "\n  Mascota: " << obtenerNombreMascota(t->getIdMascota())
                      << "\n  Veterinario: " << obtenerNombreVeterinario(t->getIdVeterinario()) << "\n";
        } else if (op == 2) {
            std::string fecha = Validador::leerFecha("Ingrese fecha (AAAA-MM-DD): ");
            ListaEnlazada<Turno> porFecha;
            arbolTurnos.obtenerPorFecha(fecha, porFecha);
            imprimirTablaTurnos(porFecha);
        } else if (op == 3) {
            int idM = Validador::leerEntero("Ingrese ID de Mascota: ", 1, 999999);
            ListaEnlazada<Turno> ordenados;
            arbolTurnos.obtenerOrdenados(ordenados);
            ListaEnlazada<Turno> filtrados;
            NodoLista<Turno>* actual = ordenados.getCabeza();
            while (actual != nullptr) {
                if (actual->dato.getIdMascota() == idM) {
                    filtrados.agregarAlFinal(actual->dato);
                }
                actual = actual->siguiente;
            }
            imprimirTablaTurnos(filtrados);
        } else {
            int idV = Validador::leerEntero("Ingrese ID de Veterinario: ", 1, 999999);
            ListaEnlazada<Turno> ordenados;
            arbolTurnos.obtenerOrdenados(ordenados);
            ListaEnlazada<Turno> filtrados;
            NodoLista<Turno>* actual = ordenados.getCabeza();
            while (actual != nullptr) {
                if (actual->dato.getIdVeterinario() == idV) {
                    filtrados.agregarAlFinal(actual->dato);
                }
                actual = actual->siguiente;
            }
            imprimirTablaTurnos(filtrados);
        }
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(e.what());
    }
}

// ============================================================================
// REPORTES Y ESTADÍSTICAS
// ============================================================================

void SistemaVeterinaria::reporteTurnosPorFecha() const {
    ConsolaUI::mostrarSubtitulo("REPORTE: AGENDA DE TURNOS POR FECHA");
    std::string fecha = Validador::leerFecha("Fecha a consultar (AAAA-MM-DD): ");
    ListaEnlazada<Turno> resultados;
    arbolTurnos.obtenerPorFecha(fecha, resultados);
    imprimirTablaTurnos(resultados);
}

void SistemaVeterinaria::reporteTurnosPorMascota() const {
    ConsolaUI::mostrarSubtitulo("REPORTE: HISTORIAL DE TURNOS POR MASCOTA");
    listarMascotas(true);
    if (mascotas.estaVacia()) return;

    int idM = Validador::leerEntero("\nID de Mascota: ", 1, 999999);
    const Mascota* m = buscarElementoPorIdConst(mascotas, idM);
    if (m == nullptr) {
        ConsolaUI::mostrarError("Mascota no encontrada.");
        return;
    }
    std::cout << "\nPaciente: " << *m << "\n\n";

    ListaEnlazada<Turno> ordenados;
    arbolTurnos.obtenerOrdenados(ordenados);
    ListaEnlazada<Turno> filtrados;
    NodoLista<Turno>* actual = ordenados.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getIdMascota() == idM) {
            filtrados.agregarAlFinal(actual->dato);
        }
        actual = actual->siguiente;
    }
    imprimirTablaTurnos(filtrados);
}

void SistemaVeterinaria::reporteTurnosPorVeterinario() const {
    ConsolaUI::mostrarSubtitulo("REPORTE: AGENDA POR VETERINARIO");
    listarVeterinarios(true);
    if (veterinarios.estaVacia()) return;

    int idV = Validador::leerEntero("\nID de Veterinario: ", 1, 999999);
    const Veterinario* v = buscarElementoPorIdConst(veterinarios, idV);
    if (v == nullptr) {
        ConsolaUI::mostrarError("Veterinario no encontrado.");
        return;
    }
    std::cout << "\nProfesional: " << *v << "\n\n";

    ListaEnlazada<Turno> ordenados;
    arbolTurnos.obtenerOrdenados(ordenados);
    ListaEnlazada<Turno> filtrados;
    NodoLista<Turno>* actual = ordenados.getCabeza();
    while (actual != nullptr) {
        if (actual->dato.getIdVeterinario() == idV) {
            filtrados.agregarAlFinal(actual->dato);
        }
        actual = actual->siguiente;
    }
    imprimirTablaTurnos(filtrados);
}

void SistemaVeterinaria::mostrarEstadisticasGenerales() const {
    ConsolaUI::mostrarSubtitulo("ESTADISTICAS GENERALES DEL SISTEMA");

    int mascActivas = 0, mascBajas = 0;
    NodoLista<Mascota>* pm = mascotas.getCabeza();
    while (pm != nullptr) {
        if (pm->dato.isActivo()) mascActivas++; else mascBajas++;
        pm = pm->siguiente;
    }

    int vetActivos = 0, vetBajas = 0;
    NodoLista<Veterinario>* pv = veterinarios.getCabeza();
    while (pv != nullptr) {
        if (pv->dato.isActivo()) vetActivos++; else vetBajas++;
        pv = pv->siguiente;
    }

    // Estadísticas calculadas recursivamente sobre el Árbol ABB
    int tProgramados = arbolTurnos.contarPorEstado("Programado");
    int tAtendidos   = arbolTurnos.contarPorEstado("Atendido");
    int tCancelados  = arbolTurnos.contarPorEstado("Cancelado");

    std::cout << Color::BOLD << "  Entidades:\n" << Color::RESET;
    std::cout << "    Mascotas     : " << mascotas.tamanio()
              << " (" << mascActivas << " activas, " << mascBajas << " dadas de baja)\n";
    std::cout << "    Veterinarios : " << veterinarios.tamanio()
              << " (" << vetActivos << " activos, " << vetBajas << " dados de baja)\n\n";

    std::cout << Color::BOLD << "  Turnos (calculados recursivamente desde el ABB):\n" << Color::RESET;
    std::cout << "    Total nodos en ABB : " << arbolTurnos.totalNodos()
              << " (altura del arbol: " << arbolTurnos.altura() << ")\n";
    std::cout << "    Programados        : " << Color::VERDE << tProgramados << Color::RESET << "\n";
    std::cout << "    Atendidos          : " << Color::CIAN << tAtendidos << Color::RESET << "\n";
    std::cout << "    Cancelados         : " << Color::ROJO << tCancelados << Color::RESET << "\n\n";

    std::cout << Color::BOLD << "  Memoria (contadores estaticos de instancias):\n" << Color::RESET;
    std::cout << "    Mascotas en memoria     : " << Mascota::getInstanciasEnMemoria() << "\n";
    std::cout << "    Veterinarios en memoria : " << Veterinario::getInstanciasEnMemoria() << "\n";
    std::cout << "    Turnos en memoria       : " << Turno::getInstanciasEnMemoria() << "\n";
}
