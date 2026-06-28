#ifndef LISTAENLAZADA_H
#define LISTAENLAZADA_H

#include <iostream>
#include <fstream>
#include "Proceso.h"

using namespace std;

struct NodoLista {
    Proceso dato;
    NodoLista* siguiente;
    NodoLista(const Proceso& p) : dato(p), siguiente(nullptr) {}
};

class ListaEnlazada {
private:
    NodoLista* cabeza;
    int cantidad;

public:
    ListaEnlazada() : cabeza(nullptr), cantidad(0) {}

    ~ListaEnlazada() {
        while (cabeza != nullptr) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }

    bool estaVacia() const { return cabeza == nullptr; }
    int getCantidad() const { return cantidad; }
    NodoLista* getCabeza() const { return cabeza; }

    void insertar(const Proceso& proceso) {
        NodoLista* nuevo = new NodoLista(proceso);
        if (cabeza == nullptr) {
            cabeza = nuevo;
        } else {
            NodoLista* actual = cabeza;
            while (actual->siguiente != nullptr)
                actual = actual->siguiente;
            actual->siguiente = nuevo;
        }
        cantidad++;
        cout << "  Proceso ID " << proceso.id << " registrado exitosamente." << endl;
    }

    bool eliminar(int id) {
        if (cabeza == nullptr) {
            cout << "  No hay procesos registrados." << endl;
            return false;
        }
        if (cabeza->dato.id == id) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
            cantidad--;
            cout << "  Proceso ID " << id << " eliminado." << endl;
            return true;
        }
        NodoLista* actual = cabeza;
        while (actual->siguiente != nullptr && actual->siguiente->dato.id != id)
            actual = actual->siguiente;
        if (actual->siguiente == nullptr) {
            cout << "  Proceso ID " << id << " no encontrado." << endl;
            return false;
        }
        NodoLista* temp = actual->siguiente;
        actual->siguiente = temp->siguiente;
        delete temp;
        cantidad--;
        cout << "  Proceso ID " << id << " eliminado." << endl;
        return true;
    }

    Proceso* buscarPorId(int id) {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            if (actual->dato.id == id)
                return &(actual->dato);
            actual = actual->siguiente;
        }
        return nullptr;
    }

    Proceso* buscarPorNombre(const string& nombre) {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            if (actual->dato.nombre == nombre)
                return &(actual->dato);
            actual = actual->siguiente;
        }
        return nullptr;
    }

    bool modificarPrioridad(int id, int nuevaPrioridad) {
        Proceso* p = buscarPorId(id);
        if (p != nullptr) {
            int anterior = p->prioridad;
            p->prioridad = nuevaPrioridad;
            cout << "  Prioridad ID " << id << " cambiada de " << anterior << " a " << nuevaPrioridad << "." << endl;
            return true;
        }
        cout << "  Proceso ID " << id << " no encontrado." << endl;
        return false;
    }

    bool modificarEstado(int id, const string& nuevoEstado) {
        Proceso* p = buscarPorId(id);
        if (p != nullptr) {
            p->estado = nuevoEstado;
            cout << "  Estado ID " << id << " cambiado a \"" << nuevoEstado << "\"." << endl;
            return true;
        }
        cout << "  Proceso ID " << id << " no encontrado." << endl;
        return false;
    }

    void mostrarTodos() const {
        if (cabeza == nullptr) {
            cout << "  No hay procesos registrados." << endl;
            return;
        }
        cout << "\n  === LISTA DE PROCESOS (" << cantidad << " total) ===" << endl;
        NodoLista* actual = cabeza;
        int contador = 1;
        while (actual != nullptr) {
            cout << "  " << contador << ". ";
            actual->dato.mostrar();
            actual = actual->siguiente;
            contador++;
        }
        cout << "  ================================" << endl;
    }

    Proceso* obtenerArreglo() const {
        if (cantidad == 0) return nullptr;
        Proceso* arreglo = new Proceso[cantidad];
        NodoLista* actual = cabeza;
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
