#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <stdexcept>
#include <cctype>

using namespace std;

struct Cancion {
    string nombre;
    string artista;
    string duracion;
};

struct Nodo {
    Cancion cancion;
    Nodo* siguiente;
    Nodo* anterior;

    Nodo(const Cancion& c) {
        cancion = c;
        siguiente = this;
        anterior = this;
    }
};

class Playlist {
private:
    Nodo* primero;
    int cantidad;

public:
    Playlist() {
        primero = nullptr;
        cantidad = 0;
    }

    ~Playlist() {
        if (primero == nullptr) return;

        Nodo* actual = primero->siguiente;

        while (actual != primero) {
            Nodo* borrar = actual;
            actual = actual->siguiente;
            delete borrar;
        }

        delete primero;
        primero = nullptr;
    }

    bool estaVacia() const {
        return primero == nullptr;
    }

    Nodo* obtenerPrimera() const {
        return primero;
    }

    void agregar(const Cancion& c) {
        Nodo* nuevo = new Nodo(c);

        if (primero == nullptr) {
            primero = nuevo;
        } else {
            Nodo* ultimo = primero->anterior;

            ultimo->siguiente = nuevo;
            nuevo->anterior = ultimo;

            nuevo->siguiente = primero;
            primero->anterior = nuevo;
        }

        cantidad++;
    }

    void mostrarLista() const {
        if (primero == nullptr) {
            cout << "No hay canciones registradas.\n";
            return;
        }

        Nodo* actual = primero;
        int numero = 1;

        cout << "\n===== LISTA COMPLETA =====\n";

        do {
            cout << numero << ". " << actual->cancion.nombre << "\n";
            cout << "   Artista:  " << actual->cancion.artista << "\n";
            cout << "   Duracion: " << actual->cancion.duracion << "\n\n";

            actual = actual->siguiente;
            numero++;
        } while (actual != primero);
    }
};

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.get();
}

void validarDuracionNumerica(const string& duracion) {
    if (duracion.empty()) {
        throw invalid_argument("La duracion no puede estar vacia.");
    }

    for (char caracter : duracion) {
        if (!isdigit(static_cast<unsigned char>(caracter))) {
            throw invalid_argument("La duracion solo debe contener numeros.");
        }
    }
}

string convertirMinusculas(string texto) {
    for (char& c : texto) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }

    return texto;
}

string recortarEspacios(const string& texto) {
    size_t inicio = texto.find_first_not_of(" \t\r\n");

    if (inicio == string::npos) {
        return "";
    }

    size_t fin = texto.find_last_not_of(" \t\r\n");

    return texto.substr(inicio, fin - inicio + 1);
}

string normalizarComando(const string& texto) {
    return convertirMinusculas(recortarEspacios(texto));
}

void mostrarCancionActual(const Nodo* actual) {
    cout << "===== REPRODUCIENDO PLAYLIST =====\n\n";

    cout << "Cancion:  " << actual->cancion.nombre << "\n";
    cout << "Artista:  " << actual->cancion.artista << "\n";
    cout << "Duracion: " << actual->cancion.duracion << "\n\n";

    cout << "Escriba una opcion y presione ENTER:\n";
    cout << "Siguiente -> siguiente cancion\n";
    cout << "Anterior  -> cancion anterior\n";
    cout << "Menu      -> regresar al menu principal\n";
}

void agregarCancion(Playlist& playlist) {
    Cancion nueva;

    cout << "===== AGREGAR CANCION =====\n";

    cout << "Nombre de la cancion: ";
    getline(cin, nueva.nombre);

    cout << "Artista: ";
    getline(cin, nueva.artista);

    bool duracionValida = false;

    while (!duracionValida) {
        try {
            cout << "Duracion, solo numeros: ";
            getline(cin, nueva.duracion);

            validarDuracionNumerica(nueva.duracion);

            duracionValida = true;
        } catch (const invalid_argument& error) {
            cout << "Error: " << error.what() << "\n";
            cout << "Intente nuevamente.\n\n";
        }
    }

    playlist.agregar(nueva);

    cout << "\nCancion agregada correctamente.\n";
}

void reproducirPlaylist(const Playlist& playlist) {
    if (playlist.estaVacia()) {
        cout << "No hay canciones para reproducir.\n";
        return;
    }

    Nodo* actual = playlist.obtenerPrimera();
    bool salir = false;
    string comando;

    while (!salir) {
        limpiarPantalla();
        mostrarCancionActual(actual);

        cout << "\nOpcion: ";
        getline(cin, comando);

        comando = normalizarComando(comando);

        if (comando == "siguiente") {
            actual = actual->siguiente;
        } else if (comando == "anterior") {
            actual = actual->anterior;
        } else if (comando == "menu") {
            salir = true;
        } else {
            cout << "\nComando invalido.";
            cout << "\nUse solamente: Siguiente, Anterior o Menu.\n";
            pausar();
        }
    }
}

void mostrarMenu() {
    cout << "===== REPRODUCTOR DE MUSICA =====\n";
    cout << "1. Agregar cancion\n";
    cout << "2. Mostrar lista completa\n";
    cout << "3. Reproducir playlist\n";
    cout << "4. Salir\n";
    cout << "Seleccione una opcion: ";
}

int main() {
    Playlist playlist;
    int opcion;

    do {
        limpiarPantalla();
        mostrarMenu();

        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nOpcion invalida.\n";
            pausar();
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        limpiarPantalla();

        switch (opcion) {
            case 1:
                agregarCancion(playlist);
                pausar();
                break;

            case 2:
                playlist.mostrarLista();
                pausar();
                break;

            case 3:
                reproducirPlaylist(playlist);
                break;

            case 4:
                cout << "Saliendo del programa...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
                pausar();
                break;
        }

    } while (opcion != 4);

    return 0;
}