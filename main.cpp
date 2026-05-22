#include <iostream>
#include "estructuras.h"

void mostrarMenu() {
    std::cout << "\n--- SISTEMA DE GESTION DE PROCESOS ---" << std::endl;
    std::cout << "1. Registrar Proceso (Lista Enlazada)" << std::endl;
    std::cout << "2. Enviar a Planificador (Cola Prioridad)" << std::endl;
    std::cout << "3. Asignar Memoria (Pila)" << std::endl;
    std::cout << "4. Guardar y Salir" << std::endl;
    std::cout << "Seleccione una opcion: ";
}

int main() {
    int opcion;
    // Instancias de nuestras estructuras
    ListaProcesos miLista;
    ColaPrioridad miCola;
    PilaMemoria miPila;

    do {
        mostrarMenu();
        std::cin >> opcion;

        switch(opcion) {
            case 1:
                std::cout << "Logica de insercion en lista..." << std::endl;
                break;
            case 2:
                std::cout << "Logica de encolamiento por prioridad..." << std::endl;
                break;
            case 3:
                std::cout << "Logica de asignacion en pila..." << std::endl;
                break;
            case 4:
                std::cout << "Guardando datos y saliendo..." << std::endl;
                break;
            default:
                std::cout << "Opcion no valida." << std::endl;
        }
    } while (opcion != 4);

    return 0;
}