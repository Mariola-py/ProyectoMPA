#include <iostream>

using namespace std;

//Constantes para el correcto funcionamiento del código
const int inf = 99999999; //La utilizaremos como un coste muy elevado para indicar que no hay conexión directa entre dos ciudades.
const int N = 4; //Número de ciudades que tiene nuestro problema. Nos servirá para la definición de variables.

// Matriz de precios de vuelos
int precios[N][N] = 
{
    {0, 30, 120, inf},
    {50, 0, 70, 50},
    {140, 60, 0, 30},
    {25, 100, 80, 0}
};

string lugares[N] = {"Madrid", "Barcelona", "Roma", "Londres"}; //Nuestras ciudades, nos servirá para hacer un output "bonito".

void printprecios(int preciosminimos[N][N], string lugares[N]){
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i!=j)
            {
                cout<<"El precio minimo para ir de "<<lugares[i]<<" a "<<lugares[j]<<" es "<<preciosminimos[i][j]<<" euros."<<endl<<endl;
            }
            
        }
        
    }
    
}

void floyd(int precios[N][N]){

    int preciosminimos[N][N];

    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            preciosminimos[i][j]=precios[i][j]; //"Duplicamos" la matriz de precios original en la matriz preciosminimos sobre la que operaremos para obtener la ruta más barata.
        }
    }

    for(int k=0; k<N; k++){
        for(int i=0; i<N; i++){
            for(int j=0; j<N; j++){
                if (i!=j && k!=j){ //Condición para optimizar el bucle.
                    if(preciosminimos[i][k]+preciosminimos[k][j]<preciosminimos[i][j]){
                        preciosminimos[i][j]=preciosminimos[i][k]+preciosminimos[k][j];
                    }
                }
            }
        }
    }

    printprecios(preciosminimos, lugares);
}



int main(){

    floyd(precios);

    return 0;
}