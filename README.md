# Libreria de Grafos en C++

## Estructura del proyecto
```text
Trabajo_Grafos/
├── bin/
│   └── grafos.exe          # Ejecutable generado al compilar
├── src/
│   ├── grafo_lista.hpp     # Implementacion con listas de adyacencia
│   ├── grafo_matriz.hpp    # Implementacion con matriz de adyacencia
│   └── main.cpp            # Pruebas de funcionalidad y casos limite
└── README.md
```
## Compilacion y ejecucion (Windows / g++)
```bash
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/grafos.exe
.\bin\grafos.exe