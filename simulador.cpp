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