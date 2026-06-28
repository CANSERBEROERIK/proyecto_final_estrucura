#include <iostream>
#include <string>
#include <limits>
#include "GestorProcesos.h"
#include "PlanificadorCPU.h"
#include "GestorMemoria.h"

using namespace std;

const string ARCHIVO_PROCESOS = "procesos.dat";

void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausar() {
    cout << "\n  Presione Enter para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int obtenerEntero(const string& mensaje) {
    int valor;
    cout << mensaje;
    while (!(cin >> valor)) {
        cout << "  Entrada invalida. Ingrese un numero: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return valor;
}

string obtenerString(const string& mensaje) {
    string valor;
    cout << mensaje;
    cin.ignore();
    getline(cin, valor);
    return valor;
}

void menuGestorProcesos(GestorProcesos& gestor) {
    int opcion;
    do {
        limpiarPantalla();
        cout << "\n  ==========================================" << endl;
        cout << "     GESTOR DE PROCESOS (Lista Enlazada)    " << endl;
        cout << "  ==========================================" << endl;
        cout << "  1. Crear nuevo proceso" << endl;
        cout << "  2. Eliminar proceso" << endl;
        cout << "  3. Buscar por ID" << endl;
        cout << "  4. Buscar por nombre" << endl;
        cout << "  5. Modificar prioridad" << endl;
        cout << "  6. Modificar estado" << endl;
        cout << "  7. Mostrar todos" << endl;
        cout << "  0. Volver" << endl;
        cout << "  ==========================================" << endl;
        cout << "  Procesos: " << gestor.cantidadProcesos() << endl;
        cout << "  ==========================================" << endl;
        opcion = obtenerEntero("  Opcion: ");

        switch (opcion) {
            case 1: {
                limpiarPantalla();
                cout << "\n  --- CREAR PROCESO ---" << endl;
                string nombre = obtenerString("  Nombre: ");
                int prioridad = obtenerEntero("  Prioridad (1=Alta, 5=Baja): ");
                int memoria = obtenerEntero("  Memoria (KB): ");
                int tiempo = obtenerEntero("  Tiempo (seg): ");
                if (prioridad < 1 || prioridad > 5)
                    cout << "  Prioridad invalida." << endl;
                else
                    gestor.crearProceso(nombre, prioridad, memoria, tiempo);
                pausar();
                break;
            }
            case 2: {
                limpiarPantalla();
                cout << "\n  --- ELIMINAR PROCESO ---" << endl;
                gestor.mostrarTodos();
                int id = obtenerEntero("  ID a eliminar: ");
                gestor.eliminarProceso(id);
                pausar();
                break;
            }
            case 3: {
                limpiarPantalla();
                cout << "\n  --- BUSCAR POR ID ---" << endl;
                int id = obtenerEntero("  ID: ");
                Proceso* p = gestor.buscarPorId(id);
                if (p != nullptr) { cout << "\n  Encontrado:" << endl; p->mostrar(); }
                else cout << "  No encontrado." << endl;
                pausar();
                break;
            }
            case 4: {
                limpiarPantalla();
                cout << "\n  --- BUSCAR POR NOMBRE ---" << endl;
                string nombre = obtenerString("  Nombre: ");
                Proceso* p = gestor.buscarPorNombre(nombre);
                if (p != nullptr) { cout << "\n  Encontrado:" << endl; p->mostrar(); }
                else cout << "  No encontrado." << endl;
                pausar();
                break;
            }
            case 5: {
                limpiarPantalla();
                cout << "\n  --- MODIFICAR PRIORIDAD ---" << endl;
                gestor.mostrarTodos();
                int id = obtenerEntero("  ID: ");
                int nueva = obtenerEntero("  Nueva prioridad (1-5): ");
                if (nueva < 1 || nueva > 5) cout << "  Invalida." << endl;
                else gestor.modificarPrioridad(id, nueva);
                pausar();
                break;
            }
            case 6: {
                limpiarPantalla();
                cout << "\n  --- MODIFICAR ESTADO ---" << endl;
                gestor.mostrarTodos();
                int id = obtenerEntero("  ID: ");
                cout << "  Estados: Listo, Ejecutando, Bloqueado, Terminado" << endl;
                string estado = obtenerString("  Nuevo estado: ");
                gestor.modificarEstado(id, estado);
                pausar();
                break;
            }
            case 7: {
                limpiarPantalla();
                gestor.mostrarTodos();
                pausar();
                break;
            }
            case 0: break;
            default: cout << "  Opcion invalida." << endl; pausar();
        }
    } while (opcion != 0);
}

void menuPlanificadorCPU(PlanificadorCPU& planificador, GestorProcesos& gestor) {
    int opcion;
    do {
        limpiarPantalla();
        cout << "\n  ==========================================" << endl;
        cout << "     PLANIFICADOR CPU (Cola de Prioridad)   " << endl;
        cout << "  ==========================================" << endl;
        cout << "  1. Encolar proceso" << endl;
        cout << "  2. Ejecutar siguiente" << endl;
        cout << "  3. Ver cola" << endl;
        cout << "  4. Remover de cola" << endl;
        cout << "  0. Volver" << endl;
        cout << "  ==========================================" << endl;
        cout << "  Cola: " << planificador.cantidadEnCola()
             << " | Ejecutados: " << planificador.getTotalEjecutados() << endl;
        cout << "  ==========================================" << endl;
        opcion = obtenerEntero("  Opcion: ");

        switch (opcion) {
            case 1: {
                limpiarPantalla();
                cout << "\n  --- ENCOLAR ---" << endl;
                if (gestor.cantidadProcesos() == 0) {
                    cout << "  No hay procesos. Cree uno primero." << endl;
                } else {
                    gestor.mostrarTodos();
                    int id = obtenerEntero("  ID a encolar: ");
                    Proceso* p = gestor.buscarPorId(id);
                    if (p != nullptr) planificador.encolarProceso(*p);
                    else cout << "  No encontrado." << endl;
                }
                pausar();
                break;
            }
            case 2: {
                limpiarPantalla();
                cout << "\n  --- EJECUTAR ---" << endl;
                planificador.ejecutarSiguiente(gestor.getLista());
                pausar();
                break;
            }
            case 3: {
                limpiarPantalla();
                planificador.mostrarCola();
                pausar();
                break;
            }
            case 4: {
                limpiarPantalla();
                planificador.mostrarCola();
                int id = obtenerEntero("  ID a remover: ");
                if (planificador.removerDeCola(id))
                    cout << "  Removido." << endl;
                else
                    cout << "  No esta en la cola." << endl;
                pausar();
                break;
            }
            case 0: break;
            default: cout << "  Invalida." << endl; pausar();
        }
    } while (opcion != 0);
}

void menuGestorMemoria(GestorMemoria& memoria, GestorProcesos& gestor) {
    int opcion;
    do {
        limpiarPantalla();
        cout << "\n  ==========================================" << endl;
        cout << "        GESTOR DE MEMORIA (Pila)            " << endl;
        cout << "  ==========================================" << endl;
        cout << "  1. Asignar memoria" << endl;
        cout << "  2. Liberar memoria (tope)" << endl;
        cout << "  3. Liberar por proceso" << endl;
        cout << "  4. Ver estado" << endl;
        cout << "  0. Volver" << endl;
        cout << "  ==========================================" << endl;
        cout << "  Memoria: " << memoria.getMemoriaUsada() << "/"
             << memoria.getMemoriaTotal() << " KB" << endl;
        cout << "  ==========================================" << endl;
        opcion = obtenerEntero("  Opcion: ");

        switch (opcion) {
            case 1: {
                limpiarPantalla();
                cout << "\n  --- ASIGNAR MEMORIA ---" << endl;
                if (gestor.cantidadProcesos() == 0) {
                    cout << "  No hay procesos." << endl;
                } else {
                    gestor.mostrarTodos();
                    int id = obtenerEntero("  ID proceso: ");
                    int tamano = obtenerEntero("  Tamano (KB): ");
                    memoria.asignarMemoria(id, tamano);
                }
                pausar();
                break;
            }
            case 2: {
                limpiarPantalla();
                memoria.liberarMemoria();
                pausar();
                break;
            }
            case 3: {
                limpiarPantalla();
                memoria.verificarEstado();
                int id = obtenerEntero("  ID proceso: ");
                memoria.liberarMemoriaProceso(id);
                pausar();
                break;
            }
            case 4: {
                limpiarPantalla();
                memoria.verificarEstado();
                pausar();
                break;
            }
            case 0: break;
            default: cout << "  Invalida." << endl; pausar();
        }
    } while (opcion != 0);
}

int main() {
    GestorProcesos gestor;
    PlanificadorCPU planificador;
    GestorMemoria memoria(10240);

    gestor.cargarDesdeArchivo(ARCHIVO_PROCESOS);

    int opcion;
    do {
        limpiarPantalla();
        cout << "\n  ====================================================" << endl;
        cout << "     SISTEMA DE GESTION DE PROCESOS - UNIDAD 3        " << endl;
        cout << "     Estructuras de Datos Dinamicas Lineales           " << endl;
        cout << "  ====================================================" << endl;
        cout << "  1. Gestor de Procesos   (Lista Enlazada)" << endl;
        cout << "  2. Planificador CPU     (Cola de Prioridad)" << endl;
        cout << "  3. Gestor de Memoria    (Pila)" << endl;
        cout << "  4. Guardar estado" << endl;
        cout << "  5. Cargar estado" << endl;
        cout << "  6. Resumen del sistema" << endl;
        cout << "  0. Salir" << endl;
        cout << "  ====================================================" << endl;
        cout << "  Procesos: " << gestor.cantidadProcesos()
             << " | Cola: " << planificador.cantidadEnCola()
             << " | Mem: " << memoria.getMemoriaUsada() << "/" << memoria.getMemoriaTotal() << " KB" << endl;
        cout << "  ====================================================" << endl;
        opcion = obtenerEntero("  Opcion: ");

        switch (opcion) {
            case 1: menuGestorProcesos(gestor); break;
            case 2: menuPlanificadorCPU(planificador, gestor); break;
            case 3: menuGestorMemoria(memoria, gestor); break;
            case 4:
                limpiarPantalla();
                gestor.guardarEnArchivo(ARCHIVO_PROCESOS);
                pausar();
                break;
            case 5:
                limpiarPantalla();
                gestor.cargarDesdeArchivo(ARCHIVO_PROCESOS);
                pausar();
                break;
            case 6: {
                limpiarPantalla();
                cout << "\n  ====================================================" << endl;
                cout << "              RESUMEN DEL SISTEMA                      " << endl;
                cout << "  ====================================================" << endl;
                cout << "  ESTRUCTURAS IMPLEMENTADAS:" << endl;
                cout << "    1. Lista Enlazada  -> Gestor de Procesos" << endl;
                cout << "    2. Cola Prioridad  -> Planificador CPU" << endl;
                cout << "    3. Pila            -> Gestor de Memoria" << endl;
                cout << "  ----------------------------------------------------" << endl;
                cout << "  Procesos:     " << gestor.cantidadProcesos() << endl;
                cout << "  En cola:      " << planificador.cantidadEnCola() << endl;
                cout << "  Ejecutados:   " << planificador.getTotalEjecutados() << endl;
                cout << "  Memoria:      " << memoria.getMemoriaUsada() << "/" << memoria.getMemoriaTotal() << " KB" << endl;
                cout << "  ====================================================" << endl;
                pausar();
                break;
            }
            case 0:
                gestor.guardarEnArchivo(ARCHIVO_PROCESOS);
                cout << "\n  Guardado. Hasta luego!" << endl;
                break;
            default: cout << "  Invalida." << endl; pausar();
        }
    } while (opcion != 0);

    return 0;
}
