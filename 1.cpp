
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

class Postulante {
private:
    string codigo;
    string nombres;
    int puntajes[4];
    int total;

public:
    Postulante() {
        total = 0;
    }

    void registrar() {
        cout << "\nCodigo: ";
        getline(cin, codigo);

        cout << "Nombres y apellidos: ";
        getline(cin, nombres);

        total = 0;

        for (int i = 0; i < 4; i++) {
            do {
                cout << "Puntaje del componente "
                     << i + 1 << " (1-25): ";

                cin >> puntajes[i];

                if (puntajes[i] < 1 || puntajes[i] > 25) {
                    cout << "Puntaje invalido. Intente nuevamente.\n";
                }

            } while (puntajes[i] < 1 || puntajes[i] > 25);

            total += puntajes[i];
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void guardar(ofstream &archivo) {
        archivo << codigo << ";"
                << nombres << ";";

        for (int i = 0; i < 4; i++) {
            archivo << puntajes[i] << ";";
        }

        archivo << total << endl;
    }

    bool cargar(string linea) {
        stringstream ss(linea);
        string dato;

        if (!getline(ss, codigo, ';')) return false;
        if (!getline(ss, nombres, ';')) return false;

        total = 0;

        for (int i = 0; i < 4; i++) {
            if (!getline(ss, dato, ';')) return false;
            puntajes[i] = stoi(dato);
        }

        if (!getline(ss, dato, ';')) return false;

        total = stoi(dato);

        return true;
    }

    void mostrar() {
        cout << "\nCodigo: " << codigo;
        cout << "\nNombres: " << nombres;

        for (int i = 0; i < 4; i++) {
            cout << "\nComponente " << i + 1
                 << ": " << puntajes[i];
        }

        cout << "\nPuntaje total: " << total << endl;
    }

    int obtenerTotal() {
        return total;
    }
};

int main() {
    int n;

    cout << "Cantidad de postulantes: ";
    cin >> n;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ofstream archivo("postulantes.txt");

    if (!archivo) {
        cout << "Error al crear el archivo.";
        return 1;
    }

    Postulante p;

    for (int i = 0; i < n; i++) {
        cout << "\n===== POSTULANTE " << i + 1 << " =====\n";

        p.registrar();
        p.guardar(archivo);
    }

    archivo.close();

    cout << "\nDatos guardados correctamente.\n";

    ifstream lectura("postulantes.txt");

    if (!lectura) {
        cout << "Error al abrir el archivo.";
        return 1;
    }

    Postulante actual;
    Postulante mayor;

    string linea;
    int maximo = -1;

    while (getline(lectura, linea)) {
        if (actual.cargar(linea)) {
            if (actual.obtenerTotal() > maximo) {
                maximo = actual.obtenerTotal();
                mayor = actual;
            }
        }
    }

    lectura.close();

    cout << "\n===== POSTULANTE CON MAYOR PUNTAJE =====\n";

    if (maximo != -1) {
        mayor.mostrar();
    } else {
        cout << "No hay postulantes registrados.\n";
    }

    return 0;
}

