// ============================================================
// LibroFisico.h — Subclase: Material Físico con Localización
// SmartLib v2.0 | POO II | C++17
// ============================================================
#ifndef LIBRO_FISICO_H
#define LIBRO_FISICO_H

#include "MaterialBibliotecario.h"

/**
 * @class LibroFisico
 * @brief Representa un libro impreso con localización física en estante.
 */
class LibroFisico : public MaterialBibliotecario {
 private:
  std::string pasillo_;  ///< Identificador del pasillo en la sala
  std::string estante_;  ///< Código de estante dentro del pasillo

 public:
  LibroFisico(const std::string& isbn,
              const std::string& titulo,
              const std::string& autor,
              int anio,
              const std::string& pasillo,
              const std::string& estante)
      : MaterialBibliotecario(isbn, titulo, autor, anio),
        pasillo_(pasillo),
        estante_(estante) {}

  std::string getPasillo()    const { return pasillo_; }
  std::string getEstante()    const { return estante_; }
  std::string getUbicacion()  const { return "Pasillo " + pasillo_ + " - Estante " + estante_; }

  std::string getTipo() const override { return "Libro Fisico"; }
};

#endif  // LIBRO_FISICO_H
