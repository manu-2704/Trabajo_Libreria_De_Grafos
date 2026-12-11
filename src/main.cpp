#include <iostream>
#include <string>
#include "grafo_matriz.hpp"
#include "grafo_lista.hpp"
#include <stdexcept>

using namespace std;

using namespace std;

namespace {

void probarGrafoLista() {
    cout << "=== PRUEBA: GrafoLista<int> (Dirigido) ===" << endl;
    GrafoLista<int> gl(true, 4);

    int v0 = gl.agregarVertice(10);
    int v1 = gl.agregarVertice(20);
    int v2 = gl.agregarVertice(30);

    gl.agregarArista(v0, v1, 5.0);
    gl.agregarArista(v1, v2, 10.0);

    cout << "Capacidad inicial: " << gl.capacidadActual() << endl;
    cout << "Grado de salida de v0: " << gl.gradoSalida(v0) << endl;
    cout << "Grado de entrada de v2: " << gl.gradoEntrada(v2) << endl;
    cout << "Existe arista v0 -> v1: " << gl.existeArista(v0, v1) << endl;
    cout << "Peso arista v0 -> v1: " << gl.obtenerPeso(v0, v1) << endl;

    gl.imprimir();
    gl.recorridoBFS(v0);
    gl.recorridoDFS(v0);
    gl.caminoMasCorto(v0, v2);
    cout << endl;
}

void probarGrafoMatriz() {
    cout << "=== PRUEBA: GrafoMatriz<string> (No dirigido) ===" << endl;
    GrafoMatriz<string> gm(false, 4);

    int idxA = gm.agregarVertice("Maracaibo");
    int idxB = gm.agregarVertice("Cabimas");
    int idxC = gm.agregarVertice("Ciudad Ojeda");

    cout << "Capacidad inicial: " << gm.capacidadActual() << endl;
    cout << "Indice Maracaibo: " << idxA << ", Cabimas: " << idxB << endl;
    cout << "Buscar Cabimas: " << gm.buscarVertice("Cabimas") << endl;

    gm.agregarArista(idxA, idxB, 12.0);
    gm.agregarArista(idxB, idxC, 8.0);
    gm.eliminarArista(idxB, idxC);
    gm.agregarArista(idxA, idxC, 25.0);

    gm.eliminarVertice(idxB);
    cout << "Vertices tras eliminar Cabimas: " << gm.totalVertices() << endl;

    gm.imprimir();
    gm.recorridoBFS(idxA);
    gm.recorridoDFS(idxA);
    cout << endl;
}

void probarCasosLimite() {
    cout << "=== PRUEBA: Casos limite y validaciones ===" << endl;
    GrafoMatriz<string> gmTest(true, 2);

    int m0 = gmTest.agregarVertice("A");
    int m1 = gmTest.agregarVertice("B");
    int m2 = gmTest.agregarVertice("C"); 
    int m3 = gmTest.agregarVertice("D"); 

    gmTest.agregarArista(m0, m2, 50.0);
    gmTest.agregarArista(m0, m1, 5.0);
    gmTest.agregarArista(m1, m2, 4.0);

    gmTest.caminoMasCorto(m0, m2); 
    gmTest.caminoMasCorto(m0, m3); 
    gmTest.caminoMasCorto(m1, m1); 

    cout << "existeArista(-1, 0): " << gmTest.existeArista(-1, 0) << endl;

    try {
        gmTest.agregarArista(m0, m1, -2.0);
    } catch (const invalid_argument& e) {
        cout << "[OK peso negativo]: " << e.what() << endl;
    }

    try {
        gmTest.obtenerPeso(m0, m3);
    } catch (const runtime_error& e) {
        cout << "[OK sin arista]: " << e.what() << endl;
    }

    try {
        gmTest.recorridoBFS(99);
    } catch (const out_of_range& e) {
        cout << "[OK fuera de rango]: " << e.what() << endl;
    }

    gmTest.eliminarArista(m1, m2);
    gmTest.caminoMasCorto(m0, m2); 
}

} 

int main() {
    try {
        probarGrafoLista();
        probarGrafoMatriz();
        probarCasosLimite();
    } catch (const exception& e) {
        cerr << "Error inesperado: " << e.what() << endl;
        return 1;
    }

    return 0;
}