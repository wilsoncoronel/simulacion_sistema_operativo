// simulador_sistema_info.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
// ============================================================
// PROGRAMA 1: Simulador de Información del Sistema Operativo
// Concepto: Un SO recopila información sobre el sistema
// Compilar: g++ -o sysinfo sysinfo.cpp
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
using namespace std;

// ────────────────────────────────────────────────────────────
// ESTRUCTURA: Representa la información de un 'proceso'
// En un SO real, cada proceso tiene su propia tabla de info
// ────────────────────────────────────────────────────────────

struct ProcesoInfo {
    int pid;        // Process ID: número único de cada proceso
    string nombre;  // Nombre del programa
    int memoria_kb; // Cuánta memoria RAM usa (en kilobytes)
    double cpu_pct; // Porcentaje de CPU que consume
    string estado;  // RUNNING, SLEEPING, ZOMBIE, etc.
};

// ────────────────────────────────────────────────────────────
// CLASE: SimuladorSO - Simula las funciones básicas de un SO
// ────────────────────────────────────────────────────────────

class SimuladorSO {
    private:
        vector<ProcesoInfo> tabla_procesos; // Lista de todos los procesos
		int memoria_total_kb;              // RAM total del sistema
        int siguiente_pid;                  // Contador para asignar PIDs
    public:
        // Constructor: inicializa el sistema
        SimuladorSO(int ram_kb) {
            memoria_total_kb = ram_kb; // Guardamos la RAM total
			siguiente_pid = 1000;       // Los PID empiezan en 1000 (convención)
			cout << "[SO] Sistema incializado con " << ram_kb << "KB de RAM" << endl;
        }
        
        // ────────────────────────────────────────────────────────
        // MÉTODO: crearProceso() - Simula la syscall fork()/exec()
        // En un SO real, esto crea una entrada en la tabla de procesos
        // ────────────────────────────────────────────────────────
        
        int crearProceso(string nombre, int memoria_kb, double cpu_pct) {
            // Verificamos si hay suficiente memoria libre
            int memoria_usada = memoriaUsada();
            if (memoria_usada + memoria_kb > memoria_total_kb) {
                cout << "[Error] No hay sufuciente memoria libre! "
                    << (memoria_total_kb - memoria_kb) << "KB" << endl;
                return -1; // Retornamos -1 para indicar error (como en Unix)
            }

            // Creamos la estructura con la info del nuevo proceso

            ProcesoInfo nuevo_proceso;
            nuevo_proceso.pid = siguiente_pid++; //asignamos PID unico
            nuevo_proceso.nombre = nombre;
            nuevo_proceso.memoria_kb = memoria_kb;
            nuevo_proceso.cpu_pct = cpu_pct;
            nuevo_proceso.estado = "RUNNING"; //Inicia corriendo

            tabla_procesos.push_back(nuevo_proceso); // lo agregamos a la tabla
            cout << "[SO] Proceso creado: PID=" << nuevo_proceso.pid
                << " Nombre ==" << nombre << endl;
            return nuevo_proceso.pid; //Retornamos el PID asignado
        }

        // ────────────────────────────────────────────────────────
        // MÉTODO: terminarProceso() - Simula la syscall exit()
        // Libera los recursos del proceso
        // ────────────────────────────────────────────────────────
        bool terminarProceso(int pid) {
            // Buscamos el proceso en la tabla (iteramos el vector)
            for (int i = 0; i < tabla_procesos.size(); i++) {
                if (tabla_procesos[i].pid == pid) {
                    cout << "[SO] Terminando proceso PID==" << pid
						<< "(" << tabla_procesos[i].nombre << ")" << endl;
                    tabla_procesos.erase(tabla_procesos.begin() + 1); //Eliminamos
                    return true; //Exito
                }
            }
			cout << "[Error] Proceso con PID=" << pid << " no encontrado" << endl;
            return false;// El proceso no existe
        }


        // Calcula la memoria total usada por todos los procesos
        int memoriaUsada() {
            int total = 0;
            for (auto& proc : tabla_procesos) {// auto& evita copiar la estructura
				total += proc.memoria_kb;
            }
            return total;
        }
        // ────────────────────────────────────────────────────────
        // MÉTODO: mostrarEstado() - Como el comando 'top' o 'ps' de Linux
        // Muestra una tabla con todos los procesos activos
        // ────────────────────────────────────────────────────────
        
        void mostrarEstado() {
            cout << "\n====================================================" << endl;
            cout << "       TABLA DE PROCESOS DEL SISTEMA" << endl;
            cout << "====================================================" << endl;
            // Cabecera de la tabla (setw = set width, para alinear columnas)
            cout << left << setw(6) << "PID"
                 << left << setw(15) << "NOMBRE"
				 << right << setw(10) << "MEM(KB)"
                 << right << setw(8) << "CPU%"
				 << left << setw(12) << " ESTADO" << endl;
			cout << "----------------------------------------------------" << endl;

            // Imprimimos cada proceso
            for (auto& proc : tabla_procesos) {
                cout << left << setw(6) << proc.pid
                    << left << setw(15) << proc.nombre
                    << right << setw(10) << proc.memoria_kb
                    << right << setw(7) << fixed << setprecision(1) << proc.cpu_pct << "%"
                    << left << setw(12) << (" " + proc.estado) << endl;
            }
            
            // Estadísticas de memoria
			int usada = memoriaUsada();
            int libre = memoria_total_kb - usada;
            double pct_uso = (double)usada / memoria_total_kb * 100.0;
            cout << "Memoria Total: " << memoria_total_kb << " KB" << endl;
            cout << "Memoria Usada: " << usada << " KB ("
				 << fixed << setprecision(1) << pct_uso << "&)" << endl;
			cout << "Memoria Libre: " << libre << " KB" << endl;
			cout << "Procesos activos: " << tabla_procesos.size() << endl;
			cout << "====================================================\n" << endl;

        }
};
// ────────────────────────────────────────────────────────────
// FUNCIÓN PRINCIPAL - Punto de entrada del programa
// ────────────────────────────────────────────────────────────

int main()
{
	cout << "============================================================" << endl;
	cout << "   MINI SIMULADOR DE SISTEMA OPERATIVO   " << endl;
	cout << "============================================================\n" << endl;

    //  Creamos el SO con 4096 KB (4 MB) de RAM simulada
    SimuladorSO mi_so(4096);

    // Simulamos que el SO crea sus propos procesos al inciar
    mi_so.crearProceso("kernel", 512, 5.0);  // EL kernel del SO
    mi_so.crearProceso("systemd", 128, 0.5); // Sistema del inicio
    mi_so.crearProceso("bash", 64, 0.1);// la terminal

    mi_so.mostrarEstado(); //Mostramos el estado inicial

    //El usuario abre programas
	cout << ">>> El usuario abre un navegador y un editor de texto" << endl;
    int pid_nav = mi_so.crearProceso("firefox", 800, 15.3);
    int pid_edit = mi_so.crearProceso("vscode", 600, 8.7);
    mi_so.crearProceso("spotity", 300, 3.2);
    mi_so.mostrarEstado(); //mostramos con los nuevos procesos

    // El usaurio cierra el navegador
	cout << ">>> EL usuario cierra Firefox" << endl;
    mi_so.terminarProceso(pid_nav);
    mi_so.mostrarEstado(); //Estado final
    return 0; //El proceso main termina con codigo 0 (éxito)

}

// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
