#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
using namespace std;

const int PUNTERO = 4;

struct Archivo {
    int id;
    int tamKB;
    vector<int> datos;
    vector<int> indices;
};

int totalBloques, bloqueKB, tipo;
int minKB, maxKB;
vector<int> disco;
vector<Archivo> archivos;
int creados = 0, eliminados = 0;
int totalAccesos = 0, cantBusquedas = 0;

int bloquesLibres() {
    int c = 0;
    for (int i = 0; i < totalBloques; i++)
        if (disco[i] == -1) c++;
    return c;
}

int mayorHueco() {
    int mayor = 0, actual = 0;
    for (int i = 0; i < totalBloques; i++) {
        if (disco[i] == -1) actual++;
        else actual = 0;
        if (actual > mayor) mayor = actual;
    }
    return mayor;
}

double fragmentacion() {
    int libres = bloquesLibres();
    if (libres == 0) return 0;
    return (libres - mayorHueco()) * 100.0 / libres;
}

void tomarBloques(int cant, int id, vector<int> &dest) {
    for (int i = 0; i < totalBloques && (int)dest.size() < cant; i++) {
        if (disco[i] == -1) {
            disco[i] = id;
            dest.push_back(i);
        }
    }
}

bool asignar(Archivo &a) {
    int bs = bloqueKB * 1024;
    int bytes = a.tamKB * 1024;

    if (tipo == 1) {
        int n = (bytes + bs - 1) / bs;
        int seguidos = 0;
        for (int i = 0; i < totalBloques; i++) {
            if (disco[i] == -1) seguidos++;
            else seguidos = 0;
            if (seguidos == n) {
                for (int j = i - n + 1; j <= i; j++) {
                    disco[j] = a.id;
                    a.datos.push_back(j);
                }
                return true;
            }
        }
        return false;
    }

    if (tipo == 2) {
        int util = bs - PUNTERO;
        int n = (bytes + util - 1) / util;
        if (bloquesLibres() < n) return false;
        tomarBloques(n, a.id, a.datos);
        return true;
    }

    int porIndice = bs / PUNTERO;
    int n = (bytes + bs - 1) / bs;
    int ni = (n + porIndice - 1) / porIndice;
    if (bloquesLibres() < n + ni) return false;
    tomarBloques(ni, a.id, a.indices);
    tomarBloques(n, a.id, a.datos);
    return true;
}

const int ESPERA = 1;
int idActual = 0;

void mostrarBloques(Archivo &a) {
    cout << "  Bloques de datos: ";
    for (int i = 0; i < (int)a.datos.size() && i < 10; i++) cout << a.datos[i] << " ";
    if (a.datos.size() > 10) cout << "... (" << a.datos.size() << " en total)";
    cout << endl;
    if (tipo == 3) cout << "  Primer bloque indice: " << a.indices[0] << endl;
}

void eliminarArchivo() {
    if (archivos.empty()) return;
    int pos = rand() % archivos.size();
    Archivo &a = archivos[pos];
    for (int b : a.datos) disco[b] = -1;
    for (int b : a.indices) disco[b] = -1;
    cout << "  Se elimino el archivo " << a.id << " (" << a.tamKB << " KB)" << endl;
    archivos.erase(archivos.begin() + pos);
    eliminados++;
}

void accederArchivo() {
    if (archivos.empty()) return;
    Archivo &a = archivos[rand() % archivos.size()];
    int bs = bloqueKB * 1024;
    int posicion = rand() % (a.tamKB * 1024);
    int util = (tipo == 2) ? bs - PUNTERO : bs;
    int k = posicion / util;

    int accesos;
    if (tipo == 1) accesos = 1;
    else if (tipo == 2) accesos = k + 1;
    else accesos = k / (bs / PUNTERO) + 2;

    totalAccesos += accesos;
    cantBusquedas++;
    cout << "  Acceso al archivo " << a.id << ", byte " << posicion
         << " -> bloque logico " << k << " -> bloque fisico " << a.datos[k]
         << " (" << accesos << " accesos)" << endl;
}

void mostrarEstadisticas() {
    int usados = totalBloques - bloquesLibres();
    cout << "\n===== ESTADISTICAS =====" << endl;
    cout << "Utilizacion del disco: " << usados * 100.0 / totalBloques
         << "% (" << usados << " de " << totalBloques << " bloques)" << endl;
    cout << "Archivos creados: " << creados << endl;
    cout << "Archivos eliminados: " << eliminados << endl;
    cout << "Fragmentacion externa: " << fragmentacion() << "%" << endl;
    if (cantBusquedas > 0)
        cout << "Promedio de accesos por busqueda: " << (double)totalAccesos / cantBusquedas << endl;
    else
        cout << "No hubo busquedas" << endl;
}

int main() {
    int discoMB;
    cout << "Tamano del disco (MB): "; cin >> discoMB;
    cout << "Tamano del bloque (KB): "; cin >> bloqueKB;
    cout << "Mecanismo (1 = contigua, 2 = enlazada, 3 = indexada): "; cin >> tipo;
    cout << "Tamano minimo de archivo (KB): "; cin >> minKB;
    cout << "Tamano maximo de archivo (KB): "; cin >> maxKB;

    if (discoMB <= 0 || bloqueKB <= 0 || tipo < 1 || tipo > 3 || minKB <= 0 || maxKB < minKB) {
        cout << "Datos invalidos" << endl;
        return 1;
    }

    if (discoMB * 1024 < bloqueKB) {
        cout << "El bloque es mas grande que el disco" << endl;
        return 1;
    }

    totalBloques = discoMB * 1024 / bloqueKB;
    disco.assign(totalBloques, -1);
    srand(time(NULL));
    cout << "Disco dividido en " << totalBloques << " bloques" << endl;

    int seg = 0;
    while (true) {
        sleep(ESPERA);
        seg++;

        if (seg % 2 == 0) {
            Archivo a;
            a.id = ++idActual;
            a.tamKB = minKB + rand() % (maxKB - minKB + 1);
            if (!asignar(a)) {
                cout << "[" << seg << "s] No se pudo guardar el archivo " << a.id
                     << " (" << a.tamKB << " KB). Fin de la simulacion." << endl;
                break;
            }
            archivos.push_back(a);
            creados++;
            cout << "[" << seg << "s] Archivo " << a.id << " creado (" << a.tamKB << " KB)" << endl;
            mostrarBloques(a);
        }

        if (seg >= 30 && seg % 5 == 0) {
            eliminarArchivo();
            accederArchivo();
            cout << "  Fragmentacion externa: " << fragmentacion() << "%" << endl;
        }
    }

    mostrarEstadisticas();
    return 0;
}