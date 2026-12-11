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

        //Prueba del commit de aristas
        int v0 = gl.agregarVertice(10);
        int v1 = gl.agregarVertice(20);
        int v2 = gl.agregarVertice(30);

        gl.agregarArista(0, 1, 5.0);
        gl.agregarArista(1, 2, 10.0);
        cout << "Grado de salida del vertice 0 en gl: " << gl.gradoSalida(v0) << endl;
        cout << "Grado de entrada del vertice 2 en gl: " << gl.gradoEntrada(v2) << endl;
        cout << "Existe arista de 0 a 1 en gl: " << gl.existeArista(v0, v1) << endl;
        cout << "Peso de la arista de 0 a 1 en gl: " << gl.obtenerPeso(v0, v1) << endl;

        //preba de recorridos
        gl.recorridoBFS(v0);
        gl.recorridoDFS(v0);

        //prueba camino mas corto
        gl.caminoMasCorto(v0, v2);

    } catch (const exception& e) {
        cerr << "Error al inicializar: " << e.what() << endl;
        return 1;
    }

    return 0;
}