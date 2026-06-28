#ifndef PILA_H
#define PILA_H

#include <iostream>
#include "Proceso.h"

using namespace std;

struct NodoPila {
    int idProceso;
    int tamanoBloque;
    string estado;
    NodoPila* siguiente;
    NodoPila(int _id, int _tamano, const string& _estado)
        : idProceso(_id), tamanoBloque(_tamano), estado(_estado), siguiente(nullptr) {}
};

class Pila {
private:
    NodoPila* tope;
    int cantidad;
    int memoriaTotal;
    int memoriaUsada;

public:
    Pila(int _memoriaTotal = 10240)
        : tope(nullptr), cantidad(0), memoriaTotal(_memoriaTotal), memoriaUsada(0) {}

    ~Pila() {
        while (tope != nullptr) {
            NodoPila* temp = tope;
            tope = tope->siguiente;
            delete temp;
        }
    }

    bool estaVacia() const { return tope == nullptr; }
    int getCantidad() const { return cantidad; }
    int getMemoriaTotal() const { return memoriaTotal; }
    int getMemoriaUsada() const { return memoriaUsada; }
    int getMemoriaDisponible() const { return memoriaTotal - memoriaUsada; }

    bool push(int idProceso, int tamanoBloque) {
        if (tamanoBloque <= 0) {
            cout << "  Error: Tamano debe ser mayor a 0." << endl;
            return false;
        }
        if (tamanoBloque > getMemoriaDisponible()) {
            cout << "  Error: No hay suficiente memoria." << endl;
            cout << "  Disponible: " << getMemoriaDisponible() << " KB | Solicitado: " << tamanoBloque << " KB" << endl;
            return false;
        }
        NodoPila* nuevo = new NodoPila(idProceso, tamanoBloque, "Ocupado");
        nuevo->siguiente = tope;
        tope = nuevo;
        cantidad++;
        memoriaUsada += tamanoBloque;
        cout << "  Memoria asignada: " << tamanoBloque << " KB al proceso ID " << idProceso << "." << endl;
        cout << "  Memoria: " << memoriaUsada << "/" << memoriaTotal << " KB" << endl;
        return true;
    }

    bool pop() {
        if (tope == nullptr) {
            cout << "  No hay bloques que liberar." << endl;
            return false;
        }
        NodoPila* temp = tope;
        int idLiberado = temp->idProceso;
        int tamanoLiberado = temp->tamanoBloque;
        tope = tope->siguiente;
        delete temp;
        cantidad--;
        memoriaUsada -= tamanoLiberado;
        cout << "  Memoria liberada: " << tamanoLiberado << " KB del proceso ID " << idLiberado << "." << endl;
        cout << "  Memoria: " << memoriaUsada << "/" << memoriaTotal << " KB" << endl;
        return true;
    }

    bool popPorId(int idProceso) {
        if (tope == nullptr) {
            cout << "  No hay bloques que liberar." << endl;
            return false;
        }
        if (tope->idProceso == idProceso)
            return pop();
        NodoPila* actual = tope;
        NodoPila* anterior = nullptr;
        while (actual != nullptr && actual->idProceso != idProceso) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) {
            cout << "  No se encontro memoria del proceso ID " << idProceso << "." << endl;
            return false;
        }
        anterior->siguiente = actual->siguiente;
        int tamanoLiberado = actual->tamanoBloque;
        delete actual;
        cantidad--;
        memoriaUsada -= tamanoLiberado;
        cout << "  Memoria liberada: " << tamanoLiberado << " KB del proceso ID " << idProceso << "." << endl;
        cout << "  Memoria: " << memoriaUsada << "/" << memoriaTotal << " KB" << endl;
        return true;
    }

    void verificarEstado() const {
        cout << "\n  === ESTADO DE LA MEMORIA ===" << endl;
        cout << "  Total:     " << memoriaTotal << " KB" << endl;
        cout << "  Usada:     " << memoriaUsada << " KB" << endl;
        cout << "  Libre:     " << getMemoriaDisponible() << " KB" << endl;
        cout << "  Bloques:   " << cantidad << endl;
        if (tope != nullptr) {
            cout << "\n  Pilab de bloques (tope primero):" << endl;
            NodoPila* actual = tope;
            int nivel = 1;
            while (actual != nullptr) {
                cout << "    Nivel " << nivel << ": ID " << actual->idProceso
                     << " | " << actual->tamanoBloque << " KB | " << actual->estado << endl;
                actual = actual->siguiente;
                nivel++;
            }
        }
        cout << "  ==============================" << endl;
    }

    bool procesoTieneMemoria(int idProceso) const {
        NodoPila* actual = tope;
        while (actual != nullptr) {
            if (actual->idProceso == idProceso)
                return true;
            actual = actual->siguiente;
        }
        return false;
    }

    int obtenerMemoriaProceso(int idProceso) const {
        NodoPila* actual = tope;
        while (actual != nullptr) {
            if (actual->idProceso == idProceso)
                return actual->tamanoBloque;
            actual = actual->siguiente;
        }
        return 0;
    }
};

#endif
