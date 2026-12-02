#include "../include/SistemaVeterinaria.h"
#include "../include/ConsolaUI.h"
#include "../include/Validador.h"
#include "../include/Excepciones.h"
#include <iostream>

// ============================================================================
// PROGRAMA PRINCIPAL - SISTEMA DE GESTIÓN DE TURNOS VETERINARIOS
// Importa las entidades compiladas como librerías estáticas independientes:
//   - libmascota.a (Mascota)
//   - libveterinario.a (Veterinario)
//   - libturno.a (Turno)
// ============================================================================

void menuMascotas(SistemaVeterinaria& sistema) {
    int op = -1;
    while (op != 0) {
        ConsolaUI::limpiarPantalla();
        ConsolaUI::mostrarTitulo("GESTION DE MASCOTAS (ABML)");
        std::cout << "  1. Alta de mascota\n"
                  << "  2. Baja logica de mascota\n"
                  << "  3. Reactivar mascota dada de baja\n"
                  << "  4. Modificar datos de mascota\n"
                  << "  5. Listar mascotas activas\n"
                  << "  6. Listar todas las mascotas (incluye bajas)\n"
                  << "  7. Consultar / buscar mascota\n"
                  << "  0. Volver al menu principal\n\n";
        op = Validador::leerEntero("Seleccione una opcion: ", 0, 7);

        if (op == 0) break;
        ConsolaUI::limpiarPantalla();
        switch (op) {
            case 1: sistema.altaMascota(); break;
            case 2: sistema.bajaLogicaMascota(); break;
            case 3: sistema.reactivarMascota(); break;
            case 4: sistema.modificarMascota(); break;
            case 5: sistema.listarMascotas(false); break;
            case 6: sistema.listarMascotas(true); break;
            case 7: sistema.consultarMascota(); break;
        }
        ConsolaUI::pausar();
    }
}

void menuVeterinarios(SistemaVeterinaria& sistema) {
    int op = -1;
    while (op != 0) {
        ConsolaUI::limpiarPantalla();
        ConsolaUI::mostrarTitulo("GESTION DE VETERINARIOS (ABML)");
        std::cout << "  1. Alta de veterinario\n"
                  << "  2. Baja logica de veterinario\n"
                  << "  3. Reactivar veterinario dado de baja\n"
                  << "  4. Modificar datos de veterinario\n"
                  << "  5. Listar veterinarios activos\n"
                  << "  6. Listar todos los veterinarios (incluye bajas)\n"
                  << "  7. Consultar / buscar veterinario\n"
                  << "  0. Volver al menu principal\n\n";
        op = Validador::leerEntero("Seleccione una opcion: ", 0, 7);

        if (op == 0) break;
        ConsolaUI::limpiarPantalla();
        switch (op) {
            case 1: sistema.altaVeterinario(); break;
            case 2: sistema.bajaLogicaVeterinario(); break;
            case 3: sistema.reactivarVeterinario(); break;
            case 4: sistema.modificarVeterinario(); break;
            case 5: sistema.listarVeterinarios(false); break;
            case 6: sistema.listarVeterinarios(true); break;
            case 7: sistema.consultarVeterinario(); break;
        }
        ConsolaUI::pausar();
    }
}

void menuTurnos(SistemaVeterinaria& sistema) {
    int op = -1;
    while (op != 0) {
        ConsolaUI::limpiarPantalla();
        ConsolaUI::mostrarTitulo("GESTION DE TURNOS VETERINARIOS");
        std::cout << "  1. Asignar nuevo turno\n"
                  << "  2. Cancelar turno\n"
                  << "  3. Reprogramar / modificar turno\n"
                  << "  4. Marcar turno como atendido\n"
                  << "  5. Eliminar turno fisicamente\n"
                  << "  6. Listar turnos ordenados cronologicamente (ABB InOrden)\n"
                  << "  7. Consultar / buscar turnos\n"
                  << "  0. Volver al menu principal\n\n";
        op = Validador::leerEntero("Seleccione una opcion: ", 0, 7);

        if (op == 0) break;
        ConsolaUI::limpiarPantalla();
        switch (op) {
            case 1: sistema.asignarTurno(); break;
            case 2: sistema.cancelarTurno(); break;
            case 3: sistema.reprogramarTurno(); break;
            case 4: sistema.marcarTurnoAtendido(); break;
            case 5: sistema.eliminarTurnoFisico(); break;
            case 6: sistema.listarTurnosCronologicos(); break;
            case 7: sistema.consultarTurno(); break;
        }
        ConsolaUI::pausar();
    }
}

void menuReportes(SistemaVeterinaria& sistema) {
    int op = -1;
    while (op != 0) {
        ConsolaUI::limpiarPantalla();
        ConsolaUI::mostrarTitulo("REPORTES Y ESTADISTICAS");
        std::cout << "  1. Turnos por fecha (agenda del dia)\n"
                  << "  2. Historial de turnos por mascota\n"
                  << "  3. Agenda de turnos por veterinario\n"
                  << "  4. Estadisticas generales del sistema y ABB\n"
                  << "  0. Volver al menu principal\n\n";
        op = Validador::leerEntero("Seleccione una opcion: ", 0, 4);

        if (op == 0) break;
        ConsolaUI::limpiarPantalla();
        switch (op) {
            case 1: sistema.reporteTurnosPorFecha(); break;
            case 2: sistema.reporteTurnosPorMascota(); break;
            case 3: sistema.reporteTurnosPorVeterinario(); break;
            case 4: sistema.mostrarEstadisticasGenerales(); break;
        }
        ConsolaUI::pausar();
    }
}

int main() {
    ConsolaUI::inicializarConsola();
    SistemaVeterinaria sistema("data");

    try {
        sistema.inicializarSistema();
    } catch (const VeterinariaException& e) {
        ConsolaUI::mostrarError(std::string("Error inicializando datos: ") + e.what());
        ConsolaUI::pausar();
    } catch (const std::exception& e) {
        ConsolaUI::mostrarError(std::string("Error inesperado: ") + e.what());
        ConsolaUI::pausar();
    } catch (...) {
        ConsolaUI::mostrarError("Error desconocido al iniciar el sistema.");
        ConsolaUI::pausar();
    }

    int opcion = -1;
    while (opcion != 0) {
        ConsolaUI::limpiarPantalla();
        ConsolaUI::mostrarTitulo("CLINICA VETERINARIA - SISTEMA DE GESTION DE TURNOS");
        std::cout << "  1. Gestion de Mascotas (ABML)\n"
                  << "  2. Gestion de Veterinarios (ABML)\n"
                  << "  3. Gestion de Turnos (Asignar / Cancelar / Reprogramar)\n"
                  << "  4. Reportes y Estadisticas\n"
                  << "  5. Guardar datos manualmente\n"
                  << "  0. Guardar y Salir\n\n";
        opcion = Validador::leerEntero("Seleccione una opcion: ", 0, 5);

        switch (opcion) {
            case 1:
                menuMascotas(sistema);
                break;
            case 2:
                menuVeterinarios(sistema);
                break;
            case 3:
                menuTurnos(sistema);
                break;
            case 4:
                menuReportes(sistema);
                break;
            case 5:
                try {
                    sistema.guardarTodo();
                    ConsolaUI::mostrarExito("Todos los archivos y el ABB fueron guardados.");
                } catch (const VeterinariaException& e) {
                    ConsolaUI::mostrarError(e.what());
                }
                ConsolaUI::pausar();
                break;
            case 0:
                try {
                    sistema.guardarTodo();
                    ConsolaUI::mostrarExito("Datos guardados. Hasta pronto!");
                } catch (const VeterinariaException& e) {
                    ConsolaUI::mostrarError(e.what());
                }
                break;
        }
    }

    return 0;
}
