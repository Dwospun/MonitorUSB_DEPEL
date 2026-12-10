#include "Interfaz.h"
#include <iostream>
#include <string>
#include <cstring>
#include <limits>
#include <cstdlib>
#include <windows.h>

using namespace std;

namespace {
    enum ColorConsola {
        COLOR_NORMAL = 7,
        COLOR_TITULO = 11,
        COLOR_SECCION = 14,
        COLOR_EXITO = 10,
        COLOR_ERROR = 12,
        COLOR_AVISO = 13
    };

    void establecerColor(int color) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    }

    int obtenerAnchoConsola() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
            return csbi.srWindow.Right - csbi.srWindow.Left + 1;
        }
        return 80;
    }

    int obtenerAltoConsola() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
            return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        }
        return 25;
    }

    int calcularMargen(int anchoVisual) {
        int anchoConsola = obtenerAnchoConsola();
        int margen = (anchoConsola - anchoVisual) / 2;
        return (margen > 0) ? margen : 0;
    }

    void imprimirCentrado(const string& texto, int anchoVisual, bool saltoLinea = true) {
        int margen = calcularMargen(anchoVisual);
        if (margen > 0) {
            cout << string(margen, ' ');
        }
        cout << texto;
        if (saltoLinea) {
            cout << "\n";
        }
    }

    void centrarVerticalmente(int lineasContenido) {
        int altoConsola = obtenerAltoConsola();
        int lineasArriba = (altoConsola - lineasContenido) / 3;
        for (int i = 0; i < lineasArriba; ++i) {
            cout << "\n";
        }
    }

    void limpiarEntrada() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void copiarCadenaSegura(char* destino, const char* origen, size_t tamDestino) {
        if (tamDestino == 0) return;
        strncpy(destino, origen, tamDestino - 1);
        destino[tamDestino - 1] = '\0';
    }
}

void configurarInterfazConsola() {
    SetConsoleOutputCP(CP_UTF8);
    establecerColor(COLOR_NORMAL);
}

void limpiarPantallaInterfaz() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausarConsolaInterfaz(int anchoReferencia) {
    establecerColor(COLOR_NORMAL);
    cout << "\n";
    imprimirCentrado("Presione Enter para continuar...", anchoReferencia, false);
    cout << " ";
    cin.get();
}

void mostrarMenuPrincipal() {
    limpiarPantallaInterfaz();
    centrarVerticalmente(17);

    const int ANCHO_CAJA = 52;

    establecerColor(COLOR_TITULO);
    imprimirCentrado("╔══════════════════════════════════════════════════╗", ANCHO_CAJA);
    imprimirCentrado("║            SISTEMA DE MONITOREO USB              ║", ANCHO_CAJA);
    imprimirCentrado("╠══════════════════════════════════════════════════╣", ANCHO_CAJA);

    establecerColor(COLOR_SECCION);
    imprimirCentrado("║ [DETECCION]                                      ║", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
    imprimirCentrado("║   1. Detectar unidades extraibles conectadas     ║", ANCHO_CAJA);

    establecerColor(COLOR_SECCION);
    imprimirCentrado("║ [GESTION DE DISPOSITIVOS]                        ║", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
    imprimirCentrado("║   2. Registrar un dispositivo                    ║", ANCHO_CAJA);
    imprimirCentrado("║   3. Consultar dispositivos registrados          ║", ANCHO_CAJA);
    imprimirCentrado("║   4. Buscar dispositivo por identificador          ║", ANCHO_CAJA);
    imprimirCentrado("║   5. Actualizar informacion de un dispositivo    ║", ANCHO_CAJA);
    imprimirCentrado("║   6. Eliminar un dispositivo                     ║", ANCHO_CAJA);

    establecerColor(COLOR_SECCION);
    imprimirCentrado("║ [HISTORIAL Y REPORTES]                           ║", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
    imprimirCentrado("║   7. Consultar historial de conexiones           ║", ANCHO_CAJA);
    imprimirCentrado("║   8. Generar un reporte                          ║", ANCHO_CAJA);

    establecerColor(COLOR_TITULO);
    imprimirCentrado("╠══════════════════════════════════════════════════╣", ANCHO_CAJA);
    establecerColor(COLOR_AVISO);
    imprimirCentrado("║   9. Salir                                       ║", ANCHO_CAJA);
    establecerColor(COLOR_TITULO);
    imprimirCentrado("╚══════════════════════════════════════════════════╝", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
}

int leerOpcionSegura(int min, int max) {
    int opcion;
    const string prompt = "Seleccione una opcion (" + to_string(min) + "-" + to_string(max) + "): ";
    int margen = calcularMargen((int)prompt.size());

    while (true) {
        establecerColor(COLOR_TITULO);
        cout << string(margen, ' ') << prompt;
        establecerColor(COLOR_NORMAL);

        if (cin >> opcion && opcion >= min && opcion <= max) {
            limpiarEntrada();
            return opcion;
        }

        limpiarEntrada();
        establecerColor(COLOR_ERROR);
        imprimirCentrado("[ERROR] Entrada no valida. Intente nuevamente.", 47);
        cout << "\n";
        establecerColor(COLOR_NORMAL);
    }
}

Dispositivo formularioRegistrarDispositivo(const char idAsignado[20]) {
    limpiarPantallaInterfaz();
    centrarVerticalmente(12);

    Dispositivo d;
    memset(&d, 0, sizeof(Dispositivo));
    copiarCadenaSegura(d.id, idAsignado, sizeof(d.id));
    copiarCadenaSegura(d.estado, "Conectado", sizeof(d.estado));
    d.conexiones = 0;

    establecerColor(COLOR_TITULO);
    imprimirCentrado("=== REGISTRAR DISPOSITIVO ===", 29);
    establecerColor(COLOR_SECCION);
    imprimirCentrado("ID asignado: " + string(d.id) + " | Estado: [" + string(d.estado) + "]", 42);
    cout << "\n";
    establecerColor(COLOR_NORMAL);

    cout << "Nombre descriptivo : ";
    cin.getline(d.nombre, sizeof(d.nombre));

    cout << "Tipo (USB, Mouse, Teclado, Otro): ";
    cin.getline(d.tipo, sizeof(d.tipo));

    cout << "Fabricante         : ";
    cin.getline(d.fabricante, sizeof(d.fabricante));

    cout << "Modelo             : ";
    cin.getline(d.modelo, sizeof(d.modelo));

    cout << "Fecha (YYYY-MM-DD HH:MM): ";
    cin.getline(d.fechaRegistro, sizeof(d.fechaRegistro));

    establecerColor(COLOR_EXITO);
    cout << "\n[OK] Datos capturados correctamente.\n";
    establecerColor(COLOR_NORMAL);

    return d;
}

void formularioEditarDispositivo(Dispositivo& d) {
    limpiarPantallaInterfaz();
    centrarVerticalmente(13);

    char buffer[60];

    establecerColor(COLOR_TITULO);
    imprimirCentrado("=== ACTUALIZAR DISPOSITIVO ===", 30);
    establecerColor(COLOR_SECCION);
    imprimirCentrado("ID: " + string(d.id) + " (Deje en blanco para conservar)", 44);
    cout << "\n";
    establecerColor(COLOR_NORMAL);

    cout << "Nombre [" << d.nombre << "] : ";
    cin.getline(buffer, sizeof(buffer));
    if (buffer[0] != '\0') copiarCadenaSegura(d.nombre, buffer, sizeof(d.nombre));

    cout << "Tipo [" << d.tipo << "] : ";
    cin.getline(buffer, sizeof(buffer));
    if (buffer[0] != '\0') copiarCadenaSegura(d.tipo, buffer, sizeof(d.tipo));

    cout << "Fabricante [" << d.fabricante << "] : ";
    cin.getline(buffer, sizeof(buffer));
    if (buffer[0] != '\0') copiarCadenaSegura(d.fabricante, buffer, sizeof(d.fabricante));

    cout << "Modelo [" << d.modelo << "] : ";
    cin.getline(buffer, sizeof(buffer));
    if (buffer[0] != '\0') copiarCadenaSegura(d.modelo, buffer, sizeof(d.modelo));

    cout << "Fecha [" << d.fechaRegistro << "] : ";
    cin.getline(buffer, sizeof(buffer));
    if (buffer[0] != '\0') copiarCadenaSegura(d.fechaRegistro, buffer, sizeof(d.fechaRegistro));

    cout << "Estado [" << d.estado << "] : ";
    cin.getline(buffer, sizeof(buffer));
    if (buffer[0] != '\0') copiarCadenaSegura(d.estado, buffer, sizeof(d.estado));

    establecerColor(COLOR_EXITO);
    cout << "\n[OK] Cambios aplicados.\n";
    establecerColor(COLOR_NORMAL);
}

void mostrarReporteEstadistico(Dispositivo lista[], int total) {
    int conectados = 0;
    int desconectados = 0;
    int usb = 0, mouse = 0, teclado = 0, otro = 0;

    for (int i = 0; i < total; ++i) {
        if (strcmp(lista[i].estado, "Conectado") == 0 || strcmp(lista[i].estado, "conectado") == 0) {
            ++conectados;
        } else {
            ++desconectados;
        }

        if (strcmp(lista[i].tipo, "USB") == 0 || strcmp(lista[i].tipo, "usb") == 0) {
            ++usb;
        } else if (strcmp(lista[i].tipo, "Mouse") == 0 || strcmp(lista[i].tipo, "mouse") == 0) {
            ++mouse;
        } else if (strcmp(lista[i].tipo, "Teclado") == 0 || strcmp(lista[i].tipo, "teclado") == 0) {
            ++teclado;
        } else {
            ++otro;
        }
    }

    limpiarPantallaInterfaz();
    centrarVerticalmente(14);
    const int ANCHO_CAJA = 52;

    establecerColor(COLOR_TITULO);
    imprimirCentrado("╔══════════════════════════════════════════════════╗", ANCHO_CAJA);
    imprimirCentrado("║          OPCION 8: REPORTE ESTADISTICO           ║", ANCHO_CAJA);
    imprimirCentrado("╠══════════════════════════════════════════════════╣", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
    imprimirCentrado("║  Total registrados   : " + to_string(total) + string(25 - (int)to_string(total).size(), ' ') + "║", ANCHO_CAJA);
    establecerColor(COLOR_EXITO);
    imprimirCentrado("║  Conectados          : " + to_string(conectados) + string(25 - (int)to_string(conectados).size(), ' ') + "║", ANCHO_CAJA);
    establecerColor(COLOR_AVISO);
    imprimirCentrado("║  Desconectados       : " + to_string(desconectados) + string(25 - (int)to_string(desconectados).size(), ' ') + "║", ANCHO_CAJA);
    establecerColor(COLOR_SECCION);
    imprimirCentrado("╠══════════════════════════════════════════════════╣", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
    imprimirCentrado("║  USB: " + to_string(usb) + " | Mouse: " + to_string(mouse) + " | Teclados: " + to_string(teclado) + " | Otros: " + to_string(otro) + string(5, ' ') + "║", ANCHO_CAJA);
    establecerColor(COLOR_TITULO);
    imprimirCentrado("╚══════════════════════════════════════════════════╝", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
}
