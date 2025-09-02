#include <iostream>
#include <string>
using namespace std;

struct banco {
    string nombre;
    int saldo = 0;
};

struct historial {
    string tipo;
    string clientePrincipal;
    string clienteDestino;   //transferencias
    int monto;
    int saldoClientePrincipal;
};


int menu() {
    int opcion;

    cout << "\n--- Menú Mi Banco ---\n"
         << "1. Agregar cliente\n"
         << "2. Listar clientes\n"
         << "3. Consignar\n"
         << "4. Retirar\n"
         << "5. Transferir\n"
         << "6. Totales\n"
         << "7. Historial\n"
         << "8. Salir\n"
         << "Opción: ";

    cin >> opcion;
    return opcion;
}

int main() {
    banco clientes[100];
    historial transacciones[100];
    int totalTransacciones = 0;
    int saldo = 0, cliente = 0,consignar, retirar, transferir, opcion, suma = 0;
    string nombre, nombreDestino;
    bool encontrado;

    do {
        opcion = menu();
        switch (opcion) {
            case 1:
                cout << "Nombre: ";
                cin >> clientes[cliente]. nombre;
                clientes[cliente].saldo = 0;
                cout << "\nContacto agregado. \n";
                cliente++;
                break;

            case 2:
                if (cliente == 0) {
                    cout << "No hay clientes. \n";
                }else {
                    for (int i = 0; i < cliente; i++) {
                        cout << i + 1 << ". " << clientes[i].nombre
                             << " Saldo: " << clientes[i].saldo << endl;
                    }
                }
                break;

            case 3:
                cout << "Ingresa nombre a consignar: ";
                cin >> nombre;
                encontrado = false;

                for (int i = 0; i < cliente; i++) {
                    if (clientes[i].nombre == nombre) {
                        cout << "Monto a consignar: ";
                        cin >> consignar;
                        clientes[i].saldo += consignar;
                        cout << "Consignación exitosa. Nuevo saldo: " << clientes[i].saldo << endl;

                        transacciones[totalTransacciones++] = {"Consignar", nombre, "-", consignar, clientes[i].saldo};
                        encontrado = true;
                        break;
                    }
                }
                if (!encontrado) {
                    cout << "Cliente no encontrado.\n";
                }
                break;

            case 4:
                cout << "Ingresa nombre a retirar: ";
                cin >> nombre;
                encontrado = false;

                for (int i = 0; i < cliente; i++) {
                    if (clientes[i].nombre == nombre) {
                        cout << "Monto a retirar: ";
                        cin >> retirar;

                        if (retirar > clientes[i].saldo) {
                            cout << "Fondos insuficientes";
                        }else {
                            clientes[i].saldo -= retirar;
                            cout << "Retiro exitoso. Nuevo saldo: " << clientes[i].saldo << endl;
                        }

                        transacciones[totalTransacciones++] = {"Retirar", nombre, "-", retirar, clientes[i].saldo};
                        encontrado = true;
                        break;
                    }
                }
                if (!encontrado) {
                    cout << "Cliente no encontrado.\n";
                }
                break;


            case 5:
                cout << "Nombre origen: ";
                cin >> nombre;
                encontrado = false;

                for (int i = 0; i < cliente; i++) {
                    if (clientes[i].nombre == nombre) {
                        cout << "Monto: ";
                        cin >> transferir;
                        if (transferir > clientes[i].saldo) {
                            cout << "Fondos insuficientes\n";
                        } else {
                            cout << "Cliente destino: ";
                            cin >> nombreDestino;
                            encontrado = false;

                            for (int d = 0; d < cliente; d++) {
                                if (clientes[d].nombre == nombreDestino) {
                                    clientes[i].saldo -= transferir;
                                    clientes[d].saldo += transferir;
                                    cout << "Transferencia exitosa.\n";

                                    transacciones[totalTransacciones++] = {"Transferencia", nombre, nombreDestino, transferir, clientes[i].saldo};
                                    encontrado = true;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (!encontrado) {
                    cout << "Cliente origen no encontrado.\n";
                }
                break;

            case 6:
                if (cliente == 0) {
                    cout << "No hay clientes registrados.\n";
                } else {
                    for (int i = 0; i < cliente; i++) {
                        cout << clientes[i].nombre << " | " << clientes[i].saldo << endl;
                        suma += clientes[i].saldo;
                    }
                }
                cout << "La suma total de los saldo es: " << suma << endl;
                break;

            case 7:
                if (totalTransacciones == 0) {
                    cout << "No hay transacciones registradas.\n";
                } else {
                    for (int i = 0; i < totalTransacciones; i++) {
                        cout << i + 1 << ". " << transacciones[i].tipo
                             << " | Cliente: " << transacciones[i].clientePrincipal;
                        if (transacciones[i].tipo == "Transferencia")
                            cout << " | Destino: " << transacciones[i].clienteDestino;
                        cout << " | Monto: " << transacciones[i].monto
                             << " | Nuevo saldo: " << transacciones[i].saldoClientePrincipal << endl;
                    }
                }
                break;

            case 8:
                cout << "Gracias por utilizar Mi Banco.";
                break;
        }
    } while (opcion <= 8);

    return 0;
}

