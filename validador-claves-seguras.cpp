#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <algorithm>

using namespace std;

bool esClaveSegura(const string& clave) {
    if (clave.length() < 8) return false;
    bool tieneMayuscula = false, tieneMinuscula = false, tieneNumero = false;
    string claveMinuscula = clave;
    transform(claveMinuscula.begin(), claveMinuscula.end(), claveMinuscula.begin(), ::tolower);
    if (claveMinuscula.find("uptm") != string::npos) return false;
    for (size_t i = 0; i < clave.length(); ++i) {
        if (isupper(clave[i])) tieneMayuscula = true;
        if (islower(clave[i])) tieneMinuscula = true;
        if (isdigit(clave[i])) tieneNumero = true;
    }
    return tieneMayuscula && tieneMinuscula && tieneNumero;
}

void mostrarMenu() {
    cout << "Menu de opciones:\n";
    cout << "1. Opcion 1\n";
    cout << "2. Opcion 2\n";
    cout << "3. Salir\n";
}

int main() {
    string clave;
    int intentosCrear = 0;
    bool claveCreada = false;

    while (intentosCrear < 3 && !claveCreada) {
        cout << "Cree su clave de acceso: ";
        cin >> clave;

        if (esClaveSegura(clave)) {
            claveCreada = true;
        } else {
            cout << "Clave no segura o no permitida. Intentos restantes: " << 2 - intentosCrear << endl;
            intentosCrear++;
        }
    }

    if (!claveCreada) {
        cout << "Se han agotado los intentos para crear la clave. Programa terminado.\n";
        return 0;
    }

    string claveIngresada;
    int intentosIngresar = 0;
    bool accesoPermitido = false;

    while (intentosIngresar < 3 && !accesoPermitido) {
        cout << "Ingrese su clave de acceso: ";
        cin >> claveIngresada;

        if (claveIngresada == clave) {
            accesoPermitido = true;
        } else {
            cout << "Clave incorrecta. Intentos restantes: " << 2 - intentosIngresar << endl;
            intentosIngresar++;
        }
    }

    if (accesoPermitido) {
        cout << "Clave aceptada. Bienvenido al menu de opciones.\n";
        mostrarMenu();

        int opcion;
        cin >> opcion;

        while (opcion != 3) {
            switch (opcion) {
                case 1:
                    cout << "Has seleccionado la Opcion 1.\n";
                    break;
                case 2:
                    cout << "Has seleccionado la Opcion 2.\n";
                    break;
                default:
                    cout << "Opcion no valida. Intente nuevamente.\n";
            }
            mostrarMenu();
            cin >> opcion;
        }

        cout << "Gracias por usar el programa. Adios.\n";
    } else {
        cout << "Se ha agotado el numero de intentos para ingresar. Acceso denegado.\n";
    }

    return 0;
}

