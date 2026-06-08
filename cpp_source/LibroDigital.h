// ============================================================
// LibroDigital.h — Subclase: Material Digital con URL
// SmartLib v2.0 | POO II | C++17
// ============================================================
#ifndef LIBRO_DIGITAL_H
#define LIBRO_DIGITAL_H

#include "MaterialBibliotecario.h"

/**
 * @class LibroDigital
 * @brief Representa un recurso bibliográfico en formato digital.
 */
class LibroDigital : public MaterialBibliotecario {
 private:
  std::string url_;       ///< Enlace de acceso al recurso digital
  double tamano_mb_;      ///< Tamaño del archivo en megabytes

 public:
  LibroDigital(const std::string& uuid,
               const std::string& titulo,
               const std::string& autor,
               int anio,
               const std::string& url,
               double tamano_mb)
      : MaterialBibliotecario(uuid, titulo, autor, anio),
        url_(url),
        tamano_mb_(tamano_mb) {}

  std::string getUrl()      const { return url_; }
  double      getTamanoMB() const { return tamano_mb_; }

  std::string getTipo() const override { return "Libro Digital"; }
};

#endif  // LIBRO_DIGITAL_H
