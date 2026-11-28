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

int totalBloques, bloqueKB, tipo;  // tipo: 1 contigua, 2 enlazada, 3 indexada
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

    totalBloques = discoMB * 1024 / bloqueKB;
    disco.assign(totalBloques, -1);
    srand(time(NULL));
    cout << "Disco dividido en " << totalBloques << " bloques" << endl;

  

    return 0;
}