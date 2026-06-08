// ============================================================
// Estudiante.h — Subclase Concreta: Usuario de tipo Estudiante
// SmartLib v2.0 | POO II | C++17
// ============================================================
#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include "Persona.h"

/**
 * @class Estudiante
 * @brief Especialización concreta de Persona con políticas restrictivas.
 *
 * Política de negocio:
 *  - Máximo 3 préstamos simultáneos.
 *  - Período máximo de préstamo: 7 días.
 *  - Tarifa de mora: $1.50 USD por día de retraso.
 */
class Estudiante : public Persona {
 private:
  std::string codigo_estudiante_;  ///< Código matricular institucional
  std::string carrera_;            ///< Programa académico de inscripción

 public:
  /// Período máximo de préstamo para estudiantes (días)
  static constexpr int kPeriodoPrestamoDias = 7;

  /**
   * @brief Constructor de Estudiante.
   * @param uid       Identificador único del sistema.
   * @param nombre    Nombre completo.
   * @param codigo    Código de matrícula universitaria.
   * @param carrera   Carrera / programa académico.
   */
  Estudiante(const std::string& uid,
             const std::string& nombre,
             const std::string& codigo,
             const std::string& carrera)
      : Persona(uid, nombre, /*max_libros=*/3),
        codigo_estudiante_(codigo),
        carrera_(carrera) {}

  // ─── Getters adicionales ────────────────────────────────────
  std::string getCodigoEstudiante() const { return codigo_estudiante_; }
  std::string getCarrera()          const { return carrera_; }

  /**
   * @brief Implementación polimórfica: muestra perfil de estudiante.
   * @override
   */
  void mostrarPerfil() const override {
    std::cout << "[ESTUDIANTE]"
              << " UID: "      << uid_
              << " | Nombre: " << nombre_
              << " | Código: " << codigo_estudiante_
              << " | Carrera: "<< carrera_
              << " | Préstamos Activos: "
              << libros_prestados_actuales_ << "/"
              << max_libros_permitidos_
              << " | Período máx: " << kPeriodoPrestamoDias << " días"
              << std::endl;
  }

  /**
   * @brief Calcula la tarifa de mora para estudiantes ($1.50/día).
   * @param dias_retraso Días de retraso (valor negativo se trata como 0).
   * @return Monto de la penalidad.
   * @override
   */
  double calcularTarifaMora(int dias_retraso) const override {
    constexpr double kTarifaDiaria = 1.50;
    return (dias_retraso > 0) ? (dias_retraso * kTarifaDiaria) : 0.0;
  }
};

#endif  // ESTUDIANTE_H
