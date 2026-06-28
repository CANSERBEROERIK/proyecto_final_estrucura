#ifndef PROCESO_H
#define PROCESO_H

#include <string>
#include <iostream>
#include <fstream>

using namespace std;

struct Proceso {
    int id;
    string nombre;
    int prioridad;
    string estado;
    int memoriaAsignada;
    int tiempoEstimado;

    Proceso() : id(0), nombre(""), prioridad(3), estado("Listo"), memoriaAsignada(0), tiempoEstimado(0) {}

    Proceso(int _id, string _nombre, int _prioridad, int _memoria, int _tiempo)
        : id(_id), nombre(_nombre), prioridad(_prioridad), estado("Listo"),
          memoriaAsignada(_memoria), tiempoEstimado(_tiempo) {}

    void mostrar() const {
        cout << "  ID: " << id
             << " | Nombre: " << nombre
             << " | Prioridad: " << prioridad
             << " | Estado: " << estado
             << " | Memoria: " << memoriaAsignada << " KB"
             << " | Tiempo: " << tiempoEstimado << "s" << endl;
    }

    string serializar() const {
        return to_string(id) + "," + nombre + "," + to_string(prioridad) + ","
               + estado + "," + to_string(memoriaAsignada) + "," + to_string(tiempoEstimado);
    }

    static Proceso deserializar(const string& linea) {
        Proceso p;
        size_t pos = 0;
        size_t nextPos;

        nextPos = linea.find(',', pos);
        p.id = stoi(linea.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        nextPos = linea.find(',', pos);
        p.nombre = linea.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        nextPos = linea.find(',', pos);
        p.prioridad = stoi(linea.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        nextPos = linea.find(',', pos);
        p.estado = linea.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        nextPos = linea.find(',', pos);
        p.memoriaAsignada = stoi(linea.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        p.tiempoEstimado = stoi(linea.substr(pos));

        return p;
    }
};

#endif
