// ============================================================
// Prestamo.h — Entidad de Asociación: Transacción Bibliotecaria
// SmartLib v2.0 | POO II | C++17
// ============================================================
#ifndef PRESTAMO_H
#define PRESTAMO_H

#include <string>
#include <iostream>
#include <memory>
#include "Persona.h"
#include "MaterialBibliotecario.h"

/**
 * @class Prestamo
 * @brief Modela la entidad de asociación entre un usuario y un material.
 *
 * Centraliza la lógica de cálculo de mora y seguimiento del ciclo
 * de vida de cada transacción bibliotecaria. Emplea punteros
 * compartidos (std::shared_ptr) para garantizar la vigencia de
 * los objetos referenciados durante toda la vida del préstamo.
 */
class Prestamo {
 private:
  std::string id_prestamo_;                      ///< Identificador único del préstamo
  std::shared_ptr<Persona>               usuario_;   ///< Referencia al usuario
  std::shared_ptr<MaterialBibliotecario> material_;  ///< Referencia al material
  std::string fecha_salida_;                     ///< Fecha de inicio (formato YYYY-MM-DD)
  std::string fecha_dev_pactada_;                ///< Fecha de devolución acordada
  std::string fecha_dev_real_;                   ///< Fecha real de devolución (vacío = activo)
  int         dias_retraso_;                     ///< Calculado al devolver
  double      penalidad_;                        ///< Monto total de mora calculada
  bool        esta_activo_;                      ///< true = préstamo en curso

 public:
  Prestamo(const std::string& id,
           std::shared_ptr<Persona> usuario,
           std::shared_ptr<MaterialBibliotecario> material,
           const std::string& fecha_salida,
           const std::string& fecha_dev_pactada)
      : id_prestamo_(id),
        usuario_(std::move(usuario)),
        material_(std::move(material)),
        fecha_salida_(fecha_salida),
        fecha_dev_pactada_(fecha_dev_pactada),
        dias_retraso_(0),
        penalidad_(0.0),
        esta_activo_(true) {}

  // ─── Getters ────────────────────────────────────────────────
  std::string getIdPrestamo()      const { return id_prestamo_; }
  std::string getFechaSalida()     const { return fecha_salida_; }
  std::string getFechaDevPactada() const { return fecha_dev_pactada_; }
  std::string getFechaDevReal()    const { return fecha_dev_real_; }
  double      getPenalidad()       const { return penalidad_; }
  bool        isActivo()           const { return esta_activo_; }
  std::shared_ptr<Persona>               getUsuario()   const { return usuario_; }
  std::shared_ptr<MaterialBibliotecario> getMaterial()  const { return material_; }

  /**
   * @brief Registra la devolución y calcula la penalidad si corresponde.
   * @param fecha_real Fecha real de devolución (YYYY-MM-DD).
   * @param dias_retraso Días de retraso calculados externamente.
   * @return Monto de penalidad generada.
   */
  double registrarDevolucion(const std::string& fecha_real, int dias_retraso) {
    fecha_dev_real_ = fecha_real;
    dias_retraso_   = dias_retraso;
    esta_activo_    = false;

    // Delega el cálculo de la tarifa al método polimórfico del usuario
    penalidad_ = usuario_->calcularTarifaMora(dias_retraso_);

    // Actualiza estado del material y contador del usuario
    material_->cambiarEstado(EstadoMaterial::kDisponible);
    usuario_->registrarDevolucion();

    return penalidad_;
  }

  /**
   * @brief Imprime el resumen completo de la transacción en consola.
   */
  void mostrarResumen() const {
    std::cout << "━━━━ Préstamo ID: " << id_prestamo_ << " ━━━━\n"
              << "  Usuario  : " << usuario_->getNombre()
              << " (" << usuario_->getUid() << ")\n"
              << "  Material : " << material_->getTitulo()
              << " [" << material_->getTipo() << "]\n"
              << "  Salida   : " << fecha_salida_
              << "  | Dev. Pactada: " << fecha_dev_pactada_ << "\n"
              << "  Estado   : " << (esta_activo_ ? "ACTIVO" : "CERRADO")
              << ((!esta_activo_ && dias_retraso_ > 0)
                  ? "  | Retraso: " + std::to_string(dias_retraso_) + " días"
                    + "  | Penalidad: $" + std::to_string(penalidad_)
                  : "")
              << "\n";
  }
};

#endif  // PRESTAMO_H
