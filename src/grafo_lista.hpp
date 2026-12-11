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
};

#endif 