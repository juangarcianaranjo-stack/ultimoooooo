#include <iostream>
#include <string>
#include <vector>
using namespace std;

// --- Estructuras ---
struct Cliente {
    string nombre;
    string email;
    string telefono;
};

struct Habitacion {
    int numero;
    string tipo;
    double precio;
    bool disponible = true;
};

struct Reserva {
    string id;
    string emailCliente;
    int numeroHabitacion;
    string fechaEntrada;
    string fechaSalida;
    int noches;
    double costoTotal;
};

// Con vectores
vector<Cliente> clientes;
vector<Habitacion> habitaciones;
vector<Reserva> reservas;
int contadorReserva = 1;

// otras funciones :)
Cliente* buscarCliente(string email) {
    for (auto &c : clientes)
        if (c.email == email)
            return &c;
    return nullptr;
}

Habitacion* buscarHabitacion(int numero) {
    for (auto &h : habitaciones)
        if (h.numero == numero)
            return &h;
    return nullptr;
}

Reserva* buscarReserva(string id) {
    for (auto &r : reservas)
        if (r.id == id)
            return &r;
    return nullptr;
}


void registrarCliente() {
    Cliente c;
    cout << "\n--- Registrar Cliente ---\n";
    cout << "Nombre: "; getline(cin >> ws, c.nombre);
    cout << "Email: "; getline(cin, c.email);
    cout << "Telefono: "; getline(cin, c.telefono);

    if (buscarCliente(c.email)) {
        cout << "Error: ya existe un cliente con ese email.\n";
        return;
    }

    clientes.push_back(c);
    cout << "Cliente registrado correctamente.\n";
}

void registrarHabitacion() {
    Habitacion h;
    cout << "\n--- Registrar Habitacion ---\n";
    cout << "Numero: "; cin >> h.numero;
    cout << "Tipo (simple/doble/suite): "; cin >> h.tipo;
    cout << "Precio por noche: "; cin >> h.precio;

    if (buscarHabitacion(h.numero)) {
        cout << "Error: ese numero de habitacion ya existe.\n";
        return;
    }

    habitaciones.push_back(h);
    cout << "Habitacion agregada con exito.\n";
}

void mostrarHabitacionesDisponibles() {
    cout << "\n--- Habitaciones Disponibles ---\n";
    bool hay = false;
    for (auto &h : habitaciones) {
        if (h.disponible) {
            cout << "Habitacion " << h.numero << " (" << h.tipo
                 << ") - $" << h.precio << "/noche\n";
            hay = true;
        }
    }
    if (!hay)
        cout << "No hay habitaciones disponibles.\n";
}

void hacerReserva() {
    string email;
    cout << "\n--- Nueva Reserva ---\n";
    cout << "Email del cliente: ";
    getline(cin >> ws, email);

    Cliente* cliente = buscarCliente(email);
    if (!cliente) {
        cout << "Error: cliente no encontrado. Registrelo primero.\n";
        return;
    }

    mostrarHabitacionesDisponibles();
    int numHab;
    cout << "Numero de habitacion: "; cin >> numHab;
    Habitacion* hab = buscarHabitacion(numHab);

    if (!hab) {
        cout << "Error: habitacion no existe.\n";
        return;
    }
    if (!hab->disponible) {
        cout << "Esa habitacion no esta disponible.\n";
        return;
    }

    Reserva r;
    r.id = "R" + to_string(contadorReserva++);
    r.emailCliente = email;
    r.numeroHabitacion = numHab;

    cout << "Fecha de entrada (DD/MM/AAAA): "; cin >> r.fechaEntrada;
    cout << "Fecha de salida (DD/MM/AAAA): "; cin >> r.fechaSalida;
    cout << "Cantidad de noches: "; cin >> r.noches;
    r.costoTotal = r.noches * hab->precio;

    hab->disponible = false;
    reservas.push_back(r);

    cout << "\nReserva creada con exito!\n";
    cout << "ID: " << r.id << " | Total: $" << r.costoTotal << endl;
}

void cancelarReserva() {
    string id;
    cout << "\n--- Cancelar Reserva ---\n";
    cout << "ID de reserva (Ej: R1): ";
    cin >> id;

    for (int i = 0; i < reservas.size(); ++i) {
        if (reservas[i].id == id) {
            Habitacion* hab = buscarHabitacion(reservas[i].numeroHabitacion);
            if (hab) hab->disponible = true;
            reservas.erase(reservas.begin() + i);
            cout << "Reserva " << id << " cancelada correctamente.\n";
            return;
        }
    }
    cout << "No se encontro la reserva con ese ID.\n";
}

void verClientes() {
    cout << "\n--- Clientes Registrados ---\n";
    if (clientes.empty()) {
        cout << "No hay clientes.\n";
        return;
    }
    for (auto &c : clientes)
        cout << "- " << c.nombre << " | " << c.email << " | " << c.telefono << endl;
}

void verReservas() {
    cout << "\n--- Reservas Activas ---\n";
    if (reservas.empty()) {
        cout << "No hay reservas.\n";
        return;
    }
    for (auto &r : reservas)
        cout << "ID: " << r.id << " | Cliente: " << r.emailCliente
             << " | Hab: " << r.numeroHabitacion
             << " | Total: $" << r.costoTotal << endl;
}

// funcion principal
int main() {
    int opcion;
    do {
        cout << "\n===== SISTEMA HOTEL =====\n";
        cout << "1. Registrar cliente\n";
        cout << "2. Registrar habitacion\n";
        cout << "3. Mostrar habitaciones disponibles\n";
        cout << "4. Hacer reserva\n";
        cout << "5. Cancelar reserva\n";
        cout << "6. Ver clientes\n";
        cout << "7. Ver reservas\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
            case 1: registrarCliente(); break;
            case 2: registrarHabitacion(); break;
            case 3: mostrarHabitacionesDisponibles(); break;
            case 4: hacerReserva(); break;
            case 5: cancelarReserva(); break;
            case 6: verClientes(); break;
            case 7: verReservas(); break;
            case 0: cout << "Saliendo...\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}
