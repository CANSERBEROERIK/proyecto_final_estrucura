#ifndef GESTORPROCESOS_H
#define GESTORPROCESOS_H

#include "ListaEnlazada.h"
#include <fstream>

using namespace std;

class GestorProcesos {
private:
    ListaEnlazada listaProcesos;
    int siguienteId;
    int generarId() { return siguienteId++; }

public:
    GestorProcesos() : siguienteId(1) {}

    ListaEnlazada& getLista() { return listaProcesos; }
    const ListaEnlazada& getLista() const { return listaProcesos; }

    void crearProceso(const string& nombre, int prioridad, int memoria, int tiempo) {
        Proceso nuevoProceso(generarId(), nombre, prioridad, memoria, tiempo);
        listaProcesos.insertar(nuevoProceso);
    }

    bool eliminarProceso(int id) { return listaProcesos.eliminar(id); }
    Proceso* buscarPorId(int id) { return listaProcesos.buscarPorId(id); }
    Proceso* buscarPorNombre(const string& nombre) { return listaProcesos.buscarPorNombre(nombre); }
    bool modificarPrioridad(int id, int nuevaPrioridad) { return listaProcesos.modificarPrioridad(id, nuevaPrioridad); }
    bool modificarEstado(int id, const string& nuevoEstado) { return listaProcesos.modificarEstado(id, nuevoEstado); }
    void mostrarTodos() const { listaProcesos.mostrarTodos(); }
    int cantidadProcesos() const { return listaProcesos.getCantidad(); }

    bool guardarEnArchivo(const string& nombreArchivo) {
        ofstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "  Error al abrir archivo." << endl;
            return false;
        }
        archivo << siguienteId << endl;
        archivo << listaProcesos.getCantidad() << endl;
        NodoLista* actual = listaProcesos.getCabeza();
        while (actual != nullptr) {
            archivo << actual->dato.serializar() << endl;
            actual = actual->siguiente;
        }
        archivo.close();
        cout << "  Procesos guardados en \"" << nombreArchivo << "\"." << endl;
        return true;
    }

    bool cargarDesdeArchivo(const string& nombreArchivo) {
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "  Archivo no encontrado." << endl;
            return false;
        }
        archivo >> siguienteId;
        archivo.ignore();
        int cantidad;
        archivo >> cantidad;
        archivo.ignore();
        for (int i = 0; i < cantidad; i++) {
            string linea;
            getline(archivo, linea);
            if (!linea.empty()) {
                Proceso p = Proceso::deserializar(linea);
                listaProcesos.insertar(p);
            }
        }
        archivo.close();
        cout << "  Procesos cargados desde \"" << nombreArchivo << "\"." << endl;
        return true;
    }
};

#endif
