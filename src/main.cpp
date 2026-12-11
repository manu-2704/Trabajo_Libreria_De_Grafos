#include <iostream>
#include <string>
#include "grafo_matriz.hpp"
#include "grafo_lista.hpp"

using namespace std;

int main() {
    try {
        GrafoMatriz<string> gm(false, 4);
        GrafoLista<int> gl(true, 4);

        cout << "Base de librerias de grafos inicializada correctamente." << endl;
        cout << "Capacidad inicial GrafoMatriz<string>: " << gm.capacidadActual() << endl;
        cout << "Capacidad inicial GrafoLista<int>: " << gl.capacidadActual() << endl;
    } catch (const exception& e) {
        cerr << "Error al inicializar: " << e.what() << endl;
        return 1;
    }

    return 0;
}