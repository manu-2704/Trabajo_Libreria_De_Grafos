#ifndef GRAFO_MATRIZ_HPP
#define GRAFO_MATRIZ_HPP

#include <iostream>
#include <stdexcept>
#include <limits>

template <typename T>
class GrafoMatriz {
private:
    static constexpr int CAPACIDAD_INICIAL = 8;
    static constexpr double SIN_ARISTA = std::numeric_limits<double>::infinity();

    T* vertices;
    double** matriz;
    int cantidad;
    int capacidad;
    bool dirigido;

    void liberarMemoria() {
        if (matriz != nullptr) {
            for (int i = 0; i < capacidad; ++i) {
                delete[] matriz[i];
            }
            delete[] matriz;
            matriz = nullptr;
        }
        delete[] vertices;
        vertices = nullptr;
        cantidad = 0;
        capacidad = 0;
    }

    void reservar(int nuevaCapacidad) {
        if (nuevaCapacidad <= 0) {
            throw std::invalid_argument("La capacidad del grafo debe ser mayor que cero.");
        }

        T* nuevosVertices = new T[nuevaCapacidad];
        double** nuevaMatriz = new double*[nuevaCapacidad];

        for (int i = 0; i < nuevaCapacidad; ++i) {
            nuevaMatriz[i] = new double[nuevaCapacidad];
            for (int j = 0; j < nuevaCapacidad; ++j) {
                nuevaMatriz[i][j] = SIN_ARISTA;
            }
        }

        int copiar = (cantidad < nuevaCapacidad) ? cantidad : nuevaCapacidad;
        for (int i = 0; i < copiar; ++i) {
            nuevosVertices[i] = vertices[i];
            for (int j = 0; j < copiar; ++j) {
                nuevaMatriz[i][j] = matriz[i][j];
            }
        }

        liberarMemoria();
        vertices = nuevosVertices;
        matriz = nuevaMatriz;
        capacidad = nuevaCapacidad;
        cantidad = copiar;
    }

public:
    explicit GrafoMatriz(bool esDirigido = false, int capacidadInicial = CAPACIDAD_INICIAL)
        : vertices(nullptr), matriz(nullptr), cantidad(0), capacidad(0), dirigido(esDirigido) {
        reservar(capacidadInicial);
    }

    ~GrafoMatriz() {
        liberarMemoria();
    }

    // Evitar copias accidentales con punteros crudos hasta implementar regla de copia completa
    GrafoMatriz(const GrafoMatriz&) = delete;
    GrafoMatriz& operator=(const GrafoMatriz&) = delete;

    bool esDirigido() const {
        return dirigido;
    }

    int totalVertices() const {
        return cantidad;
    }

    int capacidadActual() const {
        return capacidad;
    }

    bool indiceValido(int idx) const {
        return idx >= 0 && idx < cantidad;
    }

    const T& obtenerVertice(int idx) const {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice fuera de rango en GrafoMatriz.");
        }
        return vertices[idx];
    }

    int buscarVertice(const T& dato) const {
        for (int i = 0; i < cantidad; ++i) {
            if (vertices[i] == dato) {
                return i;
            }
        }
        return -1;
    }

    int agregarVertice(const T& dato) {
        if (cantidad == capacidad) {
            if (capacidad > (std::numeric_limits<int>::max() / 2)) {
                throw std::overflow_error("Capacidad maxima alcanzada en GrafoMatriz.");
            }
            reservar(capacidad * 2);
        }

        int idx = cantidad;
        vertices[idx] = dato;
        for (int i = 0; i <= idx; ++i) {
            matriz[idx][i] = SIN_ARISTA;
            matriz[i][idx] = SIN_ARISTA;
        }
        ++cantidad;
        return idx;
    }

    void eliminarVertice(int idx) {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice invalido al eliminar en GrafoMatriz.");
        }

        for (int i = idx; i < cantidad - 1; ++i) {
            vertices[i] = vertices[i + 1];
        }

        for (int i = idx; i < cantidad - 1; ++i) {
            for (int j = 0; j < cantidad; ++j) {
                matriz[i][j] = matriz[i + 1][j];
            }
        }

        for (int i = 0; i < cantidad - 1; ++i) {
            for (int j = idx; j < cantidad - 1; ++j) {
                matriz[i][j] = matriz[i][j + 1];
            }
        }

        for (int i = 0; i < cantidad; ++i) {
            matriz[cantidad - 1][i] = SIN_ARISTA;
            matriz[i][cantidad - 1] = SIN_ARISTA;
        }

        --cantidad;
    }

    void agregarArista(int origen, int destino, double peso = 1.0) {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de origen o destino fuera de rango en GrafoMatriz.");
        }
        if (peso < 0.0) {
            throw std::invalid_argument("El peso de la arista no puede ser negativo.");
        }

        matriz[origen][destino] = peso;
        if (!dirigido) {
            matriz[destino][origen] = peso;
        }
    }

    void eliminarArista(int origen, int destino) {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de origen o destino fuera de rango al eliminar arista.");
        }

        matriz[origen][destino] = SIN_ARISTA;
        if (!dirigido) {
            matriz[destino][origen] = SIN_ARISTA;
        }
    }

    bool existeArista(int origen, int destino) const {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            return false;
        }
        return matriz[origen][destino] != SIN_ARISTA;
    }

    double obtenerPeso(int origen, int destino) const {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de origen o destino fuera de rango al consultar peso.");
        }
        if (matriz[origen][destino] == SIN_ARISTA) {
            throw std::runtime_error("No existe arista entre los vertices indicados.");
        }
        return matriz[origen][destino];
    }

    int gradoSalida(int idx) const {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice fuera de rango al calcular grado de salida.");
        }
        int grado = 0;
        for (int j = 0; j < cantidad; ++j) {
            if (matriz[idx][j] != SIN_ARISTA) {
                ++grado;
            }
        }
        return grado;
    }

    int gradoEntrada(int idx) const {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice fuera de rango al calcular grado de entrada.");
        }
        int grado = 0;
        for (int i = 0; i < cantidad; ++i) {
            if (matriz[i][idx] != SIN_ARISTA) {
                ++grado;
            }
        }
        return grado;
    }

    void imprimir() const {
        std::cout << "=== GrafoMatriz (" << (dirigido ? "Dirigido" : "No Dirigido")
                  << ", vertices: " << cantidad << ") ===" << std::endl;
        for (int i = 0; i < cantidad; ++i) {
            std::cout << "[" << i << "] " << vertices[i] << " -> ";
            bool tieneVecinos = false;
            for (int j = 0; j < cantidad; ++j) {
                if (matriz[i][j] != SIN_ARISTA) {
                    if (tieneVecinos) std::cout << ", ";
                    std::cout << "(" << vertices[j] << ", peso=" << matriz[i][j] << ")";
                    tieneVecinos = true;
                }
            }
            if (!tieneVecinos) {
                std::cout << "sin conexiones";
            }
            std::cout << std::endl;
        }
    }

    void recorridoBFS(int inicio) const {
        if (!indiceValido(inicio)) {
            throw std::out_of_range("Indice de inicio fuera de rango en recorridoBFS (GrafoMatriz).");
        }

        bool* visitado = new bool[cantidad];
        int* cola = new int[cantidad];
        for (int i = 0; i < cantidad; ++i) {
            visitado[i] = false;
        }

        int frente = 0;
        int fin = 0;
        visitado[inicio] = true;
        cola[fin++] = inicio;

        std::cout << "BFS desde [" << inicio << "] " << vertices[inicio] << ": ";
        bool primero = true;
        while (frente < fin) {
            int actual = cola[frente++];
            if (!primero) {
                std::cout << " -> ";
            }
            std::cout << "[" << actual << "] " << vertices[actual];
            primero = false;

            for (int j = 0; j < cantidad; ++j) {
                if (matriz[actual][j] != SIN_ARISTA && !visitado[j]) {
                    visitado[j] = true;
                    cola[fin++] = j;
                }
            }
        }
        std::cout << std::endl;

        delete[] cola;
        delete[] visitado;
    }

    void recorridoDFS(int inicio) const {
        if (!indiceValido(inicio)) {
            throw std::out_of_range("Indice de inicio fuera de rango en recorridoDFS (GrafoMatriz).");
        }

        bool* visitado = new bool[cantidad];
        int* pila = new int[cantidad];
        for (int i = 0; i < cantidad; ++i) {
            visitado[i] = false;
        }

        int tope = 0;
        pila[tope++] = inicio;

        std::cout << "DFS desde [" << inicio << "] " << vertices[inicio] << ": ";
        bool primero = true;
        while (tope > 0) {
            int actual = pila[--tope];
            if (visitado[actual]) {
                continue;
            }
            visitado[actual] = true;

            if (!primero) {
                std::cout << " -> ";
            }
            std::cout << "[" << actual << "] " << vertices[actual];
            primero = false;

            for (int j = cantidad - 1; j >= 0; --j) {
                if (matriz[actual][j] != SIN_ARISTA && !visitado[j]) {
                    pila[tope++] = j;
                }
            }
        }
        std::cout << std::endl;

        delete[] pila;
        delete[] visitado;
    }

    void caminoMasCorto(int inicio, int destino) const {
        if (!indiceValido(inicio) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de inicio o destino fuera de rango en caminoMasCorto (GrafoMatriz).");
        }

        const double INF = std::numeric_limits<double>::infinity();
        double* dist = new double[cantidad];
        int* padre = new int[cantidad];
        bool* visitado = new bool[cantidad];

        for (int i = 0; i < cantidad; ++i) {
            dist[i] = INF;
            padre[i] = -1;
            visitado[i] = false;
        }

        dist[inicio] = 0.0;

        for (int iter = 0; iter < cantidad; ++iter) {
            int u = -1;
            double mejorDist = INF;

            for (int i = 0; i < cantidad; ++i) {
                if (!visitado[i] && dist[i] < mejorDist) {
                    mejorDist = dist[i];
                    u = i;
                }
            }

            if (u == -1 || mejorDist == INF) {
                break;
            }

            visitado[u] = true;

            for (int v = 0; v < cantidad; ++v) {
                if (!visitado[v] && matriz[u][v] != SIN_ARISTA) {
                    double nuevaDist = dist[u] + matriz[u][v];
                    if (nuevaDist < dist[v]) {
                        dist[v] = nuevaDist;
                        padre[v] = u;
                    }
                }
            }
        }

        if (dist[destino] == INF) {
            std::cout << "No existe camino de [" << inicio << "] " << vertices[inicio]
                      << " a [" << destino << "] " << vertices[destino] << "." << std::endl;
        } else {
            int* ruta = new int[cantidad];
            int pasos = 0;
            for (int actual = destino; actual != -1; actual = padre[actual]) {
                ruta[pasos++] = actual;
            }

            std::cout << "Camino mas corto de [" << inicio << "] " << vertices[inicio]
                      << " a [" << destino << "] " << vertices[destino]
                      << " (costo = " << dist[destino] << "): ";
            for (int i = pasos - 1; i >= 0; --i) {
                std::cout << "[" << ruta[i] << "] " << vertices[ruta[i]];
                if (i > 0) {
                    std::cout << " -> ";
                }
            }
            std::cout << std::endl;

            delete[] ruta;
        }

        delete[] visitado;
        delete[] padre;
        delete[] dist;
    }
};

#endif 