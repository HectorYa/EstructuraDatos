#include <iostream> 
#include <string>
using namespace std;

// Estructura basica de un proceso 
struct Proceso {
    int id;
    string nombre; 
    int prioridad;
};

// ==========================================
// 1. LISTA ENLAZADA (Para registrar procesos)
// ==========================================
struct NodoLista { 
    Proceso info; 
    NodoLista* sgte;
} *cabeza = NULL;

void agregarProcesoLista(int id, string nom, int prio) { 
    NodoLista* nuevo = new NodoLista();
    nuevo->info.id = id; 
    nuevo->info.nombre = nom;
    nuevo->info.prioridad = prio; 
    nuevo->sgte = NULL;
    
    if (cabeza == NULL) { 
        cabeza = nuevo;
    } else {
        NodoLista* aux = cabeza; 
        while (aux->sgte != NULL) {
            aux = aux->sgte;
        }
        aux->sgte = nuevo;
    }
    cout << "Proceso registrado en la Lista.\n";
}

void mostrarLista() { 
    NodoLista* aux = cabeza;
    if (!aux) cout << "La lista esta vacia.\n"; 
    while (aux != NULL) {
        cout << "ID: " << aux->info.id << " | Nombre: " << aux->info.nombre
             << " | Prioridad: " << aux->info.prioridad << "\n"; 
        aux = aux->sgte;
    }
}

// ==========================================
// 2. COLA DE PRIORIDAD (Planificador de CPU)
// ==========================================
struct NodoCola { 
    Proceso info; 
    NodoCola* sgte;
} *frente = NULL;

void encolarCPU(Proceso p) {
    NodoCola* nuevo = new NodoCola(); 
    nuevo->info = p;
    nuevo->sgte = NULL;
    
    if (frente == NULL || p.prioridad > frente->info.prioridad) { 
        nuevo->sgte = frente;
        frente = nuevo;
    } else {
        NodoCola* aux = frente;
        while (aux->sgte != NULL && aux->sgte->info.prioridad >= p.prioridad) { 
            aux = aux->sgte;
        }
        nuevo->sgte = aux->sgte; 
        aux->sgte = nuevo;
    }
    cout << "Proceso enviado a la Cola de CPU.\n";
}

void ejecutarCPU() {
    if (frente == NULL) {
        cout << "No hay procesos en la Cola de CPU.\n"; return;
    }
    NodoCola* aux = frente;
    cout << ">>> Ejecutando proceso: " << aux->info.nombre 
         << " (Prioridad: " << aux->info.prioridad << ")\n"; 
    frente = frente->sgte; 
    delete aux;
}

// ==========================================
// 3. PILA (Gestor de Memoria)
// ==========================================
struct NodoPila { 
    int idProceso; 
    NodoPila* sgte;
} *tope = NULL;

void asignarMemoria(int id) { 
    NodoPila* nuevo = new NodoPila(); 
    nuevo->idProceso = id;
    nuevo->sgte = tope; 
    tope = nuevo;
    cout << "Memoria asignada al proceso ID: " << id << " en la Pila.\n";
}

void liberarMemoria() { 
    if (tope == NULL) {
        cout << "La pila de memoria esta vacia.\n"; return;
    }
    NodoPila* aux = tope;
    cout << "Memoria liberada (Proceso ID: " << aux->idProceso << ").\n"; 
    tope = tope->sgte;
    delete aux;
}

int main() {
    int opcion, id, prio; 
    string nom;
    do {
        cout << "\n--- SISTEMA DE PROCESOS ---\n";
        cout << "1. Agregar Proceso (Lista y Memoria)\n"; 
        cout << "2. Mostrar Lista de Procesos\n";
        cout << "3. Enviar proceso a CPU (Cola)\n"; 
        cout << "4. Ejecutar proceso en CPU\n";
        cout << "5. Liberar Memoria (Pila)\n";
        cout << "6. Salir\n"; 
        cout << "Opcion: "; 
        cin >> opcion;
        
        switch (opcion) { 
            case 1:
                cout << "ID: "; cin >> id;
                cout << "Nombre: "; cin >> nom; 
                cout << "Prioridad: "; cin >> prio; 
                agregarProcesoLista(id, nom, prio); 
                asignarMemoria(id);
                break; 
            case 2:
                mostrarLista(); 
                break;
            case 3:
                cout << "Ingrese el ID del proceso a encolar: "; 
                cin >> id;
                {
                    NodoLista* aux = cabeza; 
                    bool encontrado = false; 
                    while (aux != NULL) {
                        if (aux->info.id == id) { 
                            encolarCPU(aux->info); 
                            encontrado = true; 
                            break;
                        }
                        aux = aux->sgte;
                    }
                    if (!encontrado) cout << "Proceso no encontrado.\n";
                }
                break; 
            case 4:
                ejecutarCPU(); 
                break;
            case 5:
                liberarMemoria(); 
                break;
            case 6:
                cout << "Saliendo...\n"; 
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 6); 
    return 0;
}
