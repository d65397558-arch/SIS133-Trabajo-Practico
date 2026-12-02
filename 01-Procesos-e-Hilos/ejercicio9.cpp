#include <iostream>
#include <vector>
#include <string>
using namespace std;

template <typename T>
class SlotMap {
private:
    struct Slot {
        T dato;
        bool ocupado;
        int generacion;
        int siguiente;

        Slot() {
            ocupado = false;
            generacion = 1;
            siguiente = -1;
        }
    };

    vector<Slot> memoria;
    int primeroLibre;
    int generacionBase;

public:
    struct Handle {
        int indice;
        int generacion;
    };

    SlotMap() {
        primeroLibre = -1;
        generacionBase = 1;
    }

    Handle insert(T valor) {
        int indice;

        if (primeroLibre != -1) {
            indice = primeroLibre;
            primeroLibre = memoria[indice].siguiente;
        } else {
            indice = memoria.size();
            memoria.push_back(Slot());
            memoria[indice].generacion = generacionBase;
        }

        memoria[indice].dato = valor;
        memoria[indice].ocupado = true;

        Handle h;
        h.indice = indice;
        h.generacion = memoria[indice].generacion;

        return h;
    }

    T* get(Handle h) {
        if (h.indice < 0 || h.indice >= (int)memoria.size())
            return nullptr;

        if (!memoria[h.indice].ocupado ||
            memoria[h.indice].generacion != h.generacion)
            return nullptr;

        return &memoria[h.indice].dato;
    }

    void erase(Handle h) {
        if (get(h) == nullptr) {
            cout << "Elemento no encontrado.\n";
            return;
        }

        memoria[h.indice].ocupado = false;
        memoria[h.indice].generacion++;

        memoria[h.indice].siguiente = primeroLibre;
        primeroLibre = h.indice;

        cout << "Elemento eliminado correctamente.\n";
    }

    void destroy() {
        memoria.clear();
        primeroLibre = -1;
        generacionBase++;

        cout << "Memoria liberada completamente.\n";
    }

    void visualizarMemoria() {
        cout << "\n========== VISUALIZADOR DE MEMORIA ==========\n";

        for (int i = 0; i < (int)memoria.size(); i++) {
            if (memoria[i].ocupado) {
                cout << "\033[32m";
                cout << "[OCUPADO: " << memoria[i].dato << "]";
            } else {
                cout << "\033[31m";
                cout << "[LIBRE]";
            }

            cout << "\033[0m ";
        }

        cout << "\n=============================================\n";
    }
};

int main() {
    SlotMap<int> memoria;

    cout << "SISTEMA DE GESTION DE MEMORIA SLOTMAP\n";

    SlotMap<int>::Handle h1 = memoria.insert(10);
    SlotMap<int>::Handle h2 = memoria.insert(20);
    SlotMap<int>::Handle h3 = memoria.insert(30);

    cout << "\nInsertando elementos...\n";
    memoria.visualizarMemoria();

    cout << "\nConsultando el segundo elemento:\n";
    int* dato = memoria.get(h2);

    if (dato != nullptr)
        cout << "Valor encontrado: " << *dato << endl;
    else
        cout << "Elemento no encontrado.\n";

    cout << "\nEliminando el primer elemento...\n";
    memoria.erase(h1);
    memoria.visualizarMemoria();

    cout << "\nInsertando un nuevo elemento...\n";
    SlotMap<int>::Handle h4 = memoria.insert(40);
    memoria.visualizarMemoria();

    cout << "\nDestruyendo la memoria...\n";
    memoria.destroy();
    memoria.visualizarMemoria();

    return 0;
}
