#ifndef EVENTOS_H       // Evita que este encabezado se incluya mas de una vez al compilar
#define EVENTOS_H

#include "Dispositivo.h" // Incluye la definicion de Dispositivo para poder usarlo en las funciones

// Estructura que representa un evento ocurrido con un dispositivo USB
struct EventoUSB {
    char idEvento[20];      // Identificador unico del evento (ejemplo: EVT-0001)
    char idDispositivo[20]; // ID del dispositivo USB involucrado
    char tipoEvento[25];    // Tipo de accion (ejemplo: "Conexion", "Desconexion", "Baja")
    char fechaHora[20];     // Fecha y hora del evento en formato YYYY-MM-DD HH:MM
    char detalle[100];      // Descripcion corta o nota adicional del evento
};

// Agrega un nuevo evento al arreglo si aun hay espacio disponible
void registrarEvento(EventoUSB eventos[], int& totalEventos, int maxEventos,
                     const Dispositivo& disp, const char tipoEvento[],
                     const char fechaHora[], const char detalle[]);

// Imprime en pantalla todos los eventos registrados hasta el momento
void mostrarEventos(const EventoUSB eventos[], int totalEventos);

#endif // EVENTOS_H
