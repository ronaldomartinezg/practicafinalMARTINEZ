// ============================================================
// Persona.h — Clase Abstracta Pura: Entidad Base de Usuario
// SmartLib v2.0 | POO II | C++17
// Descripción: Define la interfaz polimórfica común para todos
//              los actores humanos del sistema bibliotecario.
// Estándar: Google C++ Style Guide
// ============================================================
#ifndef PERSONA_H
#define PERSONA_H

#include <string>
#include <iostream>

/**
 * @class Persona
 * @brief Clase abstracta pura que modela la entidad base de usuario.
 *
 * Implementa el patrón de Template Method implícitamente al obligar a
 * las subclases a definir el comportamiento polimórfico de mostrarPerfil()
 * y calcularTarifaMora(). Garantiza el Principio de Sustitución de
 * Liskov (LSP) al establecer un contrato uniforme.
 */
class Persona {
 protected:
  std::string uid_;                   ///< Identificador único del usuario
  std::string nombre_;                ///< Nombre completo
  int libros_prestados_actuales_;     ///< Contador de préstamos activos
  int max_libros_permitidos_;         ///< Cuota máxima según rol institucional

 public:
  /**
   * @brief Constructor parametrizado de Persona.
   * @param uid Identificador único (e.g. "E001", "P001")
   * @param nombre Nombre completo del usuario
   * @param max_libros Límite de préstamos simultáneos
   */
  Persona(const std::string& uid,
          const std::string& nombre,
          int max_libros)
      : uid_(uid),
        nombre_(nombre),
        libros_prestados_actuales_(0),
        max_libros_permitidos_(max_libros) {}

  /// @brief Destructor virtual: obligatorio para evitar memory leaks en jerarquías polimórficas.
  virtual ~Persona() = default;

  // ─── Getters encapsulados ───────────────────────────────────
  std::string getUid()    const { return uid_; }
  std::string getNombre() const { return nombre_; }
  int getLibrosPrestados() const { return libros_prestados_actuales_; }
  int getMaxLibros()       const { return max_libros_permitidos_; }

  /**
   * @brief Registra un nuevo préstamo si no se ha alcanzado el límite.
   * @return true si se registró correctamente, false si la cuota está llena.
   */
  bool registrarNuevoPrestamo() {
    if (libros_prestados_actuales_ < max_libros_permitidos_) {
      ++libros_prestados_actuales_;
      return true;
    }
    return false;
  }

  /**
   * @brief Decrementa el contador de préstamos activos al devolver un material.
   */
  void registrarDevolucion() {
    if (libros_prestados_actuales_ > 0) {
      --libros_prestados_actuales_;
    }
  }

  // ─── Métodos virtuales puros (contrato polimórfico) ─────────

  /**
   * @brief Despliega en consola el perfil completo del usuario.
   * @note Método virtual puro: obliga a implementación en subclases.
   */
  virtual void mostrarPerfil() const = 0;

  /**
   * @brief Calcula la tarifa de mora diferenciada por rol.
   * @param dias_retraso Número de días de retraso en la devolución.
   * @return Monto total de la penalidad en unidades monetarias.
   */
  virtual double calcularTarifaMora(int dias_retraso) const = 0;
};

#endif  // PERSONA_H
