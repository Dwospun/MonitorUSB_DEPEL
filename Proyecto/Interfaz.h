#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <string>
#include "Dispositivo.h"

void configurarInterfazConsola();
void limpiarPantallaInterfaz();
void pausarConsolaInterfaz(int anchoReferencia = 31);

void mostrarMenuPrincipal();
int leerOpcionSegura(int min, int max);

Dispositivo formularioRegistrarDispositivo(int idSugerido);
void formularioEditarDispositivo(Dispositivo& dispositivo);
void mostrarReporteEstadistico(Dispositivo lista[], int total);

#endif // INTERFAZ_H
