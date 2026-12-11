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

        //Prueba del commit de vertices
        int idxA = gm.agregarVertice("Maracaibo");
        int idxB = gm.agregarVertice("Cabimas");
        cout << "Indice Maracaibo: " << idxA << ", Cabimas: " << idxB << endl;
        cout << "Buscar Cabimas: " << gm.buscarVertice("Cabimas") << endl;
        gm.eliminarVertice(idxB);
        cout << "Vertices en gm tras eliminar Cabimas: " << gm.totalVertices() << endl;

    } catch (const exception& e) {
        cerr << "Error al inicializar: " << e.what() << endl;
        return 1;
    }

    return 0;
}