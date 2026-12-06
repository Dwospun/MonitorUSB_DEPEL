#ifndef DISPOSITIVO_H
#define DISPOSITIVO_H

// Estructura base con arreglos char de tamaño fijo para acceso aleatorio binario (seekp / write)
struct Dispositivo {
    char id[20];
    char nombre[50];
    char tipo[30];          // Ej. "USB", "Mouse", "Teclado", "Otro"
    char fabricante[40];
    char modelo[40];
    char fechaRegistro[20]; // Formato YYYY-MM-DD HH:MM
    char estado[15];        // "Conectado", "Desconectado", "Baja"
    int conexiones;
};

#endif // DISPOSITIVO_H
