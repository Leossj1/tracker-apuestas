#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <cstdio>

using namespace std;

const string NOMBRE_ARCHIVO = "apuestas.txt";

struct Apuesta {
    int id;
    string evento;
    double monto;
    double cuota;
    bool ganada; // true si ganaste, false si perdiste
};

void limpiarEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool leerDoublePositivo(const string& mensaje, double& valor) {
    cout << mensaje;
    cin >> valor;

    if (cin.fail() || valor <= 0.0) {
        limpiarEntrada();
        return false;
    }

    limpiarEntrada();
    return true;
}

bool leerResultadoApuesta(bool& ganada) {
    int opcion = 0;

    cout << "Resultado (1 = Ganada, 0 = Perdida): ";
    cin >> opcion;

    if (cin.fail() || (opcion != 0 && opcion != 1)) {
        limpiarEntrada();
        return false;
    }

    limpiarEntrada();
    ganada = (opcion == 1);
    return true;
}

int obtenerSiguienteId(const vector<Apuesta>& apuestas) {
    int maxId = 0;

    for (const Apuesta& apuesta : apuestas) {
        if (apuesta.id > maxId) {
            maxId = apuesta.id;
        }
    }

    return maxId + 1;
}

bool guardarApuestasEnArchivo(const vector<Apuesta>& apuestas) {
    ofstream archivo(NOMBRE_ARCHIVO, ios::trunc);

    if (!archivo.is_open()) {
        return false;
    }

    for (const Apuesta& apuesta : apuestas) {
        archivo << apuesta.id << '|'
                << apuesta.evento << '|'
                << fixed << setprecision(2) << apuesta.monto << '|'
                << fixed << setprecision(2) << apuesta.cuota << '|'
                << (apuesta.ganada ? 1 : 0) << '\n';
    }

    return true;
}

vector<Apuesta> cargarApuestasDesdeArchivo() {
    vector<Apuesta> apuestas;
    ifstream archivo(NOMBRE_ARCHIVO);

    if (!archivo.is_open()) {
        return apuestas;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) {
            continue;
        }

        stringstream ss(linea);
        string idStr, evento, montoStr, cuotaStr, ganadaStr;

        if (!getline(ss, idStr, '|')) {
            continue;
        }
        if (!getline(ss, evento, '|')) {
            continue;
        }
        if (!getline(ss, montoStr, '|')) {
            continue;
        }
        if (!getline(ss, cuotaStr, '|')) {
            continue;
        }
        if (!getline(ss, ganadaStr, '|')) {
            continue;
        }

        Apuesta apuesta;

        try {
            apuesta.id = stoi(idStr);
            apuesta.evento = evento;
            apuesta.monto = stod(montoStr);
            apuesta.cuota = stod(cuotaStr);
            apuesta.ganada = (stoi(ganadaStr) == 1);
        } catch (...) {
            continue;
        }

        apuestas.push_back(apuesta);
    }

    return apuestas;
}

void mostrarEncabezado() {
    cout << "\nSistema de Tracker de Apuestas v1.0\n";
    cout << "-----------------------------------\n";
}

void mostrarMenu() {
    cout << "\nMenu principal\n";
    cout << "1. Cargar apuesta\n";
    cout << "2. Mostrar historial\n";
    cout << "3. Calcular balance total\n";
    cout << "4. Borrar historial\n";
    cout << "5. Salir\n";
    cout << "Selecciona una opcion: ";
}

void cargarApuesta(vector<Apuesta>& apuestas) {
    Apuesta nuevaApuesta;
    nuevaApuesta.id = obtenerSiguienteId(apuestas);

    cout << "\n--- Nueva Apuesta ---\n";
    cout << "Evento: ";
    getline(cin, nuevaApuesta.evento);

    if (nuevaApuesta.evento.empty()) {
        cout << "Error: el evento no puede estar vacio.\n";
        return;
    }

    if (!leerDoublePositivo("Monto apostado: ", nuevaApuesta.monto)) {
        cout << "Error: monto invalido.\n";
        return;
    }

    if (!leerDoublePositivo("Cuota: ", nuevaApuesta.cuota)) {
        cout << "Error: cuota invalida.\n";
        return;
    }

    if (!leerResultadoApuesta(nuevaApuesta.ganada)) {
        cout << "Error: resultado invalido.\n";
        return;
    }

    apuestas.push_back(nuevaApuesta);

    if (!guardarApuestasEnArchivo(apuestas)) {
        cout << "Error al guardar en archivo.\n";
        return;
    }

    cout << "Apuesta cargada con exito. ID asignado: " << nuevaApuesta.id << "\n";
}

void mostrarHistorial(const vector<Apuesta>& apuestas) {
    cout << "\n--- Historial de Apuestas ---\n";

    if (apuestas.empty()) {
        cout << "No hay apuestas registradas.\n";
        return;
    }

    cout << left
         << setw(6) << "ID"
         << setw(30) << "Evento"
         << right
         << setw(12) << "Monto"
         << setw(10) << "Cuota"
         << setw(12) << "Resultado"
         << '\n';

    cout << string(70, '-') << '\n';

    for (const Apuesta& apuesta : apuestas) {
        cout << left << setw(6) << apuesta.id
             << setw(30) << apuesta.evento
             << right << fixed << setprecision(2)
             << setw(12) << apuesta.monto
             << setw(10) << apuesta.cuota
             << setw(12) << (apuesta.ganada ? "Ganada" : "Perdida")
             << '\n';
    }
}

double calcularBalanceTotal(const vector<Apuesta>& apuestas) {
    double balance = 0.0;

    for (const Apuesta& apuesta : apuestas) {
        if (apuesta.ganada) {
            // Profit neto: retorno total menos monto apostado.
            balance += (apuesta.monto * apuesta.cuota) - apuesta.monto;
        } else {
            balance -= apuesta.monto;
        }
    }

    return balance;
}

void mostrarBalance(const vector<Apuesta>& apuestas) {
    double balance = calcularBalanceTotal(apuestas);

    cout << "\n--- Balance Total ---\n";
    cout << fixed << setprecision(2);
    cout << "P/L acumulado: " << balance << "\n";

    if (balance > 0) {
        cout << "Estado: Profit\n";
    } else if (balance < 0) {
        cout << "Estado: Loss\n";
    } else {
        cout << "Estado: Break-even\n";
    }
}

void borrarHistorial(vector<Apuesta>& apuestas) {
    cout << "\nSeguro que deseas borrar todo el historial? (s/n): ";
    string confirmacion;
    getline(cin, confirmacion);

    if (confirmacion != "s" && confirmacion != "S") {
        cout << "Operacion cancelada.\n";
        return;
    }

    apuestas.clear();

    if (!guardarApuestasEnArchivo(apuestas)) {
        cout << "Error al limpiar el archivo de historial.\n";
        return;
    }

    cout << "Historial borrado con exito.\n";
}

int main() {
    vector<Apuesta> apuestas = cargarApuestasDesdeArchivo();
    int opcion = 0;

    mostrarEncabezado();

    do {
        mostrarMenu();
        cin >> opcion;

        if (cin.fail()) {
            limpiarEntrada();
            cout << "Opcion invalida. Ingresa un numero del 1 al 5.\n";
            continue;
        }

        limpiarEntrada();

        switch (opcion) {
            case 1:
                cargarApuesta(apuestas);
                break;
            case 2:
                mostrarHistorial(apuestas);
                break;
            case 3:
                mostrarBalance(apuestas);
                break;
            case 4:
                borrarHistorial(apuestas);
                break;
            case 5:
                cout << "Saliendo del tracker. Hasta luego.\n";
                break;
            default:
                cout << "Opcion invalida. Ingresa un numero del 1 al 5.\n";
                break;
        }
    } while (opcion != 5);

    return 0;
}