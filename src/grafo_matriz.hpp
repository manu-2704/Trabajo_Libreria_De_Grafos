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
};

#endif 