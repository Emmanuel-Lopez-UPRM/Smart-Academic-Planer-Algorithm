#include <iostream>
#include <string>
#include <vector>

#include "implimentation.h"

using namespace std;

// Carga un CSV y ejecuta la busqueda.
static void ejecutarArchivo(const string& ruta) {
    vector<Curso> cursos;
    if (!cargarCSV(ruta, cursos)) {
        cout << "Error: no se pudo abrir \"" << ruta << "\"\n";
        return;
    }
    if (cursos.empty()) {
        cout << "El archivo no contiene secciones.\n";
        return;
    }
    cout << "Archivo: " << ruta;
    resolverYMostrar(cursos);
}

int main(int argc, char* argv[]) {
    // Uso directo: ./scheduler archivo.csv
    if (argc > 1) {
        ejecutarArchivo(argv[1]);
        return 0;
    }

    while (true) {
        cout << "===== SMART SCHEDULER =====\n"
             << "1. Datos base (smart_scheduler_ejemplo.csv)\n"
             << "2. Caso sin solucion (smart_scheduler_sin_solucion.csv)\n"
             << "3. Cargar otro archivo CSV\n"
             << "4. Pruebas de conflicto (casos 3, 4 y 5)\n"
             << "0. Salir\n"
             << "Opcion: ";

        string opcion;
        if (!getline(cin, opcion)) break;

        if (opcion == "1") {
            ejecutarArchivo("smart_scheduler_ejemplo.csv");
        } else if (opcion == "2") {
            ejecutarArchivo("smart_scheduler_sin_solucion.csv");
        } else if (opcion == "3") {
            cout << "Ruta del CSV: ";
            string ruta;
            getline(cin, ruta);
            ejecutarArchivo(ruta);
        } else if (opcion == "4") {
            ejecutarPruebasConflicto();
        } else if (opcion == "0") {
            break;
        } else {
            cout << "Opcion invalida.\n\n";
        }
    }
    return 0;
}
