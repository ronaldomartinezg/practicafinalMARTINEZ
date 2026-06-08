// ============================================================
// Biblioteca.h — Contenedor Principal: Orquestador SmartLib
// SmartLib v2.0 | POO II | C++17
// Gestión con std::vector, std::shared_ptr y algoritmos STL
// ============================================================
#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <vector>
#include <memory>
#include <algorithm>
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "Persona.h"
#include "MaterialBibliotecario.h"
#include "Prestamo.h"

/**
 * @class Biblioteca
 * @brief Clase contenedora principal y motor transaccional del sistema.
 *
 * Relaciones UML implementadas:
 *  - Composición con Persona (1 a 0..*): la destrucción de Biblioteca
 *    libera automáticamente todos los usuarios via shared_ptr.
 *  - Composición con MaterialBibliotecario (1 a 0..*): ídem para catálogo.
 *  - Agregación con Prestamo (1 a *): los préstamos pueden ser
 *    referenciados externamente sin perder vigencia.
 *
 * Aplica el Principio OCP: nuevos tipos de Persona o Material
 * no requieren modificar esta clase.
 */
class Biblioteca {
 private:
  std::string nombre_institucion_;

  /// Composición: Biblioteca posee los usuarios
  std::vector<std::shared_ptr<Persona>> lista_usuarios_;

  /// Composición: Biblioteca posee el catálogo
  std::vector<std::shared_ptr<MaterialBibliotecario>> catalogo_;

  /// Agregación: registro histórico de transacciones
  std::vector<std::shared_ptr<Prestamo>> prestamos_;

  int contador_prestamos_ = 0;  ///< Secuencia para IDs únicos

  // ─── Helpers privados ───────────────────────────────────────

  /// Genera un ID único de préstamo correlativo
  std::string generarIdPrestamo() {
    std::ostringstream oss;
    oss << "PRE-" << std::setw(4) << std::setfill('0') << ++contador_prestamos_;
    return oss.str();
  }

 public:
  explicit Biblioteca(const std::string& nombre)
      : nombre_institucion_(nombre) {}

  // ─── Gestión de Usuarios ────────────────────────────────────

  /**
   * @brief Registra un nuevo usuario en el sistema.
   * @param usuario Puntero compartido al objeto derivado de Persona.
   * @throws std::invalid_argument si el UID ya existe.
   */
  void registrarUsuario(std::shared_ptr<Persona> usuario) {
    if (!usuario) throw std::invalid_argument("Puntero de usuario nulo.");
    // Validar unicidad de UID mediante lambda con find_if
    auto it = std::find_if(lista_usuarios_.begin(), lista_usuarios_.end(),
        [&](const std::shared_ptr<Persona>& u) {
          return u->getUid() == usuario->getUid();
        });
    if (it != lista_usuarios_.end()) {
      std::cerr << "  [ERROR] UID " << usuario->getUid()
                << " ya se encuentra registrado.\n";
      return;
    }
    lista_usuarios_.push_back(usuario);
    std::cout << "  [OK] Usuario '" << usuario->getNombre()
              << "' registrado con éxito.\n";
  }

  // ─── Gestión de Catálogo ─────────────────────────────────────

  /**
   * @brief Agrega un material al catálogo del sistema.
   * @param material Puntero compartido al material (físico o digital).
   */
  void registrarMaterial(std::shared_ptr<MaterialBibliotecario> material) {
    if (!material) throw std::invalid_argument("Puntero de material nulo.");
    catalogo_.push_back(material);
    std::cout << "  [OK] Material '" << material->getTitulo()
              << "' (" << material->getTipo() << ") catalogado.\n";
  }

  // ─── Motor de Transacciones ──────────────────────────────────

  /**
   * @brief Ejecuta el flujo completo de un préstamo bibliográfico.
   * @param uid_usuario    UID del usuario solicitante.
   * @param id_material    ID del material solicitado.
   * @param fecha_salida   Fecha de inicio del préstamo.
   * @param fecha_devolver Fecha comprometida de devolución.
   * @return true si el préstamo se realizó exitosamente.
   */
  bool realizarPrestamo(const std::string& uid_usuario,
                        const std::string& id_material,
                        const std::string& fecha_salida,
                        const std::string& fecha_devolver) {
    // Paso 1: Consultar disponibilidad (<<include>> del diagrama de CU)
    auto usuario  = buscarUsuarioPorUid(uid_usuario);
    auto material = buscarMaterialPorId(id_material);

    if (!usuario) {
      std::cerr << "  [ERROR] Usuario no encontrado: " << uid_usuario << "\n";
      return false;
    }
    if (!material) {
      std::cerr << "  [ERROR] Material no encontrado: " << id_material << "\n";
      return false;
    }
    if (!material->isDisponible()) {
      std::cerr << "  [ERROR] Material no disponible. Estado: "
                << estadoToString(material->getEstado()) << "\n";
      return false;
    }

    // Paso 2: Verificar cuota (<<extend>> Aplicar Restricción)
    if (!usuario->registrarNuevoPrestamo()) {
      std::cerr << "  [RESTRICCION] " << usuario->getNombre()
                << " ha alcanzado su límite de "
                << usuario->getMaxLibros() << " préstamos.\n";
      return false;
    }

    // Paso 3: Cambiar estado del material
    material->cambiarEstado(EstadoMaterial::kPrestado);

    // Paso 4: Crear registro de préstamo
    auto prestamo = std::make_shared<Prestamo>(
        generarIdPrestamo(), usuario, material, fecha_salida, fecha_devolver);
    prestamos_.push_back(prestamo);

    std::cout << "  [PRESTAMO] " << prestamo->getIdPrestamo()
              << " | " << usuario->getNombre()
              << " ← '" << material->getTitulo() << "'\n"
              << "     Devolución pactada: " << fecha_devolver << "\n";
    return true;
  }

  /**
   * @brief Registra la devolución de un préstamo activo.
   * @param id_prestamo   ID del préstamo a cerrar.
   * @param fecha_real    Fecha efectiva de devolución.
   * @param dias_retraso  Días de retraso (0 si es puntual).
   * @return Monto de penalidad generada (0.0 si no hay mora).
   */
  double devolverLibro(const std::string& id_prestamo,
                       const std::string& fecha_real,
                       int dias_retraso = 0) {
    auto it = std::find_if(prestamos_.begin(), prestamos_.end(),
        [&](const std::shared_ptr<Prestamo>& p) {
          return p->getIdPrestamo() == id_prestamo && p->isActivo();
        });

    if (it == prestamos_.end()) {
      std::cerr << "  [ERROR] Préstamo activo no encontrado: " << id_prestamo << "\n";
      return -1.0;
    }

    double penalidad = (*it)->registrarDevolucion(fecha_real, dias_retraso);

    std::cout << "  [DEVOLUCION] Préstamo " << id_prestamo << " cerrado.\n";
    if (dias_retraso > 0) {
      std::cout << "  [MORA] Retraso: " << dias_retraso
                << " días | Penalidad: $" << std::fixed
                << std::setprecision(2) << penalidad << "\n";
    } else {
      std::cout << "  [OK] Devolución puntual. Sin penalidad.\n";
    }
    return penalidad;
  }

  // ─── Motor de Búsqueda ───────────────────────────────────────

  /**
   * @brief Busca materiales por título, autor o ambos (búsqueda parcial).
   * @param query Cadena de búsqueda (case-insensitive básico).
   */
  void buscarMaterial(const std::string& query) const {
    std::cout << "\n=== RESULTADOS DE BÚSQUEDA: \"" << query << "\" ===\n";
    bool encontrado = false;
    for (const auto& m : catalogo_) {
      // Búsqueda en título y autor (coincidencia parcial)
      if (m->getTitulo().find(query) != std::string::npos ||
          m->getAutor().find(query)  != std::string::npos) {
        m->getInfo();
        encontrado = true;
      }
    }
    if (!encontrado) {
      std::cout << "  Sin resultados para: " << query << "\n";
    }
  }

  // ─── Reportes y Auditoría ───────────────────────────────────

  /**
   * @brief Muestra el reporte completo de todos los usuarios.
   */
  void desplegarUsuarios() const {
    std::cout << "\n╔══════ REPORTE DE USUARIOS ─ "
              << nombre_institucion_ << " ══════╗\n";
    for (const auto& u : lista_usuarios_) {
      std::cout << "  ";
      u->mostrarPerfil();
    }
    std::cout << "╚════════════════════════════════════════════╝\n";
  }

  /**
   * @brief Muestra el inventario completo del catálogo.
   */
  void desplegarCatalogo() const {
    std::cout << "\n╔══════ CATÁLOGO BIBLIOGRÁFICO ══════╗\n";
    for (const auto& m : catalogo_) {
      std::cout << "  ";
      m->getInfo();
    }
    std::cout << "╚════════════════════════════════════╝\n";
  }

  /**
   * @brief Genera reporte de auditoría de préstamos y lo persiste en CSV.
   * @param archivo Ruta del archivo de salida.
   */
  void generarReporteAuditoria(const std::string& archivo = "auditoria.csv") const {
    std::cout << "\n╔══════ REPORTE DE AUDITORÍA DE PRÉSTAMOS ══════╗\n";
    for (const auto& p : prestamos_) {
      p->mostrarResumen();
    }
    std::cout << "╚═══════════════════════════════════════════════╝\n";

    // Persistencia en disco (CSV)
    std::ofstream ofs(archivo);
    if (!ofs.is_open()) {
      std::cerr << "  [ERROR] No se pudo abrir: " << archivo << "\n";
      return;
    }
    ofs << "ID_PRESTAMO,USUARIO,UID_USUARIO,MATERIAL,TIPO,FECHA_SALIDA,"
           "FECHA_PACTADA,FECHA_REAL,DIAS_RETRASO,PENALIDAD,ESTADO\n";
    for (const auto& p : prestamos_) {
      ofs << p->getIdPrestamo()                          << ","
          << p->getUsuario()->getNombre()                << ","
          << p->getUsuario()->getUid()                   << ","
          << p->getMaterial()->getTitulo()               << ","
          << p->getMaterial()->getTipo()                 << ","
          << p->getFechaSalida()                         << ","
          << p->getFechaDevPactada()                     << ","
          << p->getFechaDevReal()                        << ","
          << (p->isActivo() ? "N/A" : std::to_string(0))<< ","
          << std::fixed << std::setprecision(2)
          << p->getPenalidad()                           << ","
          << (p->isActivo() ? "ACTIVO" : "CERRADO")      << "\n";
    }
    std::cout << "  [OK] Auditoría persistida en: " << archivo << "\n";
  }

  // ─── Buscadores internos (helpers) ──────────────────────────

  std::shared_ptr<Persona> buscarUsuarioPorUid(const std::string& uid) const {
    auto it = std::find_if(lista_usuarios_.begin(), lista_usuarios_.end(),
        [&](const std::shared_ptr<Persona>& u) { return u->getUid() == uid; });
    return (it != lista_usuarios_.end()) ? *it : nullptr;
  }

  std::shared_ptr<MaterialBibliotecario> buscarMaterialPorId(const std::string& id) const {
    auto it = std::find_if(catalogo_.begin(), catalogo_.end(),
        [&](const std::shared_ptr<MaterialBibliotecario>& m) { return m->getId() == id; });
    return (it != catalogo_.end()) ? *it : nullptr;
  }
};

#endif  // BIBLIOTECA_H
