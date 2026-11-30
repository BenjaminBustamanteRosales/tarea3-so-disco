# Tarea 3 - Sistemas Operativos 

## Como ejecutar
    g++ -Wall -Wextra -std=c++17 -lpthread -o simulador simulador.cpp
    ./simulador

El programa pide, en este orden: tamano del disco (MB), tamano del bloque (KB),
mecanismo (1 contigua, 2 enlazada, 3 indexada) y el rango de tamano de los
archivos (minimo y maximo, en KB).

Valores sugeridos para probar: disco 50 MB, bloque 4 KB, archivos entre 100 y 2000 KB.
Para una prueba mas rapida: disco 20 MB, bloque 4 KB, archivos entre 100 y 500 KB.

## Como funciona
- El disco se divide en bloques y se guarda en un vector: -1 si el bloque esta libre,
  o el id del archivo que lo ocupa.
- Cada 2 segundos se simula la creacion de un archivo de tamano aleatorio dentro
  del rango indicado, y se muestran los bloques que usa.
- Desde los 30 segundos, cada 5 segundos se elimina un archivo al azar (liberando sus
  bloques) y se simula el acceso a una posicion aleatoria de otro archivo, mostrando
  el bloque logico, el bloque fisico y la cantidad de accesos necesarios.
- Tambien se muestra la fragmentacion externa del disco, calculada como el porcentaje
  de bloques libres que no forman parte del hueco libre mas grande.

## Mecanismos de asignacion
- **Contigua:** el archivo necesita bloques seguidos (se usa el primer hueco donde quepa).
  El acceso a cualquier posicion requiere 1 acceso.
- **Enlazada:** cada bloque guarda un puntero de 4 bytes al siguiente, por lo que el
  espacio util por bloque es menor. Para llegar a un bloque hay que recorrer la cadena
  desde el principio (accesos = posicion del bloque + 1).
- **Indexada:** se usan bloques indice que guardan punteros de 4 bytes a los bloques de
  datos. Los accesos son los bloques indice recorridos mas el bloque de datos
  (normalmente 2).

## Termino de la simulacion
La simulacion termina cuando no hay espacio para un nuevo archivo, o cuando en el
mecanismo contiguo no existe un hueco seguido suficiente (fragmentacion externa).
Al final se muestran: utilizacion del disco, archivos creados y eliminados,
fragmentacion externa y promedio de accesos por busqueda.
