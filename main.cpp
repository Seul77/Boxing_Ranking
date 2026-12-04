#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "boxeador.h"
#include "sorts.h"
#include "gestorDatos.h"
#include "linkedList.h"
#include "hash.h"

using namespace std;

const string archivo = "Datos.txt";

unsigned int hashForm(const string s) { // formula para el hash
    unsigned int acum = 0;
    for (unsigned int i = 0; i < s.size(); i++) {
        acum += (int) s[i];
    }
    return acum;
}

void menu() { // Despliega las opciones que se pueden realizar
    cout << "\nBoxing Ranking" << endl;
    cout << "1. Ranking por % de KO" << endl;
    cout << "2. Buscar por ID" << endl;
    cout << "3. Filtrar por categoria" << endl;
    cout << "4. Agregar boxeador" << endl;
    cout << "5. Eliminar boxeador" << endl;
    cout << "6. Guardar cambios" << endl;
    cout << "7. Agregar un boxeador a la lista de boxeadores "
         << "condicionados" << endl;
    cout << "8. Ver lista de boxeadores condicionados" << endl;
    cout << "0. Salir" << endl;
}

// Ordenar boxeadores por % de KO, recibiendo la lista de
// boxeadores
void opcionRanking(const List<Boxeador>& boxeadores) {
    vector<Boxeador> temp;
    for (int i = 0; i < boxeadores.length(); i++) {
        temp.push_back(boxeadores.get(i));
    }

    Sorts<Boxeador> sorter;
    vector<Boxeador> ordenados = sorter.mergeSort(temp);
    
    cout << "\nBoxeadores ordenados por % de KO:" << endl;
    for (const Boxeador& b : ordenados) {
        b.mostrarInfo();
    }
}

// Busca boxeador por ID, recibiendo la lista de boxeadores y
// busca por ID usando el gestor de datos
void buscID(List<Boxeador>& boxeadores, GestorDatos& gestor) {
    int id;
    cout << "ID a buscar: ";
    cin >> id;
 
    Boxeador bEncontrado;
    if (gestor.buscarBoxeador(boxeadores, id, bEncontrado)) {
        bEncontrado.mostrarInfo();
    } 
    else {
        cout << "No existe el boxeador con ID " << id << endl;
    }
}

// Filtra boxeadores por categoría, recibiendo la lista de
// boxeadores y los filtra usando su categoria obtenida en el
// gestor de datos
void filtCat(const List<Boxeador>& boxeadores,
             GestorDatos& gestor) {
    string categoria;
    cout << "Categoria (Pesado, Supermediano, etc): ";
    getline(cin, categoria);
 
    List<Boxeador> resultado =
        gestor.filtrarPorCategoria(boxeadores, categoria);
    if (resultado.empty()) {
        cout << "No hay boxeadores en esa categoria" << endl;
        return;
    }
    for (int i = 0; i < resultado.length(); i++) {
        resultado.get(i).mostrarInfo();
    }
}

// Agrega boxeadores a la lista general, recibiendo la lista de
// boxeadores y usa el gestor por si el ID que se inserte ya esta
// en uso
bool add(List<Boxeador>& boxeadores, GestorDatos& gestor) {
    int id, wins, losses, kos;
    string nombre, categoria;
    double peso;
 
    cout << "ID: ";
    cin >> id;
    cin.ignore();
    
    if (gestor.existeId(boxeadores, id)) {
        cout << "Ese ID ya está en uso" << endl;
    return false;
    }
 
    cout << "Nombre: ";
    getline(cin, nombre);
    while (nombre == "") {
        cout << "El nombre no puede ir vacio: ";
        getline(cin, nombre);
    }
    cout << "Categoria: ";
    getline(cin, categoria);
    while (categoria == ""){
        cout << "La categoria no puede ir vacia: ";
        getline(cin, categoria);
    }
    cout << "Peso (kg): ";
    cin >> peso;
    while (peso <= 0) {
        cout << "El peso debe ser mayor a 0, intenta de nuevo: ";
        cin >> peso;
    }

    cout << "Victorias: ";
    cin >> wins;
    while (wins < 0) {
        cout << "No puede ser negativo, intenta de nuevo: ";
        cin >> wins;
    }

    cout << "Derrotas: ";
    cin >> losses;
    while (losses < 0) {
        cout << "No puede ser negativo, intenta de nuevo: ";
        cin >> losses;
    }

    cout << "Victorias por KO: ";
    cin >> kos;
    while (kos < 0 || kos > wins) {
        cout << "Las victorias por KO no pueden ser mayores al "
             << "numero de victorias ni un numero negativo: ";
        cin >> kos;
    }
    cin.ignore();
    
    boxeadores.add(
        Boxeador(id, nombre, categoria, peso, wins, losses, kos));
    cout << "Boxeador agregado" << endl;
    return true;
}

// Elimina un boxeador de la lista general, y recibe la lista
// de boxeadores
bool remove(List<Boxeador>& boxeadores) {
    int id;
    cout << "ID a eliminar: ";
    cin >> id;
 
    for (int i = 0; i < boxeadores.length(); i++) {
        Boxeador b = boxeadores.get(i);
        if (b.getId() == id) {
            string r;
            cout << "Eliminar a " << b.getNombre() << "? (s/n): ";
            getline(cin, r);
            while (r != "s" && r != "n") {
                cout << "Escribe 's' o 'n': ";
                getline(cin, r);
            }
            if (r == "s") {
                boxeadores.remove(i);
                return true;
            }
            cout << "Cancelado" << endl;
            return false;
        }
    }
    cout << "No existe un boxeador con ID " << id << "." << endl;
    return false;
}

// Agrega un boxeador a la lista de condicionados. Recibe la
// lista de boxeadores, el gestor de datops y la tabla hash vacia
// construida en el main
bool agregarCondicionado(List<Boxeador>& boxeadores,
                         GestorDatos& gestor,
                         HashTable<string, int>& hash){
    cout << "Boxeadores condicionados actuales: " << endl;
    cout << hash.toString();
    if (hash.full()){
        cout << "Lista llena, desea eliminar los nombres de la "
             << "lista? (s/n)" << endl;
        string r;
        getline(cin, r);
                while (r != "s" && r != "n") {
                    cout << "Escribe 's' o 'n': ";
                    getline(cin, r);
                }
        if (r=="s"){
            hash.clear();
            cout << hash.toString();
            return true;
        }
        else{
            cout << "Cancelado" << endl;
            return false;
        }
    }
        cout << "Ingrese el ID del boxeador que desea "
             << "condicionar: " << endl;
        int id;
        cin >> id;
        Boxeador b;
        if (!gestor.buscarBoxeador(boxeadores, id, b)){
            cout << "No existe un boxeador con ID " << id << endl;
            return false;
        }
        cout << "Desea condicionar al boxeador con ID " << b.getId()
             << " " << b.getNombre() << "? (s/n)" << endl;
        string r;
        getline(cin, r);
                while (r != "s" && r != "n") {
                    cout << "Escribe 's' o 'n': ";
                    getline(cin, r);
                }
        if (r=="s"){
            hash.put(b.getNombre(), b.getId());
            cout << "Boxeador " << b.getNombre()
                 << " agregado correctamente a la lista: " << endl;
            cout << hash.toString();
            return true;
        }
        else{
            cout << "Cancelado, lista actual: " << endl;
            cout << hash.toString();
            return false;
        }  
}

// Muestra la lista de boxeadores condicionados, y busca uno en
// específico por id si el usuario lo requiere. Recibe la lista de
// boxeadores, el gestor de datos y la tabla hash con o sin datos
bool verCondicionados(List<Boxeador>& boxeadores,
                      GestorDatos& gestor,
                      HashTable<string, int>& hash){
    cout << hash.toString();
    cout << "Desea buscar un boxeador en especifico? (s/n): " << endl;
    string r;
        getline(cin, r);
                while (r != "s" && r != "n") {
                    cout << "Escribe 's' o 'n': ";
                    getline(cin, r);
                }
        if (r=="s"){
            cout << "Ingrese el ID del boxeador que desea "
                 << "consultar: " << endl;
            int id;
            cin >> id;
            Boxeador b;
            if (!gestor.buscarBoxeador(boxeadores, id, b)){
                cout << "No existe un boxeador con ID " << id << endl;
                return false;
            }
            else if (!hash.contains(b.getNombre())){
                cout << "El boxeador " << b.getNombre()
                     << " de ID " << b.getId() << " "
                     << "NO esta condicionado." << endl;
                return false;
            }
            else if (hash.contains(b.getNombre())){
                cout << b.getNombre()
                     << " esta condicionado. Informacion: " << endl;
                b.mostrarInfo();
                return true;
            }
        }
        else{
            cout << "Cancelado" << endl;
            return false;
        }
}

int main() {
    GestorDatos gestor;
    List<Boxeador> boxeadores = gestor.leerBoxeadores(archivo);
    HashTable<string, int> hash(10, string("vacio"), hashForm);

    if (boxeadores.empty()) {
        return 1;
    }

    int opcion = -1;
    while (opcion != 0) {
        menu();
        cout << "Elige una opcion: ";
        cin >> opcion;

        while (opcion < 0 || opcion > 8) {
            cout << "Opcion no valida, elige entre 0 y 8: ";
            cin >> opcion;
        }
        cin.ignore();
 
        switch (opcion) {
            case 1: opcionRanking(boxeadores); break; // Ordenados por %
            case 2: buscID(boxeadores, gestor); break; // Buscar
            case 3: filtCat(boxeadores, gestor); break; // Filtrar
            case 4: add(boxeadores,gestor); break; // Agregar
            case 5: remove(boxeadores); break; // Quitar
            case 6:
                gestor.guardarBoxeadores(archivo, boxeadores);
                break; // Guardar
            case 7:
                agregarCondicionado(boxeadores, gestor, hash);
                break; // Condicionar
            case 8:
                verCondicionados(boxeadores, gestor, hash);
                break; // Ver condicionados
            case 0: cout << "..." << endl; break; // Salir
        }
    }
}
