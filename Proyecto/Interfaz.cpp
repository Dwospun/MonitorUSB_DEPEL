#include "Interfaz.h"
#include <iostream>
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

Dispositivo formularioRegistrarDispositivo(int idSugerido) {
    limpiarPantallaInterfaz();
    centrarVerticalmente(12);

    Dispositivo d;
    d.id = idSugerido;
    d.conexiones = 0;
    d.estado = "Conectado";

    establecerColor(COLOR_TITULO);
    imprimirCentrado("=== REGISTRAR DISPOSITIVO ===", 29);
    establecerColor(COLOR_SECCION);
    imprimirCentrado("ID asignado: " + to_string(d.id) + " | Estado: [" + d.estado + "]", 38);
    cout << "\n";
    establecerColor(COLOR_NORMAL);

    cout << "Nombre descriptivo : ";
    getline(cin, d.nombre);

    cout << "Tipo (USB, disco, mouse, teclado u otro): ";
    getline(cin, d.tipo);

    cout << "Fabricante         : ";
    getline(cin, d.fabricante);

    cout << "Modelo             : ";
    getline(cin, d.modelo);

    cout << "Fecha (DD/MM/AAAA) : ";
    getline(cin, d.fechaRegistro);

    establecerColor(COLOR_EXITO);
    cout << "\n[OK] Datos capturados correctamente.\n";
    establecerColor(COLOR_NORMAL);

    return d;
}

void formularioEditarDispositivo(Dispositivo& d) {
    limpiarPantallaInterfaz();
    centrarVerticalmente(13);

    string entrada;

    establecerColor(COLOR_TITULO);
    imprimirCentrado("=== ACTUALIZAR DISPOSITIVO ===", 30);
    establecerColor(COLOR_SECCION);
    imprimirCentrado("ID: " + to_string(d.id) + " (Deje en blanco para conservar)", 42);
    cout << "\n";
    establecerColor(COLOR_NORMAL);

    cout << "Nombre [" << d.nombre << "] : ";
    getline(cin, entrada);
    if (!entrada.empty()) d.nombre = entrada;

    cout << "Tipo [" << d.tipo << "] : ";
    getline(cin, entrada);
    if (!entrada.empty()) d.tipo = entrada;

    cout << "Fabricante [" << d.fabricante << "] : ";
    getline(cin, entrada);
    if (!entrada.empty()) d.fabricante = entrada;

    cout << "Modelo [" << d.modelo << "] : ";
    getline(cin, entrada);
    if (!entrada.empty()) d.modelo = entrada;

    cout << "Fecha [" << d.fechaRegistro << "] : ";
    getline(cin, entrada);
    if (!entrada.empty()) d.fechaRegistro = entrada;

    cout << "Estado [" << d.estado << "] : ";
    getline(cin, entrada);
    if (!entrada.empty()) d.estado = entrada;

    establecerColor(COLOR_EXITO);
    cout << "\n[OK] Cambios aplicados.\n";
    establecerColor(COLOR_NORMAL);
}

void mostrarReporteEstadistico(Dispositivo lista[], int total) {
    int conectados = 0;
    int desconectados = 0;
    int usb = 0, disco = 0, mouse = 0, teclado = 0, otro = 0;

    for (int i = 0; i < total; ++i) {
        if (lista[i].estado == "Conectado" || lista[i].estado == "conectado") {
            ++conectados;
        } else {
            ++desconectados;
        }

        if (lista[i].tipo == "USB" || lista[i].tipo == "Memoria USB") {
            ++usb;
        } else if (lista[i].tipo == "Disco" || lista[i].tipo == "disco externo") {
            ++disco;
        } else if (lista[i].tipo == "Mouse" || lista[i].tipo == "mouse") {
            ++mouse;
        } else if (lista[i].tipo == "Teclado" || lista[i].tipo == "teclado") {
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
    imprimirCentrado("║  USB/Memoria: " + to_string(usb) + " | Discos: " + to_string(disco) + " | Mouse: " + to_string(mouse) + string(12, ' ') + "║", ANCHO_CAJA);
    imprimirCentrado("║  Teclados: " + to_string(teclado) + " | Otros: " + to_string(otro) + string(26, ' ') + "║", ANCHO_CAJA);
    establecerColor(COLOR_TITULO);
    imprimirCentrado("╚══════════════════════════════════════════════════╝", ANCHO_CAJA);
    establecerColor(COLOR_NORMAL);
}
