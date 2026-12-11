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

        // [NUEVO - PRUEBA CASOS LIMITE]
        std::cout << "\n--- PRUEBAS DE CASOS LIMITE ---" << std::endl;

        GrafoMatriz<std::string> gmTest(true, 2); // Dirigido, capacidad inicial pequena (2)
        int m0 = gmTest.agregarVertice("A");
        int m1 = gmTest.agregarVertice("B");
        int m2 = gmTest.agregarVertice("C"); // Fuerza crecimiento de capacidad
        int m3 = gmTest.agregarVertice("D"); // Vertice aislado para probar sin camino

        // Camino directo caro (50.0) vs camino alternativo barato (5.0 + 4.0 = 9.0)
        gmTest.agregarArista(m0, m2, 50.0);
        gmTest.agregarArista(m0, m1, 5.0);
        gmTest.agregarArista(m1, m2, 4.0);

        gmTest.imprimir();
        gmTest.recorridoBFS(m0);
        gmTest.recorridoDFS(m0);
        gmTest.caminoMasCorto(m0, m2); // Debe elegir A -> B -> C con costo 9
        gmTest.caminoMasCorto(m0, m3); // Sin camino hacia D
        gmTest.caminoMasCorto(m1, m1); // Mismo origen y destino (costo 0)

        std::cout << "existeArista(-1, 0): " << gmTest.existeArista(-1, 0) << std::endl;

        // Probar excepciones esperadas
        try {
            gmTest.agregarArista(m0, m1, -2.0);
        } catch (const std::invalid_argument& e) {
            std::cout << "[OK peso negativo]: " << e.what() << std::endl;
        }

        try {
            gmTest.obtenerPeso(m0, m3);
        } catch (const std::runtime_error& e) {
            std::cout << "[OK sin arista]: " << e.what() << std::endl;
        }

        try {
            gmTest.recorridoBFS(99);
        } catch (const std::out_of_range& e) {
            std::cout << "[OK fuera de rango]: " << e.what() << std::endl;
        }

        // Eliminar arista y re-evaluar camino mas corto
        gmTest.eliminarArista(m1, m2);
        gmTest.caminoMasCorto(m0, m2); // Ahora solo queda la directa de costo 50
        // [FIN NUEVO - PRUEBA CASOS LIMITE]

    } catch (const exception& e) {
        cerr << "Error al inicializar: " << e.what() << endl;
        return 1;
    }

    return 0;
}