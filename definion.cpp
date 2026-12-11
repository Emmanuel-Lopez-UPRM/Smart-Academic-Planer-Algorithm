#include "implimentation.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

// ---------------------------------------------------------------------------
// Utilidades
// ---------------------------------------------------------------------------

int horaAMinutos(const string& hhmm) {
    // "HH:MM" -> HH*60 + MM
    size_t pos = hhmm.find(':');
    int h = stoi(hhmm.substr(0, pos));
    int m = stoi(hhmm.substr(pos + 1));
    return h * 60 + m;
}

string minutosAHora(int minutos) {
    ostringstream out;
    out << setw(2) << setfill('0') << minutos / 60 << ':'
        << setw(2) << setfill('0') << minutos % 60;
    return out.str();
}

// Quita espacios y '\r' (por si el CSV viene con finales de linea de Windows).
static string limpiar(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// ---------------------------------------------------------------------------
// Carga del CSV a un arreglo (vector) de cursos
// ---------------------------------------------------------------------------

bool cargarCSV(const string& ruta, vector<Curso>& cursos) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    cursos.clear();
    string linea;
    bool primera = true;

    while (getline(archivo, linea)) {
        linea = limpiar(linea);
        if (linea.empty()) continue;

        // Saltar el BOM UTF-8 si existe
        if (primera && linea.size() >= 3 &&
            (unsigned char)linea[0] == 0xEF) {
            linea = linea.substr(3);
        }
        // Saltar la fila de encabezado
        if (primera) {
            primera = false;
            if (linea.rfind("curso", 0) == 0) continue;
        }

        // Separar por comas: curso,seccion,dias,inicio,fin
        vector<string> campos;
        stringstream ss(linea);
        string campo;
        while (getline(ss, campo, ',')) campos.push_back(limpiar(campo));
        if (campos.size() < 5) {
            cerr << "Linea ignorada (formato invalido): " << linea << '\n';
            continue;
        }

        Seccion s;
        s.curso  = campos[0];
        s.codigo = campos[1];
        s.dias   = campos[2];
        s.inicio = horaAMinutos(campos[3]);
        s.fin    = horaAMinutos(campos[4]);

        // Agrupar: buscar el curso; si no existe, crearlo (se conserva el orden del CSV)
        bool encontrado = false;
        for (Curso& c : cursos) {
            if (c.codigo == s.curso) {
                c.secciones.push_back(s);
                encontrado = true;
                break;
            }
        }
        if (!encontrado) cursos.push_back({s.curso, {s}});
    }
    return true;
}

// ---------------------------------------------------------------------------
// Deteccion de conflictos
// ---------------------------------------------------------------------------

bool compartenDia(const Seccion& a, const Seccion& b) {
    for (char d : a.dias)
        if (b.dias.find(d) != string::npos) return true;
    return false;
}

// Hay conflicto si comparten al menos un dia y los intervalos se solapan.
// Se usan intervalos semiabiertos [inicio, fin): si uno termina exactamente
// cuando el otro empieza (10:00 y 10:00) NO hay conflicto.
bool hayConflicto(const Seccion& a, const Seccion& b) {
    if (!compartenDia(a, b)) return false;
    return a.inicio < b.fin && b.inicio < a.fin;
}

// ---------------------------------------------------------------------------
// Backtracking recursivo
// ---------------------------------------------------------------------------
//
// Estado: (nivel, actual) -> ya se eligio una seccion para cada curso
//         0..nivel-1 y ninguna de ellas choca entre si.
// Caso base: nivel == numero de cursos -> horario completo y valido.
// Decision: que seccion del curso `nivel` agregar.
// Poda: si la seccion choca con alguna ya elegida, no se baja por esa rama.
// Retroceso: despues de explorar una opcion se quita (pop_back) y se prueba
//            la siguiente seccion.
void backtrack(const vector<Curso>& cursos, size_t nivel,
               vector<Seccion>& actual,
               vector<vector<Seccion>>& soluciones,
               Estadisticas& stats) {
    // Caso base: todos los cursos tienen seccion asignada
    if (nivel == cursos.size()) {
        soluciones.push_back(actual);
        return;
    }

    for (const Seccion& opcion : cursos[nivel].secciones) {
        stats.intentos++;

        // Verificar la opcion contra las secciones ya elegidas
        bool valida = true;
        for (const Seccion& elegida : actual) {
            if (hayConflicto(opcion, elegida)) {
                valida = false;
                break;
            }
        }

        if (!valida) {
            stats.podas++;   // se descarta toda la rama que empieza aqui
            continue;
        }

        actual.push_back(opcion);                               // elegir
        backtrack(cursos, nivel + 1, actual, soluciones, stats); // explorar
        actual.pop_back();                                      // retroceder
    }
}

// ---------------------------------------------------------------------------
// Salida
// ---------------------------------------------------------------------------

void imprimirHorario(const vector<Seccion>& horario, int numero) {
    cout << "Horario " << numero << ":\n";
    for (const Seccion& s : horario) {
        cout << "  " << s.curso << '-' << s.codigo << "  "
             << left << setw(4) << s.dias << right
             << minutosAHora(s.inicio) << '-' << minutosAHora(s.fin) << '\n';
    }
    cout << '\n';
}

void resolverYMostrar(const vector<Curso>& cursos, int maxMostrar) {
    size_t totalSecciones = 0;
    long long combinaciones = 1;
    for (const Curso& c : cursos) {
        totalSecciones += c.secciones.size();
        combinaciones *= (long long)c.secciones.size();
    }

    cout << "\nSMART SCHEDULER\n";
    cout << "Datos: " << cursos.size() << " cursos, "
         << totalSecciones << " secciones\n";
    cout << "Combinaciones completas sin poda: " << combinaciones << "\n";

    vector<Seccion> actual;
    vector<vector<Seccion>> soluciones;
    Estadisticas stats;
    backtrack(cursos, 0, actual, soluciones, stats);

    cout << "Horarios validos: " << soluciones.size() << "\n\n";

    if (soluciones.empty()) {
        cout << "No existe ningun horario valido: todas las combinaciones "
                "tienen al menos un conflicto.\n\n";
    } else {
        int n = (int)min<size_t>(soluciones.size(), (size_t)maxMostrar);
        for (int i = 0; i < n; i++) imprimirHorario(soluciones[i], i + 1);
    }

    cout << "Opciones intentadas: " << stats.intentos
         << "  (secciones consideradas en cualquier nivel de la recursion)\n";
    cout << "Podas por conflicto: " << stats.podas
         << "  (opciones descartadas porque chocaban con el horario parcial)\n\n";
}

// ---------------------------------------------------------------------------
// Casos de prueba 3, 4 y 5
// ---------------------------------------------------------------------------

static void probar(const string& nombre, const Seccion& a, const Seccion& b,
                   bool esperado) {
    bool r = hayConflicto(a, b);
    cout << "  " << nombre << ": "
         << a.dias << ' ' << minutosAHora(a.inicio) << '-' << minutosAHora(a.fin)
         << " vs "
         << b.dias << ' ' << minutosAHora(b.inicio) << '-' << minutosAHora(b.fin)
         << " -> " << (r ? "conflicto" : "sin conflicto")
         << (r == esperado ? "  [OK]" : "  [FALLO]") << '\n';
}

void ejecutarPruebasConflicto() {
    cout << "\nPRUEBAS DE CONFLICTO\n";
    Seccion a{"A", "001", "L", horaAMinutos("09:00"), horaAMinutos("10:00")};
    Seccion b{"B", "001", "L", horaAMinutos("10:00"), horaAMinutos("11:00")};
    probar("Intervalos consecutivos", a, b, false);

    Seccion c{"C", "001", "M", horaAMinutos("09:00"), horaAMinutos("10:00")};
    probar("Dias distintos       ", a, c, false);

    Seccion d{"D", "001", "L", horaAMinutos("09:30"), horaAMinutos("10:30")};
    probar("Solapamiento parcial ", a, d, true);
    cout << '\n';
}
