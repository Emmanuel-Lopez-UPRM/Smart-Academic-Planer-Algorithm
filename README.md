# Smart Scheduler — Generador de horarios mediante backtracking

Proyecto final de COMP4017 — Análisis de Algoritmos (Otoño 2026).

**Integrantes:** _Emmanuel Lopez Bonet_

El programa selecciona exactamente una sección de cada curso sin conflictos de
horario, enumerando **todas** las soluciones válidas mediante backtracking
recursivo con poda.

## Lenguaje y versión

- **C++17**
- Compilado y probado con **g++ 15.2.0** (MSYS2, Windows 11). Cualquier
  compilador compatible con C++17 debe funcionar.
- Solo se usa la biblioteca estándar (no se usan bibliotecas de satisfacción de
  restricciones).

## Archivos

| Archivo | Contenido |
|---|---|
| `main.cpp` | Menú de consola y ejecución por argumento |
| `implimentation.h` | Estructuras (`Seccion`, `Curso`, `Estadisticas`) y declaraciones |
| `definion.cpp` | Carga del CSV, detección de conflictos, backtracking, salida y pruebas |
| `smart_scheduler_ejemplo.csv` | Datos base: 5 cursos, 15 secciones |
| `smart_scheduler_sin_solucion.csv` | Caso sin solución: 2 cursos que se solapan |

## Cómo compilar

Desde la carpeta del proyecto:

```bash
g++ -std=c++17 -Wall -O2 main.cpp definion.cpp -o scheduler
```

(En Windows se genera `scheduler.exe`.)

## Cómo ejecutar

Ejecutar **desde la carpeta del proyecto**, para que el programa encuentre los
archivos CSV.

**Con menú interactivo:**

```bash
./scheduler          # Linux / macOS / Git Bash
.\scheduler.exe      # Windows PowerShell
```

```
===== SMART SCHEDULER =====
1. Datos base (smart_scheduler_ejemplo.csv)
2. Caso sin solucion (smart_scheduler_sin_solucion.csv)
3. Cargar otro archivo CSV
4. Pruebas de conflicto (casos 3, 4 y 5)
0. Salir
```

**Directamente con un archivo CSV como argumento:**

```bash
./scheduler smart_scheduler_ejemplo.csv
```

### Formato del CSV

```
curso,seccion,dias,inicio,fin
COMP3010,010,LW,08:00,09:15
```

Días: `L` lunes, `M` martes, `W` miércoles, `J` jueves, `V` viernes. Horas en
formato 24 h `HH:MM`.

## Algoritmo (resumen)

- **Estado:** índice del curso actual (`nivel`) y el horario parcial `actual`
  con las secciones elegidas para los cursos `0..nivel-1`, sin conflictos entre sí.
- **Caso base:** `nivel == número de cursos` → se guarda el horario completo.
- **Decisión:** qué sección del curso `nivel` agregar.
- **Poda:** si la sección choca con alguna ya elegida, no se explora esa rama.
- **Retroceso:** tras explorar una opción se quita (`pop_back`) y se prueba la siguiente.
- **Conflicto:** dos secciones chocan si comparten al menos un día y
  `a.inicio < b.fin && b.inicio < a.fin` (intervalos semiabiertos: si una
  termina exactamente cuando la otra empieza, no hay conflicto).

### Contadores

- **Opciones intentadas:** número de secciones consideradas en cualquier nivel
  de la recursión (cada vez que se evalúa una sección candidata).
- **Podas por conflicto:** número de esas opciones descartadas porque chocaban
  con el horario parcial; cada poda elimina todo el subárbol que empezaría ahí.

## Muestra real de la salida

### Opción 1 — Datos base

```
Archivo: smart_scheduler_ejemplo.csv
SMART SCHEDULER
Datos: 5 cursos, 15 secciones
Combinaciones completas sin poda: 243
Horarios validos: 52

Horario 1:
  COMP3010-010  LW  08:00-09:15
  MATE3171-020  MJ  10:30-11:45
  FISI3171-020  LW  10:00-11:15
  INGL3102-030  V   10:00-12:30
  QUIM3131-010  LW  13:30-14:45

Horario 2:
  COMP3010-010  LW  08:00-09:15
  MATE3171-020  MJ  10:30-11:45
  FISI3171-020  LW  10:00-11:15
  INGL3102-030  V   10:00-12:30
  QUIM3131-020  MJ  08:00-09:15

Horario 3:
  COMP3010-010  LW  08:00-09:15
  MATE3171-020  MJ  10:30-11:45
  FISI3171-030  MJ  13:00-14:15
  INGL3102-030  V   10:00-12:30
  QUIM3131-010  LW  13:30-14:45

Horario 4:
  COMP3010-010  LW  08:00-09:15
  MATE3171-020  MJ  10:30-11:45
  FISI3171-030  MJ  13:00-14:15
  INGL3102-030  V   10:00-12:30
  QUIM3131-020  MJ  08:00-09:15

Horario 5:
  COMP3010-010  LW  08:00-09:15
  MATE3171-030  LW  11:00-12:15
  FISI3171-010  MJ  09:30-10:45
  INGL3102-020  MJ  11:00-12:15
  QUIM3131-010  LW  13:30-14:45

Opciones intentadas: 177  (secciones consideradas en cualquier nivel de la recursion)
Podas por conflicto: 67  (opciones descartadas porque chocaban con el horario parcial)
```

### Opción 2 — Caso sin solución

```
Archivo: smart_scheduler_sin_solucion.csv
SMART SCHEDULER
Datos: 2 cursos, 2 secciones
Combinaciones completas sin poda: 1
Horarios validos: 0

No existe ningun horario valido: todas las combinaciones tienen al menos un conflicto.

Opciones intentadas: 2  (secciones consideradas en cualquier nivel de la recursion)
Podas por conflicto: 1  (opciones descartadas porque chocaban con el horario parcial)
```

### Opción 4 — Pruebas de conflicto (casos 3, 4 y 5)

```
PRUEBAS DE CONFLICTO
  Intervalos consecutivos: L 09:00-10:00 vs L 10:00-11:00 -> sin conflicto  [OK]
  Dias distintos       : L 09:00-10:00 vs M 09:00-10:00 -> sin conflicto  [OK]
  Solapamiento parcial : L 09:00-10:00 vs L 09:30-10:30 -> conflicto  [OK]
```

## Resultados de las pruebas obligatorias

| # | Caso | Esperado | Obtenido |
|---|---|---|---|
| 1 | Datos base | 52 horarios válidos | 52 ✅ |
| 2 | Sin solución | 0 horarios | 0 ✅ |
| 3 | Intervalos consecutivos (09:00–10:00 / 10:00–11:00) | Sin conflicto | Sin conflicto ✅ |
| 4 | Días distintos, misma hora | Sin conflicto | Sin conflicto ✅ |
| 5 | Solapamiento parcial (09:00–10:00 / 09:30–10:30) | Conflicto | Conflicto ✅ |

### Verificación independiente (caso 1)

`verificar.cpp` comprueba que las 52 soluciones no tienen conflictos (minuto a
minuto), que tienen una sección por curso y que no se repiten, y compara el
total con un conteo por fuerza bruta de las 243 combinaciones:

```bash
g++ -std=c++17 verificar.cpp definion.cpp -o verificar
./verificar smart_scheduler_ejemplo.csv
```

```
soluciones=52 distintas=52 errores=0 fuerza_bruta=52
```
