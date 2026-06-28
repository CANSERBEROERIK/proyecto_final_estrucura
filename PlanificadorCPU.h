#ifndef PLANIFICADORCPU_H
#define PLANIFICADORCPU_H

#include "ColaPrioridad.h"
#include "ListaEnlazada.h"

using namespace std;

class PlanificadorCPU {
private:
    ColaPrioridad colaEjecucion;
    int totalEjecutados;

public:
    PlanificadorCPU() : totalEjecutados(0) {}

    void encolarProceso(const Proceso& proceso) { colaEjecucion.encolar(proceso); }

    bool ejecutarSiguiente(ListaEnlazada& listaProcesos) {
        if (colaEjecucion.estaVacia()) {
            cout << "  No hay procesos en la cola." << endl;
            return false;
        }
        Proceso ejecutado = colaEjecucion.desencolar();
        ejecutado.estado = "Ejecutando";
        Proceso* procesoEnLista = listaProcesos.buscarPorId(ejecutado.id);
        if (procesoEnLista != nullptr)
            procesoEnLista->estado = "Ejecutando";
        cout << "\n  === EJECUTANDO PROCESO ===" << endl;
        ejecutado.mostrar();
        cout << "  Simulando ejecucion..." << endl;
        ejecutado.estado = "Terminado";
        if (procesoEnLista != nullptr)
            procesoEnLista->estado = "Terminado";
        cout << "  Estado: \"Terminado\"" << endl;
        cout << "  =========================" << endl;
        totalEjecutados++;
        return true;
    }

    void mostrarCola() const { colaEjecucion.mostrarCola(); }
    bool estaEnCola(int id) const { return colaEjecucion.buscarEnCola(id); }
    bool removerDeCola(int id) { return colaEjecucion.removerDeCola(id); }
    int cantidadEnCola() const { return colaEjecucion.getCantidad(); }
    int getTotalEjecutados() const { return totalEjecutados; }
    const ColaPrioridad& getCola() const { return colaEjecucion; }
};

#endif
