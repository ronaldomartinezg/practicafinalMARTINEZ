"""
smartlib.py — Implementación Completa SmartLib v2.0 en Python 3.11+
====================================================================
Asignatura : Programación Orientada a Objetos II
Estándar   : PEP 8 | Type Hints (PEP 484) | Docstrings (PEP 257)
Paradigma  : POO con clases abstractas (abc), encapsulación con
             propiedades (@property) y polimorfismo dinámico.

Módulos del sistema:
  - Persona (ABC) → Estudiante, Profesor
  - MaterialBibliotecario (ABC) → LibroFisico, LibroDigital
  - Prestamo (entidad de asociación transaccional)
  - Biblioteca (orquestador, composición + agregación)
  - PersistenciaJSON (Desafío Avanzado: Opción A)
"""

from __future__ import annotations

import json
import csv
import os
import uuid
from abc import ABC, abstractmethod
from dataclasses import dataclass, field
from datetime import date, datetime
from enum import Enum, auto
from typing import Optional


# ════════════════════════════════════════════════════════════════
# ENUMERACIONES DE DOMINIO
# ════════════════════════════════════════════════════════════════

class EstadoMaterial(Enum):
    """Estados transaccionales del ciclo de vida de un material."""
    DISPONIBLE      = auto()
    PRESTADO        = auto()
    RESERVADO       = auto()
    EN_MANTENIMIENTO = auto()

    def __str__(self) -> str:
        return self.name.replace("_", " ").title()


# ════════════════════════════════════════════════════════════════
# JERARQUÍA DE USUARIOS: Persona (ABC) → Estudiante, Profesor
# ════════════════════════════════════════════════════════════════

class Persona(ABC):
    """
    Clase abstracta pura que define la interfaz común para todas
    las entidades humanas del sistema SmartLib.

    Encapsulación:
        - Atributos privados (__uid, __nombre) accedidos via @property.
        - Atributos protegidos (_libros_prestados, _max_libros)
          heredados por subclases.

    Polimorfismo dinámico:
        - mostrar_perfil() y calcular_tarifa_mora() son métodos
          abstractos cuya implementación se resuelve en tiempo de
          ejecución según el tipo real del objeto.
    """

    def __init__(self, uid: str, nombre: str, max_libros: int) -> None:
        self.__uid: str = uid                       # Privado absoluto
        self.__nombre: str = nombre                 # Privado absoluto
        self._libros_prestados_actuales: int = 0    # Protegido (subclases)
        self._max_libros_permitidos: int = max_libros  # Protegido

    # ── Propiedades encapsuladas (solo lectura) ──────────────────
    @property
    def uid(self) -> str:
        """Identificador único inmutable del usuario."""
        return self.__uid

    @property
    def nombre(self) -> str:
        """Nombre completo inmutable."""
        return self.__nombre

    @property
    def libros_prestados(self) -> int:
        """Contador actual de préstamos activos."""
        return self._libros_prestados_actuales

    @property
    def max_libros(self) -> int:
        """Cuota máxima de préstamos simultáneos según rol."""
        return self._max_libros_permitidos

    # ── Métodos de negocio concretos (estado compartido) ─────────
    def registrar_nuevo_prestamo(self) -> bool:
        """
        Incrementa el contador de préstamos si no se ha superado la cuota.

        Returns:
            True si el préstamo fue registrado; False si la cuota está llena.
        """
        if self._libros_prestados_actuales < self._max_libros_permitidos:
            self._libros_prestados_actuales += 1
            return True
        return False

    def registrar_devolucion(self) -> None:
        """Decrementa el contador de préstamos activos al devolver un material."""
        if self._libros_prestados_actuales > 0:
            self._libros_prestados_actuales -= 1

    def puede_pedir_prestamo(self) -> bool:
        """Verifica si el usuario tiene cuota disponible."""
        return self._libros_prestados_actuales < self._max_libros_permitidos

    # ── Interfaz abstracta (contrato polimórfico) ────────────────
    @abstractmethod
    def mostrar_perfil(self) -> None:
        """Despliega el perfil completo del usuario según su rol."""

    @abstractmethod
    def calcular_tarifa_mora(self, dias_retraso: int) -> float:
        """
        Calcula la penalidad económica por retraso según el rol institucional.

        Args:
            dias_retraso: Número de días de retraso (0 = sin mora).

        Returns:
            Monto total de la penalidad en moneda local.
        """

    def to_dict(self) -> dict:
        """Serializa la instancia a diccionario para persistencia JSON."""
        return {
            "uid": self.uid,
            "nombre": self.nombre,
            "tipo": self.__class__.__name__,
            "libros_prestados": self._libros_prestados_actuales,
            "max_libros": self._max_libros_permitidos,
        }

    def __repr__(self) -> str:
        return (f"{self.__class__.__name__}(uid={self.uid!r}, "
                f"nombre={self.nombre!r})")


# ────────────────────────────────────────────────────────────────
class Estudiante(Persona):
    """
    Representación de un usuario de tipo Estudiante.

    Política de negocio:
        - Máximo 3 préstamos simultáneos.
        - Período máximo de préstamo: 7 días.
        - Tarifa de mora: S/. 1.50 por día de retraso.
    """

    PERIODO_PRESTAMO_DIAS: int = 7
    TARIFA_MORA_DIARIA: float = 1.50

    def __init__(
        self,
        uid: str,
        nombre: str,
        codigo_estudiante: str,
        carrera: str,
    ) -> None:
        super().__init__(uid, nombre, max_libros=3)
        self.codigo_estudiante: str = codigo_estudiante
        self.carrera: str = carrera

    def mostrar_perfil(self) -> None:
        """Implementación polimórfica del perfil de estudiante."""
        print(
            f"[ESTUDIANTE] UID: {self.uid} | Nombre: {self.nombre} "
            f"| Código: {self.codigo_estudiante} | Carrera: {self.carrera} "
            f"| Préstamos: {self.libros_prestados}/{self.max_libros} "
            f"| Período máx: {self.PERIODO_PRESTAMO_DIAS} días"
        )

    def calcular_tarifa_mora(self, dias_retraso: int) -> float:
        """Calcula mora para estudiante a S/. 1.50/día."""
        return max(0.0, dias_retraso * self.TARIFA_MORA_DIARIA)

    def to_dict(self) -> dict:
        base = super().to_dict()
        base.update({
            "codigo_estudiante": self.codigo_estudiante,
            "carrera": self.carrera,
        })
        return base


# ────────────────────────────────────────────────────────────────
class Profesor(Persona):
    """
    Representación de un usuario de tipo Profesor/Investigador.

    Política de negocio:
        - Máximo 10 préstamos simultáneos.
        - Período máximo de préstamo: 30 días.
        - Tarifa de mora: S/. 0.50 por día de retraso.
    """

    PERIODO_PRESTAMO_DIAS: int = 30
    TARIFA_MORA_DIARIA: float = 0.50

    def __init__(
        self,
        uid: str,
        nombre: str,
        departamento: str,
        especialidad: str = "Sin especificar",
    ) -> None:
        super().__init__(uid, nombre, max_libros=10)
        self.departamento: str = departamento
        self.especialidad: str = especialidad

    def mostrar_perfil(self) -> None:
        """Implementación polimórfica del perfil de profesor."""
        print(
            f"[PROFESOR] UID: {self.uid} | Nombre: {self.nombre} "
            f"| Departamento: {self.departamento} "
            f"| Especialidad: {self.especialidad} "
            f"| Préstamos: {self.libros_prestados}/{self.max_libros} "
            f"| Período máx: {self.PERIODO_PRESTAMO_DIAS} días"
        )

    def calcular_tarifa_mora(self, dias_retraso: int) -> float:
        """Calcula mora para profesor a S/. 0.50/día."""
        return max(0.0, dias_retraso * self.TARIFA_MORA_DIARIA)

    def to_dict(self) -> dict:
        base = super().to_dict()
        base.update({
            "departamento": self.departamento,
            "especialidad": self.especialidad,
        })
        return base


# ════════════════════════════════════════════════════════════════
# JERARQUÍA DE MATERIALES: MaterialBibliotecario (ABC) → Físico/Digital
# ════════════════════════════════════════════════════════════════

class MaterialBibliotecario(ABC):
    """
    Clase abstracta pura que define el contrato para todos los
    materiales del catálogo bibliográfico.

    Aplica DIP (Dependency Inversion Principle): Biblioteca
    opera sobre esta interfaz sin conocer el tipo concreto.
    """

    def __init__(
        self,
        id_material: str,
        titulo: str,
        autor: str,
        anio: int,
    ) -> None:
        self.__id: str = id_material         # ISBN o UUID, privado
        self.__titulo: str = titulo
        self.__autor: str = autor
        self.__anio: int = anio
        self._estado: EstadoMaterial = EstadoMaterial.DISPONIBLE

    # ── Propiedades encapsuladas ─────────────────────────────────
    @property
    def id(self) -> str:
        return self.__id

    @property
    def titulo(self) -> str:
        return self.__titulo

    @property
    def autor(self) -> str:
        return self.__autor

    @property
    def anio(self) -> int:
        return self.__anio

    @property
    def estado(self) -> EstadoMaterial:
        return self._estado

    @property
    def is_disponible(self) -> bool:
        return self._estado == EstadoMaterial.DISPONIBLE

    # ── Setter encapsulado ───────────────────────────────────────
    def cambiar_estado(self, nuevo_estado: EstadoMaterial) -> None:
        """Actualiza el estado transaccional del material."""
        self._estado = nuevo_estado

    def get_info(self) -> str:
        """Retorna información formateada del material."""
        return (
            f"ID: {self.id} | Título: {self.titulo} | Autor: {self.autor} "
            f"| Año: {self.anio} | Estado: {self.estado} | Tipo: {self.get_tipo()}"
        )

    @abstractmethod
    def get_tipo(self) -> str:
        """Retorna la categoría específica del material."""

    def to_dict(self) -> dict:
        return {
            "id": self.id,
            "titulo": self.titulo,
            "autor": self.autor,
            "anio": self.anio,
            "estado": self.estado.name,
            "tipo": self.__class__.__name__,
        }

    def __repr__(self) -> str:
        return f"{self.__class__.__name__}(id={self.id!r}, titulo={self.titulo!r})"


# ────────────────────────────────────────────────────────────────
class LibroFisico(MaterialBibliotecario):
    """Libro impreso con localización física en estantería."""

    def __init__(
        self,
        isbn: str,
        titulo: str,
        autor: str,
        anio: int,
        pasillo: str,
        estante: str,
    ) -> None:
        super().__init__(isbn, titulo, autor, anio)
        self.pasillo: str = pasillo
        self.estante: str = estante

    def get_tipo(self) -> str:
        return "Libro Físico"

    def get_ubicacion(self) -> str:
        return f"Pasillo {self.pasillo} - Estante {self.estante}"

    def to_dict(self) -> dict:
        base = super().to_dict()
        base.update({"pasillo": self.pasillo, "estante": self.estante})
        return base


# ────────────────────────────────────────────────────────────────
class LibroDigital(MaterialBibliotecario):
    """Recurso bibliográfico en formato digital con URL de acceso."""

    def __init__(
        self,
        uuid_id: str,
        titulo: str,
        autor: str,
        anio: int,
        url: str,
        tamano_mb: float,
    ) -> None:
        super().__init__(uuid_id, titulo, autor, anio)
        self.url: str = url
        self.tamano_mb: float = tamano_mb

    def get_tipo(self) -> str:
        return "Libro Digital"

    def to_dict(self) -> dict:
        base = super().to_dict()
        base.update({"url": self.url, "tamano_mb": self.tamano_mb})
        return base


# ════════════════════════════════════════════════════════════════
# ENTIDAD DE ASOCIACIÓN: Prestamo
# ════════════════════════════════════════════════════════════════

class Prestamo:
    """
    Entidad de asociación que vincula un Persona con un MaterialBibliotecario.

    Centraliza la lógica transaccional:
        - Registro de fechas de salida y devolución.
        - Cálculo automático de mora polimórfica.
        - Actualización de estados en cascada.
    """

    def __init__(
        self,
        id_prestamo: str,
        usuario: Persona,
        material: MaterialBibliotecario,
        fecha_salida: str,
        fecha_dev_pactada: str,
    ) -> None:
        self.id_prestamo: str = id_prestamo
        self._usuario: Persona = usuario
        self._material: MaterialBibliotecario = material
        self.fecha_salida: str = fecha_salida
        self.fecha_dev_pactada: str = fecha_dev_pactada
        self.fecha_dev_real: Optional[str] = None
        self.dias_retraso: int = 0
        self.penalidad: float = 0.0
        self.esta_activo: bool = True

    @property
    def usuario(self) -> Persona:
        return self._usuario

    @property
    def material(self) -> MaterialBibliotecario:
        return self._material

    def registrar_devolucion(self, fecha_real: str, dias_retraso: int) -> float:
        """
        Cierra el préstamo y calcula la penalidad via polimorfismo.

        Args:
            fecha_real: Fecha efectiva de devolución.
            dias_retraso: Días de retraso (0 = entrega puntual).

        Returns:
            Monto de penalidad calculado.
        """
        self.fecha_dev_real = fecha_real
        self.dias_retraso = max(0, dias_retraso)
        self.esta_activo = False

        # Polimorfismo dinámico: Python resuelve el método correcto en runtime
        self.penalidad = self._usuario.calcular_tarifa_mora(self.dias_retraso)

        # Actualización de estados en cascada
        self._material.cambiar_estado(EstadoMaterial.DISPONIBLE)
        self._usuario.registrar_devolucion()

        return self.penalidad

    def mostrar_resumen(self) -> None:
        """Imprime el resumen detallado de la transacción."""
        estado_str = "ACTIVO" if self.esta_activo else "CERRADO"
        mora_str = (
            f"  | Retraso: {self.dias_retraso} días | Penalidad: S/. {self.penalidad:.2f}"
            if not self.esta_activo and self.dias_retraso > 0
            else ""
        )
        print(
            f"━━━━ Préstamo ID: {self.id_prestamo} ━━━━\n"
            f"  Usuario  : {self._usuario.nombre} ({self._usuario.uid})\n"
            f"  Material : {self._material.titulo} [{self._material.get_tipo()}]\n"
            f"  Salida   : {self.fecha_salida}  | Dev. Pactada: {self.fecha_dev_pactada}\n"
            f"  Estado   : {estado_str}{mora_str}"
        )

    def to_dict(self) -> dict:
        return {
            "id_prestamo": self.id_prestamo,
            "uid_usuario": self._usuario.uid,
            "nombre_usuario": self._usuario.nombre,
            "id_material": self._material.id,
            "titulo_material": self._material.titulo,
            "tipo_material": self._material.get_tipo(),
            "fecha_salida": self.fecha_salida,
            "fecha_dev_pactada": self.fecha_dev_pactada,
            "fecha_dev_real": self.fecha_dev_real,
            "dias_retraso": self.dias_retraso,
            "penalidad": self.penalidad,
            "estado": "ACTIVO" if self.esta_activo else "CERRADO",
        }


# ════════════════════════════════════════════════════════════════
# MÓDULO DE PERSISTENCIA (Desafío Avanzado — Opción A)
# ════════════════════════════════════════════════════════════════

class PersistenciaJSON:
    """
    Motor de persistencia bidireccional en formato JSON.

    Implementa:
        - Volcado (serialización) del estado de colecciones en disco.
        - Hidratación (deserialización) con reconstrucción de objetos.
        - Control de excepciones por archivos corruptos o inexistentes.

    Patrón utilizado: Static Factory + Strategy implícito.
    """

    @staticmethod
    def guardar_usuarios(usuarios: list[Persona], ruta: str = "usuarios.json") -> bool:
        """
        Persiste la lista de usuarios en formato JSON.

        Args:
            usuarios: Lista de instancias de Persona (Estudiante/Profesor).
            ruta: Ruta del archivo de salida.

        Returns:
            True si la operación fue exitosa.
        """
        try:
            datos = [u.to_dict() for u in usuarios]
            with open(ruta, "w", encoding="utf-8") as f:
                json.dump(datos, f, ensure_ascii=False, indent=2)
            print(f"  [PERSISTENCIA] {len(datos)} usuarios guardados en: {ruta}")
            return True
        except (OSError, TypeError) as e:
            print(f"  [ERROR] No se pudo guardar usuarios: {e}")
            return False

    @staticmethod
    def cargar_usuarios(ruta: str = "usuarios.json") -> list[Persona]:
        """
        Hidrata la lista de usuarios desde un archivo JSON.

        Reconstruye instancias de Estudiante o Profesor según el campo 'tipo'.
        Control de excepciones: archivo inexistente, JSON malformado.

        Args:
            ruta: Ruta del archivo JSON.

        Returns:
            Lista de objetos Persona reconstruidos.

        Raises:
            FileNotFoundError: Si el archivo no existe.
            ValueError: Si el JSON está corrupto o el tipo es desconocido.
        """
        if not os.path.exists(ruta):
            raise FileNotFoundError(f"Archivo no encontrado: {ruta}")

        try:
            with open(ruta, "r", encoding="utf-8") as f:
                datos = json.load(f)
        except json.JSONDecodeError as e:
            raise ValueError(f"Archivo JSON corrupto: {ruta} — {e}") from e

        usuarios: list[Persona] = []
        for d in datos:
            tipo = d.get("tipo", "")
            if tipo == "Estudiante":
                obj = Estudiante(
                    uid=d["uid"],
                    nombre=d["nombre"],
                    codigo_estudiante=d.get("codigo_estudiante", ""),
                    carrera=d.get("carrera", ""),
                )
            elif tipo == "Profesor":
                obj = Profesor(
                    uid=d["uid"],
                    nombre=d["nombre"],
                    departamento=d.get("departamento", ""),
                    especialidad=d.get("especialidad", ""),
                )
            else:
                print(f"  [AVISO] Tipo de usuario desconocido ignorado: {tipo}")
                continue
            # Restaurar estado interno
            obj._libros_prestados_actuales = d.get("libros_prestados", 0)
            usuarios.append(obj)

        print(f"  [PERSISTENCIA] {len(usuarios)} usuarios hidratados desde: {ruta}")
        return usuarios

    @staticmethod
    def guardar_catalogo(
        catalogo: list[MaterialBibliotecario],
        ruta: str = "catalogo.json"
    ) -> bool:
        """Persiste el catálogo bibliográfico en JSON."""
        try:
            datos = [m.to_dict() for m in catalogo]
            with open(ruta, "w", encoding="utf-8") as f:
                json.dump(datos, f, ensure_ascii=False, indent=2)
            print(f"  [PERSISTENCIA] {len(datos)} materiales guardados en: {ruta}")
            return True
        except (OSError, TypeError) as e:
            print(f"  [ERROR] No se pudo guardar catálogo: {e}")
            return False


# ════════════════════════════════════════════════════════════════
# ORQUESTADOR PRINCIPAL: Biblioteca
# ════════════════════════════════════════════════════════════════

class Biblioteca:
    """
    Orquestador central del sistema SmartLib.

    Relaciones UML implementadas:
        - Composición con Persona (1 a 0..*): objetos creados y destruidos
          con la instancia de Biblioteca (inyección directa).
        - Composición con MaterialBibliotecario (1 a 0..*): ídem.
        - Agregación con Prestamo (1 a *): los préstamos son creados
          internamente pero referenciados desde múltiples contextos.

    Aplica OCP: la adición de nuevos tipos de Persona o Material
    no requiere modificar esta clase.
    """

    def __init__(self, nombre_institucion: str) -> None:
        self.nombre_institucion: str = nombre_institucion
        self.__lista_usuarios: list[Persona] = []
        self.__catalogo: list[MaterialBibliotecario] = []
        self.__prestamos: list[Prestamo] = []
        self.__contador_prestamos: int = 0

    # ── Generador de IDs ─────────────────────────────────────────
    def _generar_id_prestamo(self) -> str:
        self.__contador_prestamos += 1
        return f"PRE-{self.__contador_prestamos:04d}"

    # ── Gestión de Usuarios ──────────────────────────────────────
    def registrar_usuario(self, usuario: Persona) -> None:
        """
        Registra un usuario validando unicidad de UID.

        Args:
            usuario: Instancia de Estudiante o Profesor.
        """
        if any(u.uid == usuario.uid for u in self.__lista_usuarios):
            print(f"  [ERROR] UID {usuario.uid!r} ya se encuentra registrado.")
            return
        self.__lista_usuarios.append(usuario)
        print(f"  [OK] Usuario '{usuario.nombre}' indexado correctamente.")

    # ── Gestión de Catálogo ──────────────────────────────────────
    def registrar_material(self, material: MaterialBibliotecario) -> None:
        """Agrega un material al catálogo bibliográfico."""
        self.__catalogo.append(material)
        print(f"  [OK] Material '{material.titulo}' ({material.get_tipo()}) catalogado.")

    # ── Motor de Transacciones ───────────────────────────────────
    def realizar_prestamo(
        self,
        uid_usuario: str,
        id_material: str,
        fecha_salida: str,
        fecha_dev_pactada: str,
    ) -> bool:
        """
        Ejecuta el flujo completo de préstamo con validaciones.

        Casos de uso implementados:
            - <<include>> Consultar Disponibilidad de Catálogo.
            - <<extend>> Aplicar Restricción por Límite (si cuota agotada).

        Returns:
            True si el préstamo fue procesado exitosamente.
        """
        # 1. Consultar disponibilidad (CU incluido obligatorio)
        usuario = self._buscar_usuario(uid_usuario)
        material = self._buscar_material(id_material)

        if not usuario:
            print(f"  [ERROR] Usuario no encontrado: {uid_usuario}")
            return False
        if not material:
            print(f"  [ERROR] Material no encontrado: {id_material}")
            return False
        if not material.is_disponible:
            print(f"  [ERROR] Material no disponible. Estado: {material.estado}")
            return False

        # 2. Verificar cuota (CU extendido: Aplicar Restricción)
        if not usuario.puede_pedir_prestamo():
            print(
                f"  [RESTRICCIÓN] {usuario.nombre} ha alcanzado su límite "
                f"de {usuario.max_libros} préstamos."
            )
            return False

        # 3. Registrar préstamo y actualizar estados
        usuario.registrar_nuevo_prestamo()
        material.cambiar_estado(EstadoMaterial.PRESTADO)

        prestamo = Prestamo(
            self._generar_id_prestamo(),
            usuario,
            material,
            fecha_salida,
            fecha_dev_pactada,
        )
        self.__prestamos.append(prestamo)

        print(
            f"  [PRÉSTAMO] {prestamo.id_prestamo} | "
            f"{usuario.nombre} ← '{material.titulo}'\n"
            f"     Devolución pactada: {fecha_dev_pactada}"
        )
        return True

    def devolver_libro(
        self,
        id_prestamo: str,
        fecha_real: str,
        dias_retraso: int = 0,
    ) -> float:
        """
        Registra la devolución de un material y calcula la penalidad.

        CU implementado: Devolver Libro <<extend>> Calcular Penalidad.

        Returns:
            Monto de penalidad (-1.0 si el préstamo no existe).
        """
        prestamo = next(
            (p for p in self.__prestamos
             if p.id_prestamo == id_prestamo and p.esta_activo),
            None,
        )
        if not prestamo:
            print(f"  [ERROR] Préstamo activo no encontrado: {id_prestamo}")
            return -1.0

        penalidad = prestamo.registrar_devolucion(fecha_real, dias_retraso)
        print(f"  [DEVOLUCIÓN] Préstamo {id_prestamo} cerrado.")
        if dias_retraso > 0:
            print(
                f"  [MORA] Retraso: {dias_retraso} días "
                f"| Penalidad: S/. {penalidad:.2f}"
            )
        else:
            print("  [OK] Devolución puntual. Sin penalidad.")
        return penalidad

    # ── Búsqueda Avanzada ────────────────────────────────────────
    def buscar_material(self, query: str) -> list[MaterialBibliotecario]:
        """
        Búsqueda por coincidencia parcial en título o autor.

        Args:
            query: Cadena de búsqueda (insensible a mayúsculas).

        Returns:
            Lista de materiales que coinciden con la consulta.
        """
        query_lower = query.lower()
        resultados = [
            m for m in self.__catalogo
            if query_lower in m.titulo.lower() or query_lower in m.autor.lower()
        ]
        print(f"\n=== BÚSQUEDA: '{query}' — {len(resultados)} resultado(s) ===")
        for m in resultados:
            print(f"  {m.get_info()}")
        if not resultados:
            print(f"  Sin resultados para: {query}")
        return resultados

    # ── Reportes ─────────────────────────────────────────────────
    def desplegar_usuarios(self) -> None:
        """Reporte polimórfico de todos los usuarios registrados."""
        print(f"\n╔══════ REPORTE DE USUARIOS — "
              f"{self.nombre_institucion.upper()} ══════╗")
        for usuario in self.__lista_usuarios:
            print("  ", end="")
            usuario.mostrar_perfil()   # Resolución polimórfica
        print("╚══════════════════════════════════════════════════╝")

    def desplegar_catalogo(self) -> None:
        """Reporte del catálogo bibliográfico completo."""
        print("\n╔══════ CATÁLOGO BIBLIOGRÁFICO ══════╗")
        for material in self.__catalogo:
            print(f"  {material.get_info()}")
        print("╚══════════════════════════════════════╝")

    def generar_reporte_auditoria(
        self, archivo: str = "auditoria_python.csv"
    ) -> None:
        """
        Genera y persiste el reporte de auditoría de préstamos en CSV.

        Args:
            archivo: Ruta del archivo de salida.
        """
        print("\n╔══════ REPORTE DE AUDITORÍA DE PRÉSTAMOS ══════╗")
        for p in self.__prestamos:
            p.mostrar_resumen()
            print()
        print("╚═══════════════════════════════════════════════╝")

        try:
            campos = list(self.__prestamos[0].to_dict().keys()) if self.__prestamos else []
            with open(archivo, "w", newline="", encoding="utf-8") as f:
                writer = csv.DictWriter(f, fieldnames=campos)
                writer.writeheader()
                writer.writerows(p.to_dict() for p in self.__prestamos)
            print(f"  [OK] Auditoría persistida en: {archivo}")
        except (OSError, IndexError) as e:
            print(f"  [ERROR] No se pudo guardar la auditoría: {e}")

    def persistir_estado(self) -> None:
        """Persiste el estado completo del sistema (usuarios + catálogo)."""
        PersistenciaJSON.guardar_usuarios(self.__lista_usuarios)
        PersistenciaJSON.guardar_catalogo(self.__catalogo)

    # ── Buscadores internos ──────────────────────────────────────
    def _buscar_usuario(self, uid: str) -> Optional[Persona]:
        return next((u for u in self.__lista_usuarios if u.uid == uid), None)

    def _buscar_material(self, id_material: str) -> Optional[MaterialBibliotecario]:
        return next((m for m in self.__catalogo if m.id == id_material), None)


# ════════════════════════════════════════════════════════════════
# BLOQUE DE PRUEBA — Equivalente a main() de C++
# ════════════════════════════════════════════════════════════════

def seccion(titulo: str) -> None:
    """Imprime un separador visual de sección."""
    print(f"\n\033[94m╔══════════════════════════════════════════════════╗")
    print(f"  {titulo}")
    print(f"╚══════════════════════════════════════════════════╝\033[0m")


if __name__ == "__main__":
    print("\033[92m╔══════════════════════════════════════════════════╗")
    print("        SMARTLIB v2.0 — PYTHON 3.11+ INICIADO     ")
    print("     Programación Orientada a Objetos II — POO     ")
    print("╚══════════════════════════════════════════════════╝\033[0m")

    # ── Sección 1: Creación de la Biblioteca ───────────────────
    seccion("1. INICIALIZANDO BIBLIOTECA CENTRAL")
    smart_lib = Biblioteca("Biblioteca Central de Ingeniería — UNAP")

    # ── Sección 2: Registro de Usuarios ────────────────────────
    seccion("2. REGISTRO DE USUARIOS (Instanciación Polimórfica)")
    u1 = Estudiante("E001", "Carlos Mendoza", "20241045", "Ingeniería de Sistemas")
    u2 = Estudiante("E002", "Lucía Quispe", "20241088", "Ingeniería de Software")
    u3 = Profesor("P001", "Dr. Arthur Dynamic",
                  "Cs. de la Computación", "Inteligencia Artificial")
    u4 = Profesor("P002", "Dra. Ana Torres",
                  "Sistemas de Información", "Bases de Datos")

    for usuario in [u1, u2, u3, u4]:
        smart_lib.registrar_usuario(usuario)

    # Prueba de UID duplicado
    smart_lib.registrar_usuario(u1)

    # ── Sección 3: Catálogo ─────────────────────────────────────
    seccion("3. REGISTRO DE CATÁLOGO BIBLIOGRÁFICO")
    m1 = LibroFisico("978-0-13-468599-1", "C++ Primer (6th ed.)",
                     "Lippman, Lajoie & Moo", 2023, "A", "E12")
    m2 = LibroFisico("978-0-201-63361-0", "Design Patterns",
                     "Gamma, Helm, Johnson & Vlissides", 1994, "B", "E05")
    m3 = LibroDigital("UUID-D001", "Python Object-Oriented Programming",
                      "Dusty Phillips", 2018,
                      "https://biblio.unap.edu.pe/python-oop.pdf", 24.5)
    m4 = LibroDigital("UUID-D002", "UML Distilled (3rd ed.)",
                      "Martin Fowler", 2004,
                      "https://biblio.unap.edu.pe/uml-distilled.pdf", 12.8)

    for material in [m1, m2, m3, m4]:
        smart_lib.registrar_material(material)

    # ── Sección 4: Préstamos ────────────────────────────────────
    seccion("4. MÓDULO DE PRÉSTAMOS TRANSACCIONALES")
    smart_lib.realizar_prestamo("E001", "978-0-13-468599-1",
                                "2026-06-01", "2026-06-08")
    smart_lib.realizar_prestamo("E001", "UUID-D001",
                                "2026-06-01", "2026-06-08")
    smart_lib.realizar_prestamo("P001", "978-0-201-63361-0",
                                "2026-06-01", "2026-07-01")
    smart_lib.realizar_prestamo("P001", "UUID-D002",
                                "2026-06-01", "2026-07-01")

    # ── Sección 5: Estado del sistema ──────────────────────────
    seccion("5. ESTADO DEL SISTEMA TRAS PRÉSTAMOS")
    smart_lib.desplegar_usuarios()
    smart_lib.desplegar_catalogo()

    # ── Sección 6: Devoluciones ─────────────────────────────────
    seccion("6. MÓDULO DE DEVOLUCIONES (Con mora polimórfica)")
    smart_lib.devolver_libro("PRE-0001", "2026-06-08", 0)     # Puntual
    smart_lib.devolver_libro("PRE-0002", "2026-06-13", 5)     # 5d → S/.7.50
    smart_lib.devolver_libro("PRE-0003", "2026-07-04", 3)     # 3d → S/.1.50

    # ── Sección 7: Polimorfismo dinámico explícito ──────────────
    seccion("7. DEMOSTRACIÓN DE POLIMORFISMO DINÁMICO")
    print("\n  Mora de 10 días para todos los tipos de usuario:\n")
    for persona in [u1, u2, u3, u4]:
        mora = persona.calcular_tarifa_mora(10)   # Duck Typing + dispatch dinámico
        tipo = "Estudiante" if isinstance(persona, Estudiante) else "Profesor"
        print(f"  {persona.nombre:<28} [{tipo:10}]  Mora(10d) = S/. {mora:.2f}")

    # ── Sección 8: Búsqueda ─────────────────────────────────────
    seccion("8. MOTOR DE BÚSQUEDA AVANZADA")
    smart_lib.buscar_material("Python")
    smart_lib.buscar_material("Fowler")

    # ── Sección 9: Auditoría + persistencia ─────────────────────
    seccion("9. AUDITORÍA Y PERSISTENCIA (CSV + JSON)")
    smart_lib.generar_reporte_auditoria("auditoria_python.csv")
    smart_lib.persistir_estado()

    # ── Sección 10: Prueba de hidratación (carga desde JSON) ────
    seccion("10. HIDRATACIÓN DE OBJETOS DESDE JSON")
    try:
        usuarios_recargados = PersistenciaJSON.cargar_usuarios("usuarios.json")
        print("\n  Perfiles reconstruidos desde disco:")
        for u in usuarios_recargados:
            print("  ", end="")
            u.mostrar_perfil()
    except (FileNotFoundError, ValueError) as e:
        print(f"  [ERROR] {e}")

    # ── Prueba de tarifa de mora ─────────────────────────────────
    seccion("11. VERIFICACIÓN DE TARIFAS DE MORA")
    print(f"  Mora Estudiante (5 días): S/. {u1.calcular_tarifa_mora(5):.2f}  (esperado: 7.50)")
    print(f"  Mora Profesor   (5 días): S/. {u3.calcular_tarifa_mora(5):.2f}  (esperado: 2.50)")
    print(f"  Mora sin retraso  (0 d) : S/. {u1.calcular_tarifa_mora(0):.2f}  (esperado: 0.00)")

    print("\n\033[92m[SmartLib v2.0 Python — Ejecución completada sin excepciones]\033[0m\n")
