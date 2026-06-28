#ifndef GESTORMEMORIA_H
#define GESTORMEMORIA_H

#include "Pila.h"

using namespace std;

class GestorMemoria {
private:
    Pila pilaMemoria;

public:
    GestorMemoria(int memoriaTotal = 10240) : pilaMemoria(memoriaTotal) {}

    bool asignarMemoria(int idProceso, int tamano) {
        cout << "\n  --- Asignando memoria ---" << endl;
        return pilaMemoria.push(idProceso, tamano);
    }

    bool liberarMemoria() {
        cout << "\n  --- Liberando memoria (tope) ---" << endl;
        return pilaMemoria.pop();
    }

    bool liberarMemoriaProceso(int idProceso) {
        cout << "\n  --- Liberando memoria del proceso ID " << idProceso << " ---" << endl;
        return pilaMemoria.popPorId(idProceso);
    }

    void verificarEstado() const { pilaMemoria.verificarEstado(); }
    bool procesoTieneMemoria(int idProceso) const { return pilaMemoria.procesoTieneMemoria(idProceso); }
    int obtenerMemoriaProceso(int idProceso) const { return pilaMemoria.obtenerMemoriaProceso(idProceso); }
    int getMemoriaDisponible() const { return pilaMemoria.getMemoriaDisponible(); }
    int getMemoriaTotal() const { return pilaMemoria.getMemoriaTotal(); }
    int getMemoriaUsada() const { return pilaMemoria.getMemoriaUsada(); }
    const Pila& getPila() const { return pilaMemoria; }
};

#endif
