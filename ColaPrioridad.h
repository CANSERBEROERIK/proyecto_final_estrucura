#ifndef COLAPRIORIDAD_H
#define COLAPRIORIDAD_H

#include <iostream>
#include "Proceso.h"

using namespace std;

struct NodoCola {
    Proceso dato;
    NodoCola* siguiente;
    NodoCola(const Proceso& p) : dato(p), siguiente(nullptr) {}
};

class ColaPrioridad {
private:
    NodoCola* frente;
    NodoCola* final_;
    int cantidad;

public:
    ColaPrioridad() : frente(nullptr), final_(nullptr), cantidad(0) {}

    ~ColaPrioridad() {
        while (frente != nullptr) {
            NodoCola* temp = frente;
            frente = frente->siguiente;
            delete temp;
        }
    }

    bool estaVacia() const { return frente == nullptr; }
    int getCantidad() const { return cantidad; }

    void encolar(const Proceso& proceso) {
        NodoCola* nuevo = new NodoCola(proceso);
        if (frente == nullptr) {
            frente = nuevo;
            final_ = nuevo;
        } else if (proceso.prioridad < frente->dato.prioridad) {
            nuevo->siguiente = frente;
            frente = nuevo;
        } else {
            NodoCola* actual = frente;
            while (actual->siguiente != nullptr && actual->siguiente->dato.prioridad <= proceso.prioridad)
                actual = actual->siguiente;
            nuevo->siguiente = actual->siguiente;
            actual->siguiente = nuevo;
            if (nuevo->siguiente == nullptr)
                final_ = nuevo;
        }
        cantidad++;
        cout << "  Proceso ID " << proceso.id << " encolado con prioridad " << proceso.prioridad << "." << endl;
    }

    Proceso desencolar() {
        if (frente == nullptr) {
            cout << "  La cola esta vacia." << endl;
            return Proceso();
        }
        NodoCola* temp = frente;
        Proceso proceso = temp->dato;
        frente = frente->siguiente;
        if (frente == nullptr)
            final_ = nullptr;
        delete temp;
        cantidad--;
        cout << "  Proceso ID " << proceso.id << " desencolado para ejecucion." << endl;
        return proceso;
    }

    Proceso verFrente() const {
        if (frente == nullptr) {
            cout << "  La cola esta vacia." << endl;
            return Proceso();
        }
        return frente->dato;
    }

    void mostrarCola() const {
        if (frente == nullptr) {
            cout << "  La cola de ejecucion esta vacia." << endl;
            return;
        }
        cout << "\n  === COLA DE PLANIFICACION CPU ===" << endl;
        NodoCola* actual = frente;
        int posicion = 1;
        while (actual != nullptr) {
            cout << "  " << posicion << ". ";
            actual->dato.mostrar();
            actual = actual->siguiente;
            posicion++;
        }
        cout << "  ================================" << endl;
    }

    bool buscarEnCola(int id) const {
        NodoCola* actual = frente;
        while (actual != nullptr) {
            if (actual->dato.id == id)
                return true;
            actual = actual->siguiente;
        }
        return false;
    }

    bool removerDeCola(int id) {
        if (frente == nullptr) return false;
        if (frente->dato.id == id) {
            desencolar();
            return true;
        }
        NodoCola* actual = frente;
        while (actual->siguiente != nullptr && actual->siguiente->dato.id != id)
            actual = actual->siguiente;
        if (actual->siguiente == nullptr) return false;
        NodoCola* temp = actual->siguiente;
        actual->siguiente = temp->siguiente;
        if (temp == final_)
            final_ = actual;
        delete temp;
        cantidad--;
        return true;
    }

    Proceso* obtenerArreglo() const {
        if (cantidad == 0) return nullptr;
        Proceso* arreglo = new Proceso[cantidad];
        NodoCola* actual = frente;
        int i = 0;
        while (actual != nullptr) {
            arreglo[i] = actual->dato;
            actual = actual->siguiente;
            i++;
        }
        return arreglo;
    }
};

#endif
