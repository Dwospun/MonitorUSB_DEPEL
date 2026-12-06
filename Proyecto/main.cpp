#include <iostream>
#include "Dispositivo.h"
// Conforme tus compañeros suban sus módulos, irás descomentando estas líneas:
// #include "Interfaz.h"
// #include "Eventos.h"
// #include "Archivos.h"

using namespace std;

int main() {
    cout << "=========================================================" << endl;
    cout << "   SISTEMA DE MONITOREO Y ADMINISTRACION DE DISPOSITIVOS" << endl;
    cout << "=========================================================" << endl;

    // 1. Inicializar datos (Cargar catalogo desde Datos/dispositivos.dat)
    cout << "[INFO] Inicializando sistema y cargando registros..." << endl;

    // 2. Enlazar menu principal de 9 opciones (Modulo Interfaz - Paloma)
    // mostrarMenuPrincipal();

    // 3. Cierre ordenado del sistema
    cout << "[INFO] Guardando estado y cerrando sistema de forma segura..." << endl;
    return 0;
}
