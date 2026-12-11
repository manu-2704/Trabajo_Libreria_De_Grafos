#ifndef GRAFO_LISTA_HPP
#define GRAFO_LISTA_HPP

#include <iostream>
#include <stdexcept>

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
};

#endif 