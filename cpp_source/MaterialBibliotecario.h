// ============================================================
// MaterialBibliotecario.h — Clase Abstracta: Inventario Base
// SmartLib v2.0 | POO II | C++17
// ============================================================
#ifndef MATERIAL_BIBLIOTECARIO_H
#define MATERIAL_BIBLIOTECARIO_H

#include <string>
#include <iostream>

/**
 * @enum EstadoMaterial
 * @brief Estados transaccionales del ciclo de vida de un material.
 */
enum class EstadoMaterial {
  kDisponible,
  kPrestado,
  kReservado,
  kEnMantenimiento
};

/**
 * @brief Convierte EstadoMaterial a su representación string.
 */
inline std::string estadoToString(EstadoMaterial estado) {
  switch (estado) {
    case EstadoMaterial::kDisponible:        return "Disponible";
    case EstadoMaterial::kPrestado:          return "Prestado";
    case EstadoMaterial::kReservado:         return "Reservado";
    case EstadoMaterial::kEnMantenimiento:   return "En Mantenimiento";
    default:                                 return "Desconocido";
  }
}

/**
 * @class MaterialBibliotecario
 * @brief Clase abstracta pura para todos los materiales del catálogo.
 *
 * Jerarquía de herencia: MaterialBibliotecario ← LibroFisico
 *                                              ← LibroDigital
 * Aplica el Principio de Inversión de Dependencias (DIP) permitiendo
 * que Biblioteca opere sobre punteros a la clase base sin conocer
 * el tipo concreto en tiempo de compilación.
 */
class MaterialBibliotecario {
 protected:
  std::string id_;        ///< ISBN (libros físicos) o UUID (libros digitales)
  std::string titulo_;    ///< Título de la publicación
  std::string autor_;     ///< Autor(es) de la obra
  int anio_;              ///< Año de publicación
  EstadoMaterial estado_; ///< Estado transaccional actual

 public:
  MaterialBibliotecario(const std::string& id,
                        const std::string& titulo,
                        const std::string& autor,
                        int anio)
      : id_(id), titulo_(titulo), autor_(autor), anio_(anio),
        estado_(EstadoMaterial::kDisponible) {}

  virtual ~MaterialBibliotecario() = default;

  // ─── Getters encapsulados ───────────────────────────────────
  std::string    getId()     const { return id_; }
  std::string    getTitulo() const { return titulo_; }
  std::string    getAutor()  const { return autor_; }
  int            getAnio()   const { return anio_; }
  EstadoMaterial getEstado() const { return estado_; }
  bool           isDisponible() const {
    return estado_ == EstadoMaterial::kDisponible;
  }

  /**
   * @brief Actualiza el estado transaccional del material.
   * @param nuevo_estado Nuevo estado a asignar.
   */
  void cambiarEstado(EstadoMaterial nuevo_estado) {
    estado_ = nuevo_estado;
  }

  /**
   * @brief Despliega información básica del material en consola.
   */
  void getInfo() const {
    std::cout << "ID: "     << id_
              << " | Título: " << titulo_
              << " | Autor: "  << autor_
              << " | Año: "    << anio_
              << " | Estado: " << estadoToString(estado_)
              << " | Tipo: "   << getTipo()
              << std::endl;
  }

  // ─── Método virtual puro ─────────────────────────────────────
  /**
   * @brief Retorna el tipo específico del material.
   * @return "Libro Físico" o "Libro Digital".
   */
  virtual std::string getTipo() const = 0;
};

#endif  // MATERIAL_BIBLIOTECARIO_H
