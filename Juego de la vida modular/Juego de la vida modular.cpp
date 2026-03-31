#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>

/**
 * @file main.cpp
 * @brief El juego de la vida implementado en c++ utilizando matrices.
 * @details El programa simula el comportamiento de celulas en una cuadricula
 * utilizando funciones modulares y la libreria chrono para los tiempos de espera entre cada generacion.
 */

const int LONGITUD_TABLERO_CONST = 10;

void inicializar_tablero(std::vector<std::vector<int>>& tablero, int longitud);
int calcular_vecinos_vivos(const std::vector<std::vector<int>>& tablero, int fila, int columna, int longitud);
void actualizar_tablero(std::vector<std::vector<int>>& tablero, int longitud);
void imprimir_tablero(const std::vector<std::vector<int>>& tablero, int longitud);

/**
 * @brief Función principal que controla el flujo, las entradas y el ciclo de vida.
 * @return 0 al finalizar la ejecución.
 */
int main() {
    int longitudTablero, numeroGeneraciones;

    std::cout << "Ingrese la longitud del tablero: ";
    std::cin >> longitudTablero;
    std::cout << "Ingrese el numero de generaciones: ";
    std::cin >> numeroGeneraciones;

    std::vector<std::vector<int>> tableroPrincipal(longitudTablero, std::vector<int>(longitudTablero, 0));
    inicializar_tablero(tableroPrincipal, longitudTablero);

    for (int i = 0; i < numeroGeneraciones; ++i) {
        system("cls");
        imprimir_tablero(tableroPrincipal, longitudTablero);
        actualizar_tablero(tableroPrincipal, longitudTablero);

        // pausa
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
    }

    return 0;
}

/**
 * @brief Establece el estado inicial de las celdas de manera aleatoria.
 * @param tablero Es la matriz donde se generan las celulas.
 * @param longitud Calcula el tamaño del area de juego.
 */
void inicializar_tablero(std::vector<std::vector<int>>& tablero, int longitud) {
    srand(static_cast<unsigned int>(time(0)));
    for (int i = 0; i < longitud; ++i) {
        for (int j = 0; j < longitud; ++j) {
            tablero[i][j] = rand() % 2;
        }
    }
}

/**
 * @brief Revisa cuantas celulas vivas hay alrededor de una posición especifica.
 * @param tablero Matriz de consulta.
 * @param fila Define la posición vertical.
 * @param columna Define la posición horizontal.
 * @param longitud Define el Limite de la matriz.
 * @return Total de vecinos encontrados.
 */
int calcular_vecinos_vivos(const std::vector<std::vector<int>>& tablero, int fila, int columna, int longitud) {
    int contadorVecinos = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;

            int nuevaFila = fila + i;
            int nuevaColumna = columna + j;

            if (nuevaFila >= 0 && nuevaFila < longitud && nuevaColumna >= 0 && nuevaColumna < longitud) {
                if (tablero[nuevaFila][nuevaColumna] == 1) {
                    contadorVecinos++;
                }
            }
        }
    }
    return contadorVecinos;
}

/**
 * @brief Ejecuta las reglas basicas del juego de la vida en el tablero.
 * @param tablero Es la matriz que recibe los cambios entre generaciones.
 * @param longitud Tamaño de la matriz.
 */
void actualizar_tablero(std::vector<std::vector<int>>& tablero, int longitud) {
    std::vector<std::vector<int>> siguienteGeneracion = tablero;

    for (int f = 0; f < longitud; ++f) {
        for (int c = 0; c < longitud; ++c) {
            int vecinosVivos = calcular_vecinos_vivos(tablero, f, c, longitud);

            if (tablero[f][c] == 1) {
                if (vecinosVivos < 2 || vecinosVivos > 3) {
                    siguienteGeneracion[f][c] = 0;
                }
            }
            else {
                if (vecinosVivos == 3) {
                    siguienteGeneracion[f][c] = 1;
                }
            }
        }
    }
    tablero = siguienteGeneracion;
}

/**
 * @brief Dibuja el tablero en la consola.
 * @param tablero Es la matriz con los datos a visualizar.
 * @param longitud Tamaño del tablero.
 */
void imprimir_tablero(const std::vector<std::vector<int>>& tablero, int longitud) {
    for (int i = 0; i < longitud; ++i) {
        for (int j = 0; j < longitud; ++j) {
            std::cout << (tablero[i][j] == 1 ? "O " : ". ");
        }
        std::cout << std::endl;
    }
}