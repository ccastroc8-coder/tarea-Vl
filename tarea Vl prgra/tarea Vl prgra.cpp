#include <iostream>                           //Carlos Daniel Castro Caceres
#include <string> 

using namespace std;

struct Nodo {
    string accion;
    Nodo* siguiente;
};

void push(Nodo*& pila, string accion) {
    Nodo* nuevo = new Nodo();
    nuevo->accion = accion;
    nuevo->siguiente = pila;
    pila = nuevo;
}

bool pop(Nodo*& pila, string& accion) {
    if (pila == NULL) {
        return false;
    }
    
    Nodo* temp = pila;
    accion = temp->accion;
    pila = temp->siguiente;
    delete temp;
    
    return true;
}

void mostrar(Nodo* pila) {
    if (pila == NULL) {
        cout << "Pila vacia.\n";
        return;
    }

    Nodo* actual = pila;
    while (actual != NULL) {
        cout << "- " << actual->accion << endl;
        actual = actual->siguiente;
    }
}

void limpiarPila(Nodo*& pila) {
    string basura;
    while (pop(pila, basura));
}

int main() {
    Nodo* pilaAcciones = NULL;
    Nodo* pilaRehacer = NULL;

    int opcion;
    string accion;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Realizar accion\n";
        cout << "2. Deshacer (UNDO)\n";
        cout << "3. Rehacer (REDO)\n";
        cout << "4. Mostrar acciones actuales\n";
        cout << "5. Mostrar pila de rehacer\n";
        cout << "6. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore(); // limpiar buffer

        switch (opcion) {
            case 1:
                cout << "Ingrese la accion: ";
                getline(cin, accion);

                push(pilaAcciones, accion);
                limpiarPila(pilaRehacer);

                cout << "Accion realizada.\n";
                break;

            case 2:
                if (pop(pilaAcciones, accion)) {
                    push(pilaRehacer, accion);
                    cout << "Accion deshecha: " << accion << endl;
                } else {
                    cout << "No hay acciones para deshacer.\n";
                }
                break;

            case 3:
                if (pop(pilaRehacer, accion)) {
                    push(pilaAcciones, accion);
                    cout << "Accion rehecha: " << accion << endl;
                } else {
                    cout << "No hay acciones para rehacer.\n";
                }
                break;

            case 4:
                cout << "\nAcciones actuales:\n";
                mostrar(pilaAcciones);
                break;

            case 5:
                cout << "\nAcciones deshechas (rehacer):\n";
                mostrar(pilaRehacer);
                break;

            case 6:
                cout << "Saliendo...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
        }

    } while (opcion != 6);

    limpiarPila(pilaAcciones);
    limpiarPila(pilaRehacer);

    return 0;
}