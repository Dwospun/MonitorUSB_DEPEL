#include "Eventos.h"  // Incluye la estructura EventoUSB y las declaraciones de funciones
#include <cstdio>     
#include <cstring>   
#include <iostream>  

using namespace std; // Evita tener que escribir std::

void registrarEvento(EventoUSB eventos[], int& totalEventos, int maxEventos,
                     const Dispositivo& disp, const char tipoEvento[],
                     const char fechaHora[], const char detalle[]) {
                     	
    // Revisa si el arreglo ya llego a su limite para evitar desbordamiento
    if (totalEventos >= maxEventos) {
        cout << "Capacidad maxima de eventos alcanzada.\n";
        return;
    }

    // Crea un registro temporal y llena cada campo con formato seguro
    EventoUSB nuevo;
    snprintf(nuevo.idEvento, sizeof(nuevo.idEvento), "EVT-%04d", totalEventos + 1);
    snprintf(nuevo.idDispositivo, sizeof(nuevo.idDispositivo), "%s", disp.id);
    snprintf(nuevo.tipoEvento, sizeof(nuevo.tipoEvento), "%s", tipoEvento);
    snprintf(nuevo.fechaHora, sizeof(nuevo.fechaHora), "%s", fechaHora);
    snprintf(nuevo.detalle, sizeof(nuevo.detalle), "%s", detalle);

    // Guarda el evento en la posicion actual y aumenta el contador total
    eventos[totalEventos] = nuevo;
    totalEventos++;
}

void mostrarEventos(const EventoUSB eventos[], int totalEventos) {
    // Avisa si todavia no se ha guardado ningun evento
    if (totalEventos == 0) {
        cout << "No hay eventos registrados.\n";
        return;
    }

    // Recorre todos los eventos guardados y los muestra en consola
    for (int i = 0; i < totalEventos; i++) {
        cout << "[" << eventos[i].idEvento << "] "
             << eventos[i].fechaHora << " | "
             << eventos[i].tipoEvento << " | Disp: "
             << eventos[i].idDispositivo << " | "
             << eventos[i].detalle << "\n";
    }
}
