#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <iostream>
#include <string>

// Entidad principal: El Proceso
struct Proceso {
    int id;
    std::string nombre;
    int prioridad;
    int memoriaReq;
};

// Nodo genérico para las estructuras dinámicas
struct Nodo {
    Proceso info;
    Nodo* siguiente;
};

// --- GESTOR DE PROCESOS (Lista Enlazada) ---
struct ListaProcesos {
    Nodo* cabeza = nullptr;
    // Operaciones a implementar:
    // void insertar(Proceso p);
    // void eliminar(int id);
    // Nodo* buscar(int id);
};

// --- PLANIFICADOR DE CPU (Cola de Prioridad) ---
struct ColaPrioridad {
    Nodo* frente = nullptr;
    // Operaciones a implementar:
    // void encolarPrioridad(Proceso p);
    // Proceso desencolar();
};

// --- GESTOR DE MEMORIA (Pila/Stack) ---
struct PilaMemoria {
    Nodo* tope = nullptr;
    // Operaciones a implementar:
    // void push(Proceso p);
    // void pop();
};

#endif