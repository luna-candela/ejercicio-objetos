/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Habitacion {
private:
    int numero;
    string tipo;
    double precioPorNoche;
    bool disponible;
public:
    Habitacion(int n, string t, double p)
        : numero(n), tipo(t), precioPorNoche(p), disponible(true) {}

    bool estaDisponible() const { return disponible; }
    void ocupar() { disponible = false; }
    void liberar() { disponible = true; }

    int getNumero() const { return numero; }
    double getPrecio() const { return precioPorNoche; }
    string getTipo() const { return tipo; }

    void mostrarInfo() const {
        cout << "Habitación " << numero
             << " (" << tipo << ") - $"
             << precioPorNoche << " por noche - "
             << (disponible ? "Disponible" : "Ocupada") << endl;
    }
};

class Cliente {
private:
    string nombre, email, telefono;
public:
    Cliente(string n, string e, string t)
        : nombre(n), email(e), telefono(t) {}

    string getNombre() const { return nombre; }

    void mostrarInfo() const {
        cout << "Cliente: " << nombre
             << " | Email: " << email
             << " | Teléfono: " << telefono << endl;
    }
};

class Reserva {
private:
    Cliente cliente;
    Habitacion* habitacion;
    string fechaEntrada, fechaSalida;
    int noches;
public:
    Reserva(Cliente c, Habitacion* h, string fe, string fs, int n)
        : cliente(c), habitacion(h), fechaEntrada(fe), fechaSalida(fs), noches(n) {
        habitacion->ocupar();
    }

    double calcularCosto() const {
        return noches * habitacion->getPrecio();
    }

    void mostrarInfo() const {
        cout << "Reserva de " << cliente.getNombre()
             << " - Habitación " << habitacion->getNumero()
             << " (" << habitacion->getTipo() << ") "
             << " del " << fechaEntrada << " al " << fechaSalida
             << " - Total: $" << calcularCosto() << endl;
    }

    int getNumeroHabitacion() const {
        return habitacion->getNumero();
    }

    void cancelar() {
        habitacion->liberar();
    }
};

class Hotel {
private:
    string nombre;
    vector<Habitacion> habitaciones;
    vector<Cliente> clientes;
    vector<Reserva> reservas;
public:
    Hotel(string n) : nombre(n) {}

    void registrarHabitacion(const Habitacion& h) {
        habitaciones.push_back(h);
    }

    void registrarCliente(const Cliente& c) {
        clientes.push_back(c);
    }

    void mostrarHabitacionesDisponibles() const {
        cout << "\nHabitaciones disponibles:\n";
        for (const auto& h : habitaciones)
            if (h.estaDisponible()) h.mostrarInfo();
    }

    bool hacerReserva(const Cliente& c, int numeroHabitacion,
                      string fechaEntrada, string fechaSalida, int noches) {
        for (auto& h : habitaciones) {
            if (h.getNumero() == numeroHabitacion && h.estaDisponible()) {
                reservas.push_back(Reserva(c, &h, fechaEntrada, fechaSalida, noches));
                cout << "Reserva realizada con éxito.\n";
                return true;
            }
        }
        cout << "Habitación no disponible o inexistente.\n";
        return false;
    }

    void cancelarReserva(int numeroHabitacion) {
        for (auto it = reservas.begin(); it != reservas.end(); ++it) {
            if (it->getNumeroHabitacion() == numeroHabitacion) {
                it->cancelar();
                reservas.erase(it);
                cout << "Reserva cancelada.\n";
                return;
            }
        }
        cout << "No se encontró reserva para esa habitación.\n";
    }

    void mostrarReservas() const {
        cout << "\nReservas actuales:\n";
        for (const auto& r : reservas)
            r.mostrarInfo();
    }
};

int main() {
    Hotel hotel("Hotel Cielito");

    // Registrar habitaciones
    hotel.registrarHabitacion(Habitacion(101, "Simple", 50));
    hotel.registrarHabitacion(Habitacion(102, "Doble", 80));
    hotel.registrarHabitacion(Habitacion(201, "Suite", 150));

    // Registrar clientes
    Cliente c1("luna candela", "luna@gmail.com", "123456789");
    Cliente c2("ainara rosero", "ainara@gmail.com", "987654321");
    hotel.registrarCliente(c1);
    hotel.registrarCliente(c2);

    // Mostrar habitaciones disponibles
    hotel.mostrarHabitacionesDisponibles();

    // Hacer reserva
    hotel.hacerReserva(c1, 101, "2025-11-10", "2025-11-13", 3);

    // Mostrar reservas
    hotel.mostrarReservas();

    // Cancelar reserva
    hotel.cancelarReserva(101);

    // Mostrar habitaciones disponibles después
    hotel.mostrarHabitacionesDisponibles();
}
