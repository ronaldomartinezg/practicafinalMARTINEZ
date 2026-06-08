// ============================================================
// main.cpp — Punto de Entrada: Flujo de Demostración SmartLib
// SmartLib v2.0 | POO II | C++17
// Demuestra: polimorfismo dinámico, herencia, smart pointers,
//            STL, gestión de préstamos y reportes.
// Compilar: g++ -std=c++17 -Wall -Wextra -o smartlib main.cpp
// ============================================================

#include <iostream>
#include <memory>
#include <iomanip>

#include "Biblioteca.h"
#include "Estudiante.h"
#include "Profesor.h"
#include "LibroFisico.h"
#include "LibroDigital.h"

// ─── Separador visual de sección ────────────────────────────
void sectionHeader(const std::string& titulo) {
  std::cout << "\n\033[1;34m"
            << "╔══════════════════════════════════════════════╗\n"
            << "  " << titulo << "\n"
            << "╚══════════════════════════════════════════════╝\033[0m\n";
}

int main() {
  std::cout << "\033[1;32m"
            << "╔══════════════════════════════════════════════════╗\n"
            << "        SMARTLIB v2.0 — SISTEMA INICIADO           \n"
            << "     Programación Orientada a Objetos II — C++17   \n"
            << "╚══════════════════════════════════════════════════╝"
            << "\033[0m\n";

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 1: Instanciación de la Biblioteca (Contenedor)
  // ────────────────────────────────────────────────────────────
  sectionHeader("1. INICIALIZANDO BIBLIOTECA CENTRAL");
  Biblioteca smartLib("Biblioteca Central de Ingeniería — UNAP");

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 2: Registro de Usuarios (Polimorfismo en acción)
  //   - std::make_shared<T> garantiza gestión automática de memoria
  //   - Punteros base Persona* apuntan a objetos derivados
  // ────────────────────────────────────────────────────────────
  sectionHeader("2. REGISTRO DE USUARIOS");
  auto u1 = std::make_shared<Estudiante>("E001", "Carlos Mendoza",
                                         "20241045", "Ing. de Sistemas");
  auto u2 = std::make_shared<Estudiante>("E002", "Lucía Quispe",
                                         "20241088", "Ing. de Software");
  auto u3 = std::make_shared<Profesor>("P001", "Dr. Arthur Dynamic",
                                       "Cs. de la Computación",
                                       "Inteligencia Artificial");
  auto u4 = std::make_shared<Profesor>("P002", "Dra. Ana Torres",
                                       "Sistemas de Información",
                                       "Bases de Datos Distribuidas");

  smartLib.registrarUsuario(u1);
  smartLib.registrarUsuario(u2);
  smartLib.registrarUsuario(u3);
  smartLib.registrarUsuario(u4);
  // Prueba de duplicado
  smartLib.registrarUsuario(u1);

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 3: Registro de Catálogo (Herencia MaterialBibliotecario)
  // ────────────────────────────────────────────────────────────
  sectionHeader("3. REGISTRO DE CATÁLOGO BIBLIOGRÁFICO");
  auto m1 = std::make_shared<LibroFisico>(
      "978-0-13-468599-1", "C++ Primer (6th ed.)",
      "Lippman, Lajoie & Moo", 2023, "A", "E12");
  auto m2 = std::make_shared<LibroFisico>(
      "978-0-201-63361-0", "Design Patterns",
      "Gamma, Helm, Johnson & Vlissides", 1994, "B", "E05");
  auto m3 = std::make_shared<LibroDigital>(
      "UUID-D001", "Python Object-Oriented Programming",
      "Dusty Phillips", 2018,
      "https://biblioteca.unap.edu.pe/digital/python-oop.pdf", 24.5);
  auto m4 = std::make_shared<LibroDigital>(
      "UUID-D002", "UML Distilled (3rd ed.)",
      "Martin Fowler", 2004,
      "https://biblioteca.unap.edu.pe/digital/uml-distilled.pdf", 12.8);

  smartLib.registrarMaterial(m1);
  smartLib.registrarMaterial(m2);
  smartLib.registrarMaterial(m3);
  smartLib.registrarMaterial(m4);

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 4: Préstamos Transaccionales
  // ────────────────────────────────────────────────────────────
  sectionHeader("4. MÓDULO DE PRÉSTAMOS");
  smartLib.realizarPrestamo("E001", "978-0-13-468599-1",
                             "2026-06-01", "2026-06-08");
  smartLib.realizarPrestamo("E001", "UUID-D001",
                             "2026-06-01", "2026-06-08");
  smartLib.realizarPrestamo("P001", "978-0-201-63361-0",
                             "2026-06-01", "2026-07-01");
  smartLib.realizarPrestamo("P001", "UUID-D002",
                             "2026-06-01", "2026-07-01");

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 5: Reporte intermedio (polimorfismo: mostrarPerfil)
  // ────────────────────────────────────────────────────────────
  sectionHeader("5. ESTADO DEL SISTEMA TRAS PRÉSTAMOS");
  smartLib.desplegarUsuarios();
  smartLib.desplegarCatalogo();

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 6: Devoluciones (con y sin mora)
  // ────────────────────────────────────────────────────────────
  sectionHeader("6. MÓDULO DE DEVOLUCIONES");
  // Devolución puntual
  smartLib.devolverLibro("PRE-0001", "2026-06-08", 0);
  // Devolución con mora (5 días de retraso → Estudiante: $7.50)
  smartLib.devolverLibro("PRE-0002", "2026-06-13", 5);
  // Devolución con mora (3 días → Profesor: $1.50)
  smartLib.devolverLibro("PRE-0003", "2026-07-04", 3);

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 7: Demostración polimorfismo dinámico explícito
  //   Iterando sobre vector<shared_ptr<Persona>> invocando
  //   calcularTarifaMora() — resolución en tiempo de ejecución
  // ────────────────────────────────────────────────────────────
  sectionHeader("7. DEMOSTRACIÓN DE POLIMORFISMO DINÁMICO");
  std::cout << "\n  Simulando mora de 10 días para todos los usuarios:\n";
  std::vector<std::shared_ptr<Persona>> todos = {u1, u2, u3, u4};
  for (const auto& persona : todos) {
    // El compilador resuelve la vtable en runtime:
    // Estudiante::calcularTarifaMora() → $15.00
    // Profesor::calcularTarifaMora()   → $5.00
    std::cout << "  " << std::setw(25) << std::left
              << persona->getNombre()
              << " [" << (persona->getMaxLibros() == 3 ? "Estudiante" : "Profesor") << "]"
              << "  Mora(10d) = $"
              << std::fixed << std::setprecision(2)
              << persona->calcularTarifaMora(10) << "\n";
  }

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 8: Búsqueda en catálogo
  // ────────────────────────────────────────────────────────────
  sectionHeader("8. MOTOR DE BÚSQUEDA");
  smartLib.buscarMaterial("Python");
  smartLib.buscarMaterial("Fowler");

  // ────────────────────────────────────────────────────────────
  // SECCIÓN 9: Reporte de auditoría + persistencia CSV
  // ────────────────────────────────────────────────────────────
  sectionHeader("9. AUDITORÍA Y PERSISTENCIA");
  smartLib.generarReporteAuditoria("reporte_smartlib.csv");

  std::cout << "\n\033[1;32m[SmartLib v2.0 — Ejecución completada sin errores]\033[0m\n\n";
  return 0;
}
