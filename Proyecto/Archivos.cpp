/* ==================================================================================================
							           	Apartado de Archivos
							    Responbale: Emmanuel Aguilar Leon
							    
	Sinopsis: Codigo ligado a la creacion, lectura y consulta del hitorial de registro de memorias USB´S
			  conectadas al equipo en cuestion.

===================================================================================================== */

#include <iostream> 
#include <fstream>			// Relacionada al manejo de archivos.txt
#include <ctime>			// Lo utilizare para registar la hora y fecha del registro

using namespace std;

class Archivos{
	public:
		
	void RegistroEventos();	
	int ContadorConexiones();
	
};

void Archivos::RegistroEventos(){
	
	ofstream archivo("../Datos/historial.txt", ios::app);			// Ruta donde se guardara el archivo del historial
	
	if(archivo.is_open()){
		
		cout << mensaje << endl;									// El mensaje esta en proceso aun 
		
		archivo.close();
	}
	else {
		cout << "Error al abrir el archivo :C";
	}
	
}
