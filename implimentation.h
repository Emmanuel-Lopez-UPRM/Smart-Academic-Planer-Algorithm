#ifndef IMPLIMENTATION_H
#define IMPLIMENTATION_H

#include <string>
#include <vector>

// Una seccion de un curso: dias en que se reune y su intervalo de horas.
struct Seccion {
    std::string curso;    // ej. "COMP3010"
    std::string codigo;   // ej. "010"
    std::string dias;     // ej. "LW" (L, M, W, J, V)
    int inicio;           // minutos desde medianoche (08:00 -> 480)
    int fin;              // minutos desde medianoche
};

// Un curso con todas sus secciones disponibles.
struct Curso {
    std::string codigo;
    std::vector<Seccion> secciones;
};

// Estadisticas de la busqueda.
struct Estadisticas {
    long long intentos = 0; // opciones de seccion consideradas en cualquier nivel
    long long podas = 0;    // opciones descartadas por conflicto (rama cortada)
};

// --- Carga de datos ---
// Lee el CSV (curso,seccion,dias,inicio,fin) y agrupa las secciones por curso.
// Devuelve false si no se pudo abrir el archivo.
bool cargarCSV(const std::string& ruta, std::vector<Curso>& cursos);

// --- Utilidades ---
int horaAMinutos(const std::string& hhmm);   // "08:30" -> 510
std::string minutosAHora(int minutos);       // 510 -> "08:30"

// --- Restricciones ---
bool compartenDia(const Seccion& a, const Seccion& b);
bool hayConflicto(const Seccion& a, const Seccion& b);

// --- Backtracking ---
// nivel   : indice del curso que se decide en esta llamada
// actual  : secciones elegidas para los cursos 0..nivel-1 (horario parcial)
// soluciones: horarios completos y validos encontrados
void backtrack(const std::vector<Curso>& cursos, size_t nivel,
               std::vector<Seccion>& actual,
               std::vector<std::vector<Seccion>>& soluciones,
               Estadisticas& stats);

// Ejecuta la busqueda completa e imprime los resultados.
void resolverYMostrar(const std::vector<Curso>& cursos, int maxMostrar = 5);

void imprimirHorario(const std::vector<Seccion>& horario, int numero);

// Casos de prueba obligatorios 3, 4 y 5 (sección 6 del enunciado).
void ejecutarPruebasConflicto();

#endif
