#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

struct Nodo {
    string title;
    string artist;
    string duration;
    string releaseDate;
    string info;
    string filePath;
    Nodo* siguiente;
    Nodo* anterior;
};

class playerMusic {
private:
    Nodo* ultimo;
    Nodo* actual;
    int songList;

    void abrirAudio(const string& path) {
        char error[256];
        string cmd = "open \"" + path + "\" type mpegvideo alias cancion";
        MCIERROR err = mciSendStringA(cmd.c_str(), NULL, 0, NULL);
        if (err != 0) {
            mciGetErrorStringA(err, error, sizeof(error));
            cout << "  ERROR al abrir: " << error << "\n";
            cout << "  Ruta: " << path << "\n";
        }
    }

    void detenerAudio() {
        mciSendStringA("stop cancion",  NULL, 0, NULL);
        mciSendStringA("close cancion", NULL, 0, NULL);
    }

public:
    playerMusic() {
        ultimo   = nullptr;
        actual   = nullptr;
        songList = 0;
    }

    void addSong(string title, string artist, string duration,
                 string releaseDate, string info, string filePath = "") {
        Nodo* nuevo = new Nodo();
        nuevo->title       = title;
        nuevo->artist      = artist;
        nuevo->duration    = duration;
        nuevo->releaseDate = releaseDate;
        nuevo->info        = info;
        nuevo->filePath    = filePath;

        if (ultimo == nullptr) {
            nuevo->siguiente = nuevo;
            nuevo->anterior  = nuevo;
            ultimo = nuevo;
            actual = nuevo;
        } else {
            Nodo* primero     = ultimo->siguiente;
            nuevo->siguiente  = primero;
            nuevo->anterior   = ultimo;
            ultimo->siguiente = nuevo;
            primero->anterior = nuevo;
            ultimo = nuevo;
        }
        songList++;
        cout << "  La cancion \"" << title << "\" ha sido agregada.\n";
    }

    void mostrarActual() {
        if (actual == nullptr) return;
        cout << "\n_________________________________________\n";
        cout << "             Reproduciendo              \n";
        cout << "_________________________________________\n";
        cout << "  Titulo      : " << actual->title       << "\n";
        cout << "  Artista     : " << actual->artist      << "\n";
        cout << "  Duracion    : " << actual->duration    << "\n";
        cout << "  Lanzamiento : " << actual->releaseDate << "\n";
        cout << "  Info        : " << actual->info        << "\n";
        cout << "_________________________________________\n";
        cout << "  [<-] Anterior   [->] Siguiente   [ESC] Menu\n";
        if (!actual->filePath.empty())
            cout << "  [P] Reproducir audio\n";
        cout << "_________________________________________\n";
    }

    void reproducirAudio() {
        if (actual == nullptr || actual->filePath.empty()) {
            cout << "  Esta cancion no tiene archivo de audio asignado.\n";
            return;
        }

        detenerAudio();

        cout << "  Reproduciendo: " << actual->title << "\n";
        cout << "  (Presiona cualquier tecla para detener)\n";

        abrirAudio(actual->filePath);

        char error[256];
        MCIERROR err = mciSendStringA("play cancion", NULL, 0, NULL);
        if (err != 0) {
            mciGetErrorStringA(err, error, sizeof(error));
            cout << "  ERROR al reproducir: " << error << "\n";
            _getch();
            return;
        }

        _getch();
        detenerAudio();
        cout << "  Audio detenido.\n";
    }

    void modoReproduccion() {
        if (actual == nullptr) {
            cout << "  No hay canciones en la lista.\n";
            return;
        }

        actual = ultimo->siguiente;
        mostrarActual();

        while (true) {
            int tecla = _getch();

            if (tecla == 224) {
                int flecha = _getch();
                if (flecha == 77) {
                    detenerAudio();
                    actual = actual->siguiente;
                    cout << "\n  >> Siguiente\n";
                    mostrarActual();
                } else if (flecha == 75) {
                    detenerAudio();
                    actual = actual->anterior;
                    cout << "\n  << Anterior\n";
                    mostrarActual();
                }
            } else if (tecla == 27) {
                detenerAudio();
                cout << "\n  Regresando al menu...\n";
                break;
            } else if (tecla == 'p' || tecla == 'P') {
                reproducirAudio();
                mostrarActual();
            }
        }
    }

    void listSongs() {
        if (ultimo == nullptr) {
            cout << "  La lista esta vacia.\n";
            return;
        }
        cout << "\n_________________________________________\n";
        cout << "  LISTA (" << songList << " canciones)\n";
        cout << "_________________________________________\n";

        Nodo* temp = ultimo->siguiente;
        int i = 1;
        do {
            string marcador = (temp == actual) ? " " : "  ";
            cout << marcador << i++ << ". "
                 << temp->title  << " - "
                 << temp->artist << " [" << temp->duration << "]";
            if (!temp->filePath.empty()) cout << " [audio]";
            cout << "\n";
            temp = temp->siguiente;
        } while (temp != ultimo->siguiente);

        cout << "_________________________________________\n";
    }

    void menu() {
        int opcion;
        do {
            cout << "\n_________________________________________\n";
            cout << "             REPRODUCTOR                  \n";
            cout << "_________________________________________\n";
            cout << "  1. Agregar cancion\n";
            cout << "  2. Reproducir playlist  (flechas)\n";
            cout << "  3. Mostrar lista completa\n";
            cout << "  0. Salir\n";
            cout << "_________________________________________\n";
            cout << "  Opcion: ";

            cin >> opcion;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "  Agrega una opcion correcta.\n";
                continue;
            }

            cin.ignore();

            if (opcion == 1) {
                string title, artist, duration, releaseDate, info;
                cout << "  Titulo         : "; getline(cin, title);
                cout << "  Artista        : "; getline(cin, artist);
                cout << "  Duracion       : "; getline(cin, duration);
                cout << "  Lanzamiento    : "; getline(cin, releaseDate);
                cout << "  Info adicional : "; getline(cin, info);
                addSong(title, artist, duration, releaseDate, info);
            }
            else if (opcion == 2) modoReproduccion();
            else if (opcion == 3) listSongs();
            else if (opcion != 0) cout << "  Agrega una opcion correcta.\n";

        } while (opcion != 0);

        detenerAudio();
        cout << "  Gracias por pasarte :)\n";
    }
};

int main() {
    playerMusic reproductor;

    reproductor.addSong("The Synth Wars", "Jack O'Reilly", "3:19", "2016", "Regular Show", "C:\\WORKSPACE\\player\\musica\\Regular_Sinth.mp3");

    reproductor.menu();
    return 0;
}