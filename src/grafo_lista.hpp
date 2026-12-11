#ifndef GRAFO_LISTA_HPP
#define GRAFO_LISTA_HPP

#include <iostream>
#include <stdexcept>
#include <limits>

template <typename T>
class GrafoLista {
private:
    struct NodoAdyacencia {
        int destino;
        double peso;
        NodoAdyacencia* siguiente;

        NodoAdyacencia(int dest, double p = 1.0, NodoAdyacencia* sig = nullptr)
            : destino(dest), peso(p), siguiente(sig) {}
    };

    static constexpr int CAPACIDAD_INICIAL = 8;

    T* vertices;
    NodoAdyacencia** listas;
    int cantidad;
    int capacidad;
    bool dirigido;

    void limpiarListas(NodoAdyacencia** arr, int tam) {
        if (arr == nullptr) return;
        for (int i = 0; i < tam; ++i) {
            NodoAdyacencia* actual = arr[i];
            while (actual != nullptr) {
                NodoAdyacencia* temp = actual;
                actual = actual->siguiente;
                delete temp;
            }
            arr[i] = nullptr;
        }
    }

    void liberarMemoria() {
        limpiarListas(listas, capacidad);
        delete[] listas;
        listas = nullptr;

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
        NodoAdyacencia** nuevasListas = new NodoAdyacencia*[nuevaCapacidad];
        for (int i = 0; i < nuevaCapacidad; ++i) {
            nuevasListas[i] = nullptr;
        }

        int copiar = (cantidad < nuevaCapacidad) ? cantidad : nuevaCapacidad;
        for (int i = 0; i < copiar; ++i) {
            nuevosVertices[i] = vertices[i];
            nuevasListas[i] = listas[i];
            if (listas != nullptr) {
                listas[i] = nullptr;
            }
        }

        liberarMemoria();
        vertices = nuevosVertices;
        listas = nuevasListas;
        capacidad = nuevaCapacidad;
        cantidad = copiar;
    }

    void insertarEnLista(int origen, int destino, double peso) {
        NodoAdyacencia* actual = listas[origen];
        while (actual != nullptr) {
            if (actual->destino == destino) {
                actual->peso = peso;
                return;
            }
            actual = actual->siguiente;
        }
        listas[origen] = new NodoAdyacencia(destino, peso, listas[origen]);
    }

    void quitarDeLista(int origen, int destino) {
        NodoAdyacencia* actual = listas[origen];
        NodoAdyacencia* anterior = nullptr;
        while (actual != nullptr) {
            if (actual->destino == destino) {
                if (anterior == nullptr) {
                    listas[origen] = actual->siguiente;
                } else {
                    anterior->siguiente = actual->siguiente;
                }
                delete actual;
                return;
            }
            anterior = actual;
            actual = actual->siguiente;
        }
    }

public:
    explicit GrafoLista(bool esDirigido = false, int capacidadInicial = CAPACIDAD_INICIAL)
        : vertices(nullptr), listas(nullptr), cantidad(0), capacidad(0), dirigido(esDirigido) {
        reservar(capacidadInicial);
    }

    ~GrafoLista() {
        liberarMemoria();
    }

    GrafoLista(const GrafoLista&) = delete;
    GrafoLista& operator=(const GrafoLista&) = delete;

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
            throw std::out_of_range("Indice de vertice fuera de rango en GrafoLista.");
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
                throw std::overflow_error("Capacidad maxima alcanzada en GrafoLista.");
            }
            reservar(capacidad * 2);
        }

        int idx = cantidad;
        vertices[idx] = dato;
        listas[idx] = nullptr;
        ++cantidad;
        return idx;
    }

    void eliminarVertice(int idx) {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice invalido al eliminar en GrafoLista.");
        }

        NodoAdyacencia* actual = listas[idx];
        while (actual != nullptr) {
            NodoAdyacencia* temp = actual;
            actual = actual->siguiente;
            delete temp;
        }

        for (int i = idx; i < cantidad - 1; ++i) {
            vertices[i] = vertices[i + 1];
            listas[i] = listas[i + 1];
        }
        listas[cantidad - 1] = nullptr;
        --cantidad;

        for (int i = 0; i < cantidad; ++i) {
            NodoAdyacencia* nodo = listas[i];
            NodoAdyacencia* prev = nullptr;
            while (nodo != nullptr) {
                if (nodo->destino == idx) {
                    NodoAdyacencia* borrar = nodo;
                    if (prev == nullptr) {
                        listas[i] = nodo->siguiente;
                    } else {
                        prev->siguiente = nodo->siguiente;
                    }
                    nodo = nodo->siguiente;
                    delete borrar;
                } else {
                    if (nodo->destino > idx) {
                        nodo->destino -= 1;
                    }
                    prev = nodo;
                    nodo = nodo->siguiente;
                }
            }
        }
    }

    void agregarArista(int origen, int destino, double peso = 1.0) {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de origen o destino fuera de rango en GrafoLista.");
        }
        if (peso < 0.0) {
            throw std::invalid_argument("El peso de la arista no puede ser negativo.");
        }

        insertarEnLista(origen, destino, peso);
        if (!dirigido) {
            insertarEnLista(destino, origen, peso);
        }
    }

    void eliminarArista(int origen, int destino) {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de origen o destino fuera de rango al eliminar arista.");
        }

        quitarDeLista(origen, destino);
        if (!dirigido) {
            quitarDeLista(destino, origen);
        }
    }

    bool existeArista(int origen, int destino) const {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            return false;
        }
        NodoAdyacencia* actual = listas[origen];
        while (actual != nullptr) {
            if (actual->destino == destino) {
                return true;
            }
            actual = actual->siguiente;
        }
        return false;
    }

    double obtenerPeso(int origen, int destino) const {
        if (!indiceValido(origen) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de origen o destino fuera de rango al consultar peso.");
        }
        NodoAdyacencia* actual = listas[origen];
        while (actual != nullptr) {
            if (actual->destino == destino) {
                return actual->peso;
            }
            actual = actual->siguiente;
        }
        throw std::runtime_error("No existe arista entre los vertices indicados.");
    }

    int gradoSalida(int idx) const {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice fuera de rango al calcular grado de salida.");
        }
        int grado = 0;
        NodoAdyacencia* actual = listas[idx];
        while (actual != nullptr) {
            ++grado;
            actual = actual->siguiente;
        }
        return grado;
    }

    int gradoEntrada(int idx) const {
        if (!indiceValido(idx)) {
            throw std::out_of_range("Indice de vertice fuera de rango al calcular grado de entrada.");
        }
        int grado = 0;
        for (int i = 0; i < cantidad; ++i) {
            NodoAdyacencia* actual = listas[i];
            while (actual != nullptr) {
                if (actual->destino == idx) {
                    ++grado;
                }
                actual = actual->siguiente;
            }
        }
        return grado;
    }

    void imprimir() const {
        std::cout << "=== GrafoLista (" << (dirigido ? "Dirigido" : "No Dirigido")
                  << ", vertices: " << cantidad << ") ===" << std::endl;
        for (int i = 0; i < cantidad; ++i) {
            std::cout << "[" << i << "] " << vertices[i] << " -> ";
            NodoAdyacencia* actual = listas[i];
            if (actual == nullptr) {
                std::cout << "sin conexiones";
            }
            while (actual != nullptr) {
                std::cout << "(" << vertices[actual->destino] << ", peso=" << actual->peso << ")";
                if (actual->siguiente != nullptr) {
                    std::cout << ", ";
                }
                actual = actual->siguiente;
            }
            std::cout << std::endl;
        }
    }

    void recorridoBFS(int inicio) const {
        if (!indiceValido(inicio)) {
            throw std::out_of_range("Indice de inicio fuera de rango en recorridoBFS (GrafoLista).");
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

            NodoAdyacencia* vecino = listas[actual];
            while (vecino != nullptr) {
                int dest = vecino->destino;
                if (!visitado[dest]) {
                    visitado[dest] = true;
                    cola[fin++] = dest;
                }
                vecino = vecino->siguiente;
            }
        }
        std::cout << std::endl;

        delete[] cola;
        delete[] visitado;
    }

    void recorridoDFS(int inicio) const {
        if (!indiceValido(inicio)) {
            throw std::out_of_range("Indice de inicio fuera de rango en recorridoDFS (GrafoLista).");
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

            // Contar vecinos para apilar en orden directo sin recursion
            int numVecinos = 0;
            NodoAdyacencia* temp = listas[actual];
            while (temp != nullptr) {
                ++numVecinos;
                temp = temp->siguiente;
            }

            if (numVecinos > 0) {
                int* vecinos = new int[numVecinos];
                int idxV = 0;
                temp = listas[actual];
                while (temp != nullptr) {
                    vecinos[idxV++] = temp->destino;
                    temp = temp->siguiente;
                }
                for (int k = numVecinos - 1; k >= 0; --k) {
                    if (!visitado[vecinos[k]]) {
                        pila[tope++] = vecinos[k];
                    }
                }
                delete[] vecinos;
            }
        }
        std::cout << std::endl;

        delete[] pila;
        delete[] visitado;
    }

    void caminoMasCorto(int inicio, int destino) const {
        if (!indiceValido(inicio) || !indiceValido(destino)) {
            throw std::out_of_range("Indice de inicio o destino fuera de rango en caminoMasCorto (GrafoLista).");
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

            NodoAdyacencia* vecino = listas[u];
            while (vecino != nullptr) {
                int v = vecino->destino;
                double pesoArista = vecino->peso;
                if (!visitado[v]) {
                    double nuevaDist = dist[u] + pesoArista;
                    if (nuevaDist < dist[v]) {
                        dist[v] = nuevaDist;
                        padre[v] = u;
                    }
                }
                vecino = vecino->siguiente;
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