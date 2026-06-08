// ============================================================
// Profesor.h — Subclase Concreta: Usuario de tipo Profesor
// SmartLib v2.0 | POO II | C++17
// ============================================================
#ifndef PROFESOR_H
#define PROFESOR_H

#include "Persona.h"

/**
 * @class Profesor
 * @brief Especialización concreta de Persona con privilegios ampliados.
 *
 * Política de negocio:
 *  - Máximo 10 préstamos simultáneos.
 *  - Período máximo de préstamo: 30 días.
 *  - Tarifa de mora: $0.50 USD por día de retraso.
 */
class Profesor : public Persona {
 private:
  std::string departamento_;     ///< Departamento académico de adscripción
  std::string especialidad_;     ///< Campo de investigación principal

 public:
  /// Período máximo de préstamo para profesores (días)
  static constexpr int kPeriodoPrestamoDias = 30;

  /**
   * @brief Constructor de Profesor.
   * @param uid           Identificador único del sistema.
   * @param nombre        Nombre completo con título académico.
   * @param departamento  Departamento de adscripción.
   * @param especialidad  Área de investigación.
   */
  Profesor(const std::string& uid,
           const std::string& nombre,
           const std::string& departamento,
           const std::string& especialidad = "Sin especificar")
      : Persona(uid, nombre, /*max_libros=*/10),
        departamento_(departamento),
        especialidad_(especialidad) {}

  // ─── Getters adicionales ────────────────────────────────────
  std::string getDepartamento() const { return departamento_; }
  std::string getEspecialidad() const { return especialidad_; }

  /**
   * @brief Implementación polimórfica: muestra perfil de profesor.
   * @override
   */
  void mostrarPerfil() const override {
    std::cout << "[PROFESOR]"
              << " UID: "           << uid_
              << " | Nombre: "      << nombre_
              << " | Depto.: "      << departamento_
              << " | Especialidad: "<< especialidad_
              << " | Préstamos Activos: "
              << libros_prestados_actuales_ << "/"
              << max_libros_permitidos_
              << " | Período máx: " << kPeriodoPrestamoDias << " días"
              << std::endl;
  }

  /**
   * @brief Calcula la tarifa de mora para profesores ($0.50/día).
   * @param dias_retraso Días de retraso.
   * @return Monto de la penalidad.
   * @override
   */
  double calcularTarifaMora(int dias_retraso) const override {
    constexpr double kTarifaDiaria = 0.50;
    return (dias_retraso > 0) ? (dias_retraso * kTarifaDiaria) : 0.0;
  }
};

#endif  // PROFESOR_H
