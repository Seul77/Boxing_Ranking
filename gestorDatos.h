#ifndef GESTOR_DATOS_H
#define GESTOR_DATOS_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "boxeador.h"
#include "linkedList.h"
#include "hash.h"
using namespace std;

class GestorDatos{
    public: 
    // recibe el archivo de Datos.txt y los pone en una lista
    // boxeadores
    List<Boxeador> leerBoxeadores(const string& archivo) {
    List<Boxeador> boxeadores;
    ifstream file(archivo);

    if (!file.is_open()) {
        cout << "Hubo un error al abrir el archivo." << endl;
        return boxeadores; 
    }

    string linea;
    getline(file, linea); //(para saltarse la priemra linea del txt)

    while (getline(file, linea)) {
        stringstream ss(linea);
        string strId, nombre, categoria, strPeso, strW, strL, strK;

        getline(ss, strId, ',');
        getline(ss, nombre, ',');
        getline(ss, categoria, ',');
        getline(ss, strPeso, ',');
        getline(ss, strW, ',');
        getline(ss, strL, ',');
        getline(ss, strK);

        boxeadores.add(Boxeador(
                stoi(strId), //convierte el ID en un entero
                nombre, //esto lo deja como string
                categoria,
                stod(strPeso), //convierte el peso en flotante
                stoi(strW), 
                stoi(strL),
                stoi(strK)
            ));
        }
        file.close();
        return boxeadores;
    }


// guarda los cambios realizados en el archivo Datos.txt
void guardarBoxeadores(const string& archivo,
                       const List<Boxeador>& lista){
    ofstream file(archivo);

    if (!file.is_open()){
        cout << "Hubo un error al abrir el archivo" << endl;
        return;
    }
        file << "id, nombre, categoría, peso (kg), W, L, K \n";
        for (int i = 0; i < lista.length(); i++) {
            Boxeador b = lista.get(i);
            file << b.getId() << ","
                 << b.getNombre() << ","
                 << b.getCategoria() << ","
                 << b.getPeso() << ","
                 << b.getWins() << ","
                 << b.getLosses() << ","
                 << b.getKOs() << "\n";
        }
        file.close();
        cout << "Datos guardados en " << archivo << endl;
    }

// busca en la lista con boxeadores el boxeador con el id que se
// recibe como parametro
bool buscarBoxeador(List<Boxeador>& lista, int idBuscado,
                    Boxeador& resultado) {
        for (int i = 0; i < lista.length(); i++) {
            Boxeador b = lista.get(i);
            if (b.getId() == idBuscado) {
                resultado = b; 
                return true; 
            }
        }
        return false;
    }

// devuelve true si existe el ID del boxeador que se consulto, y
// flase si no existe el id en el archivo Datos.txt
bool existeId(List<Boxeador>& lista, int idBuscado) {
    for (int i = 0; i < lista.length(); i++) {
        if (lista.get(i).getId() == idBuscado) {
            return true; 
        }
    }
    return false; 
}

// recibe la lista y la categoria que se desea filtrar, despues
// busca todos los resultados que esten en su misma categoria y
// los devuelve
List<Boxeador> filtrarPorCategoria(const List<Boxeador>& lista,
                                   const string& categoriaBuscada) {
    List<Boxeador> resultado;
        for (int i = 0; i < lista.length(); i++) {
            Boxeador b = lista.get(i);
            if (b.getCategoria() == categoriaBuscada) {
                resultado.add(b);
            }
        }
        return resultado;
    }


};

#endif
