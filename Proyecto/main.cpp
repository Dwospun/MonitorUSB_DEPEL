#include <iostream>
#include <cstdio>
#include "Dispositivo.h"
#include "Interfaz.h"

using namespace std;

int main() {
    const int MAX_DISPOSITIVOS = 100;
    Dispositivo lista[MAX_DISPOSITIVOS];
    int total = 0;
    int opcion = 0;

    configurarInterfazConsola();

    do {
        mostrarMenuPrincipal();
        opcion = leerOpcionSegura(1, 9);

        switch (opcion) {
            case 1:
                limpiarPantallaInterfaz();
                cout << "[PENDIENTE] Aqui ira el modulo de deteccion de Eder.\n";
                pausarConsolaInterfaz();
                break;

            case 2: {
                if (total < MAX_DISPOSITIVOS) {
                    char nuevoId[20];
                    sprintf(nuevoId, "USB-%03d", total + 1);
                    lista[total] = formularioRegistrarDispositivo(nuevoId);
                    total++;
                } else {
                    cout << "\n[ERROR] Capacidad maxima alcanzada.\n";
                }
                pausarConsolaInterfaz();
                break;
            }

            case 3:
                limpiarPantallaInterfaz();
                cout << "=== DISPOSITIVOS REGISTRADOS (" << total << ") ===\n\n";
                for (int i = 0; i < total; ++i) {
                    cout << lista[i].id << " | " << lista[i].nombre
                         << " (" << lista[i].tipo << ") - Estado: "
                         << lista[i].estado << "\n";
                }
                pausarConsolaInterfaz();
                break;

            case 4:
                limpiarPantallaInterfaz();
                cout << "[PENDIENTE] Aqui ira la busqueda por ID de Leonardo.\n";
                pausarConsolaInterfaz();
                break;

            case 5:
                if (total > 0) {
                    formularioEditarDispositivo(lista[0]); // Prueba con el primer registro
                } else {
                    limpiarPantallaInterfaz();
                    cout << "[AVISO] No hay dispositivos registrados para editar.\n";
                }
                pausarConsolaInterfaz();
                break;

            case 6:
                limpiarPantallaInterfaz();
                cout << "[PENDIENTE] Aqui ira la eliminacion de Leonardo.\n";
                pausarConsolaInterfaz();
                break;

            case 7:
                limpiarPantallaInterfaz();
                cout << "[PENDIENTE] Aqui ira el historial de Emmanuel.\n";
                pausarConsolaInterfaz();
                break;

            case 8:
                mostrarReporteEstadistico(lista, total);
                pausarConsolaInterfaz();
                break;

            case 9:
                limpiarPantallaInterfaz();
                cout << "[INFO] Guardando estado y cerrando sistema de forma segura...\n";
                break;
        }
    } while (opcion != 9);

    return 0;
}
