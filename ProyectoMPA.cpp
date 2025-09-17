#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int inf = 999999999;
int N = 0; // Número de ciudades, se lee del fichero.
string fichero; // Nombre del fichero, entrada por teclado.

int leerCiudad() {
    int numero;
    cout << "Introduce el numero correspondiente a la ciudad de origen: " << endl << endl;
    cin >> numero;
    return numero;
}

int main() {
    int opcion;

    cout << "Introduce por teclado el numero correspondiente a la opcion del menu que desees... " << endl;
    cout << "1.- Vuelos." << endl << "2.- Precios de los vuelos mas baratos." << endl << "3.- Precios y rutas de los vuelos mas baratos." << endl << "4.- Salir." << endl;
    cin >> opcion;

    string* lugares = nullptr; // Declarar puntero inicializado en nullptr
    int** precios = nullptr;
    int** preciosminimos = nullptr;
    int** matrizruta = nullptr;

    while (opcion != 4) {
        if (opcion == 1) {
            cout << "Introduce el nombre del fichero de texto con los datos de tus vuelos: " << endl;
            cin >> fichero;

            ifstream file(fichero);
            if (!file) {
                cerr << "No se pudo abrir el fichero!" << endl;
            }
            file >> N;

            // Dinámicamente asignar memoria para lugares y matrices
            lugares = new string[N];
            precios = new int*[N];
            preciosminimos = new int*[N];
            matrizruta = new int*[N];
            for (int i = 0; i < N; i++) {
                precios[i] = new int[N];
                preciosminimos[i] = new int[N];
                matrizruta[i] = new int[N];
            }

            for (int i = 0; i < N; i++) {
                file >> lugares[i];
            }

            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    file >> precios[i][j];
                    if (precios[i][j] == 0 && i != j) {
                        precios[i][j] = inf;
                    }
                }
            }

            file.close();

            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    matrizruta[i][j] = -1; // Crear una matriz cuadrada de tamaño N llena de -1.
                }
            }

            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    preciosminimos[i][j] = precios[i][j]; // "Duplicar" la matriz de precios original en la matriz preciosminimos sobre la que se operará para obtener la ruta más barata.
                }
            }

            for (int i = 0; i < N; i++) {
                preciosminimos[i][i] = 0; // Asegurarse de que no hay errores del tipo: Viajar de Madrid a Madrid cuesta X.
            }

            for (int k = 0; k < N; k++) {
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        if (i != j && k != j) { // Condición para optimizar el bucle.
                            if (preciosminimos[i][k] + preciosminimos[k][j] < preciosminimos[i][j]) {
                                preciosminimos[i][j] = preciosminimos[i][k] + preciosminimos[k][j];
                                matrizruta[i][j] = k;
                            }
                        }
                    }
                }
            }
        } else if (opcion == 2) {
            if (N > 0) {   
                cout << "Ciudades disponibles" << endl;
                for (int i = 0; i < N; i++) {
                    cout << i << ".- " << lugares[i] << endl;
                }
                int ciudad = leerCiudad();

                for (int i = 0; i < N; i++) {
                    if(ciudad!=i){
                        cout << "El precio minimo para ir de " << lugares[ciudad] << " a " << lugares[i] << " es " << preciosminimos[ciudad][i] << " euros." << endl << endl;  
                    }
                }
            } else {
                cout << "Error. Debe introducir primero los datos de sus vuelos. Ingrese a la opcion 1." << endl;
            }
        } else if (opcion == 3) {
            if (N > 0) {
                cout << "Ciudades disponibles" << endl;
                for (int i = 0; i < N; i++) {
                    cout << i << ".- " << lugares[i] << endl;
                }
                int ciudad = leerCiudad();
                for (int i = 0; i < N; i++) {
                    if (ciudad != i) {
                        if (preciosminimos[ciudad][i] != precios[ciudad][i]) {
                            int k;
                            k = matrizruta[ciudad][i];
                            cout << "El precio minimo para ir de " << lugares[ciudad] << " a " << lugares[i] << " es " << preciosminimos[ciudad][i] << " euros." << endl;
                            cout << "Ruta: " << lugares[ciudad] << " -> " << lugares[k] << " -> " << lugares[i] << endl << endl;
                        } else {
                            cout << "El precio minimo para ir de " << lugares[ciudad] << " a " << lugares[i] << " es " << preciosminimos[ciudad][i] << " euros." << endl;
                            cout << "Vuelo directo." << endl << endl;
                        }
                    }
                }
            } else {
                cout << "Error. Debe introducir primero los datos de sus vuelos. Ingrese a la opcion 1." << endl;
            }
        } else {
            cout << "Error. Seleccione una opción del menu valida." << endl;
        }

        cout << "Introduce por teclado el numero correspondiente a la opción del menu que desees... " << endl;
        cout << "1.- Vuelos." << endl << "2.- Precios de los vuelos mas baratos." << endl << "3.- Precios y rutas de los vuelos mas baratos." << endl << "4.- Salir." << endl;
        cin >> opcion;
    }

    // Liberar memoria dinámica
    if (lugares != nullptr) delete[] lugares;
    if (precios != nullptr) {
        for (int i = 0; i < N; i++) delete[] precios[i];
        delete[] precios;
    }
    if (preciosminimos != nullptr) {
        for (int i = 0; i < N; i++) delete[] preciosminimos[i];
        delete[] preciosminimos;
    }
    if (matrizruta != nullptr) {
        for (int i = 0; i < N; i++) delete[] matrizruta[i];
        delete[] matrizruta;
    }

    cout << "El programa finalizó correctamente." << endl;
    return 0;
}
