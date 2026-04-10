#include <iostream>
#include <vector>
#include <string>
#include <cctype> 
using namespace std;

struct Cuenta {
    string nombre;
    double saldo;
};

bool validarNombre(string nombre) {
    if (nombre.empty()) return false;

    for (char c : nombre) {
        if (!isalpha(c)) { 
            return false;
        }
    }
    return true;
}

bool validarSaldo(double saldo) {
    return saldo >= 0;
}

bool leerNumero(double &numero) {
    cin >> numero;
    if (cin.fail()) {
        cin.clear(); 
        cin.ignore(1000, '\n'); 
        return false;
    }
    return true;
}

void crearCuenta(vector<Cuenta>& cuentas) {
    Cuenta nueva;
    cout << "Ingrese nombre de la cuenta (solo letras): ";
    cin >> nueva.nombre;

    if (!validarNombre(nueva.nombre)) {
        cout << " Nombre invalido (solo letras)\n";
        return;
    }

    cout << "Ingrese saldo inicial: ";
    if (!leerNumero(nueva.saldo) || !validarSaldo(nueva.saldo)) {
        cout << " Saldo invalido\n";
        return;
    }

    cuentas.push_back(nueva);
    cout << " Cuenta creada\n";
}

void mostrarCuentas(vector<Cuenta>& cuentas) {
    if (cuentas.empty()) {
        cout << "️ No hay cuentas\n";
        return;
    }

    for (int i = 0; i < cuentas.size(); i++) {
        cout << i << ". " << cuentas[i].nombre 
             << " - Saldo: " << cuentas[i].saldo << endl;
    }
}

void actualizarCuenta(vector<Cuenta>& cuentas) {
    int index;
    mostrarCuentas(cuentas);

    cout << "Seleccione índice a actualizar: ";
    cin >> index;

    if (cin.fail() || index < 0 || index >= cuentas.size()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << " Índice invalido\n";
        return;
    }

    cout << "Nuevo saldo: ";
    double nuevoSaldo;

    if (!leerNumero(nuevoSaldo) || !validarSaldo(nuevoSaldo)) {
        cout << " Saldo invalido\n";
        return;
    }

    cuentas[index].saldo = nuevoSaldo;
    cout << " Cuenta actualizada\n";
}

void eliminarCuenta(vector<Cuenta>& cuentas) {
    int index;
    mostrarCuentas(cuentas);

    cout << "Seleccione índice a eliminar: ";
    cin >> index;

    if (cin.fail() || index < 0 || index >= cuentas.size()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << " Índice invalido\n";
        return;
    }

    cuentas.erase(cuentas.begin() + index);
    cout << "️ Cuenta eliminada\n";
}

int main() {
    vector<Cuenta> cuentas;
    int opcion;

    do {
        cout << "\n--- SISTEMA CONTABLE ---\n";
        cout << "1. Crear cuenta\n";
        cout << "2. Mostrar cuentas\n";
        cout << "3. Actualizar cuenta\n";
        cout << "4. Eliminar cuenta\n";
        cout << "5. Salir\n";
        cout << "Seleccione: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = 0;
        }

        switch (opcion) {
            case 1: crearCuenta(cuentas); break;
            case 2: mostrarCuentas(cuentas); break;
            case 3: actualizarCuenta(cuentas); break;
            case 4: eliminarCuenta(cuentas); break;
            case 5: cout << "Saliendo...\n"; break;
            default: cout << " Opcion invalida\n";
        }

    } while (opcion != 5);

    return 0;
}