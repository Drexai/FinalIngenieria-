# VetTurnos — Sistema de Gestión de Turnos Veterinarios (C++)

Aplicación de consola modular en C++ orientada a objetos para administrar **Mascotas**, **Veterinarios** y la asignación de **Turnos**, siguiendo las prácticas y patrones de la carpeta `Conocimientos` (POO, encapsulamiento, operadores, `friend`, `static`, templates, excepciones propias, listas enlazadas, árboles ABB, recursión y persistencia en archivos).

---

## Arquitectura y Estructura de Archivos

```text
FinalIngenieria-/
├── VetTurnos.cbp          # Proyecto de Code::Blocks (abrir y compilar con F9)
├── include/               # Headers públicos (.h) y templates (.h)
│   ├── Mascota.h          # Entidad 1 (módulo independiente)
│   ├── Veterinario.h      # Entidad 2 (módulo independiente)
│   ├── Turno.h            # Clase relación (módulo independiente)
│   ├── Excepciones.h      # Jerarquía propia heredada de std::exception
│   ├── ListaEnlazada.h    # Template de estructura Lista + funciones template
│   ├── RepositorioArchivo.h # Template genérico de persistencia en archivos
│   ├── ArbolTurnos.h      # Árbol Binario de Búsqueda (ABB) con recursión
│   ├── Validador.h        # Lectura segura y validación de formatos/fechas
│   ├── ConsolaUI.h        # Colores ANSI, tablas alineadas y limpieza
│   └── SistemaVeterinaria.h # Controlador de ABML, reglas de negocio y reportes
├── src/                   # Implementaciones (.cpp) y main.cpp
├── data/                  # Archivos de ejemplo y persistencia (.txt)
└── README.md              # Documentación de diseño y defensa
```

---

## Diagrama de Clases

```mermaid
classDiagram
    class Mascota {
        -int id
        -string nombre
        -string especie
        -string raza
        -int edad
        -string nombreDuenio
        -string telefonoDuenio
        -bool activo
        -static int instanciasEnMemoria
        +Mascota(...)
        +~Mascota()
        +serializar() string
        +deserializar(linea) Mascota$
        +operator==(otra) bool
        +operator<<(os, m) ostream&
    }

    class Veterinario {
        -int id
        -string matricula
        -string nombre
        -string especialidad
        -string telefono
        -bool activo
        -static int instanciasEnMemoria
        +Veterinario(...)
        +~Veterinario()
        +serializar() string
        +deserializar(linea) Veterinario$
        +operator==(otro) bool
        +operator<<(os, v) ostream&
    }

    class Turno {
        -int id
        -int idMascota
        -int idVeterinario
        -string fecha
        -string hora
        -string motivo
        -string estado
        -static int instanciasEnMemoria
        +Turno(...)
        +~Turno()
        +operator==(otro) bool
        +operator<(otro) bool
        +operator<<(os, t) ostream&
        +tienenConflictoHorario(t1, t2) bool
    }

    class ListaEnlazada~T~ {
        -NodoLista~T~* cabeza
        -NodoLista~T~* cola
        -int cantidad
        +agregarAlFinal(elem)
        +eliminarEn(indice)
        +obtener(indice) T&
        +limpiar()
    }

    class RepositorioArchivo~T~ {
        -string rutaArchivo
        +guardar(lista)
        +cargar(lista)
    }

    class ArbolTurnos {
        -NodoArbolTurno* raiz
        +insertar(t)
        +obtenerOrdenados(salida)
        +obtenerPorFecha(fecha, salida)
        +buscarPorId(id) Turno*
        +contarPorEstado(estado) int
        +guardarEstructura(ruta)
        +cargarEstructura(ruta) bool
    }

    class SistemaVeterinaria {
        -ListaEnlazada~Mascota~ mascotas
        -ListaEnlazada~Veterinario~ veterinarios
        -ListaEnlazada~Turno~ turnos
        -ArbolTurnos arbolTurnos
        +asignarTurno()
        +cancelarTurno()
        +reprogramarTurno()
        +mostrarEstadisticasGenerales()
    }

    class VeterinariaException {
        <<std::exception>>
        #string mensaje
        +what() const char*
    }

    SistemaVeterinaria *-- "1" ArbolTurnos
    SistemaVeterinaria *-- "3" ListaEnlazada
    SistemaVeterinaria ..> RepositorioArchivo
    SistemaVeterinaria ..> VeterinariaException
    ArbolTurnos o-- Turno
    Turno --> Mascota : idMascota
    Turno --> Veterinario : idVeterinario
```

---

## Decisiones de Diseño (Guía para Defensa Oral)

1. **Módulos independientes por entidad (`.h` + `.cpp`)**: `Mascota`, `Veterinario` y `Turno` están encapsuladas en sus propios archivos de interfaz (`include/`) e implementación (`src/`), compilados y enlazados por el proyecto de Code::Blocks (`VetTurnos.cbp`).
2. **POO, `static`, operadores y `friend`**:
   - Cada entidad encapsula sus atributos privados, valida invariantes en los setters, define constructores sobrecargados, constructor de copia, operador `=`, destructor y un contador `static int instanciasEnMemoria`.
   - Sobrecarga de `==` (identidad por ID), `<` en `Turno` (orden cronológico `fecha -> hora -> id` para el ABB) y `<<` como `friend` para formateo directo.
   - Función `friend tienenConflictoHorario(const Turno&, const Turno&)` que accede directamente a los miembros privados de dos turnos para detectar superposición de veterinario o mascota en la misma fecha/hora cuando ambos están `"Programado"`.
3. **Baja lógica e integridad referencial**: `Mascota` y `Veterinario` utilizan el flag `activo` para bajas lógicas (y reactivación), preservando el historial de turnos existentes sin dejar referencias huérfanas.
4. **Templates reutilizados**: `RepositorioArchivo<T>` generaliza lectura/escritura en texto delimitado por `|` para las tres clases; `ListaEnlazada<T>` implementa una lista dinámica propia sin STL; `buscarElementoPorId<T>` y `calcularSiguienteId<T>` evitan código duplicado.
5. **ABB con recursión y persistencia estructural**: `ArbolTurnos` indexa los turnos cronológicamente (`operator<`). Sus recorridos recursivos permiten listar en orden (`InOrden`), filtrar por fecha con poda, contar por estado, calcular altura y persistir la topología exacta del árbol en `data/arbol_turnos.txt` mediante recorrido `PreOrden`.
6. **Excepciones y validación defensiva**: Jerarquía `VeterinariaException` (`ArchivoException`, `IdDuplicadoException`, `DatoInvalidoException`, `EntidadNoEncontradaException`, `TurnoOcupadoException`) capturada en bloques `try/catch` ordenados de específico a general. `Validador` lee con `std::getline` y valida enteros, textos sin `|`, teléfonos, horas `HH:MM` y fechas reales `AAAA-MM-DD` (incluyendo años bisiestos).

---

## Compilación y Ejecución (Code::Blocks)

1. Abrir `VetTurnos.cbp` directamente en **Code::Blocks**.
2. Compilar y ejecutar con **Build and run (`F9`)**.

El proyecto ya viene configurado con `-std=c++17`, directorio de headers `include/` y directorio de trabajo en la raíz (`.`). Al iniciar, el sistema carga automáticamente los datos de ejemplo desde `data/mascotas.txt`, `data/veterinarios.txt`, `data/turnos.txt` y `data/arbol_turnos.txt`.
