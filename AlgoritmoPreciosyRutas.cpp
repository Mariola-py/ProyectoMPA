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

void preciosyrutas(int precios[N][N], int preciosminimos[N][N], int matrizruta[N][N], string lugares[N]){
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i!=j)
            {
                if(preciosminimos[i][j]!=precios[i][j])
                {
                    int k;
                    k = matrizruta[i][j];
                    cout<<"El precio minimo para ir de "<<lugares[i]<<" a "<<lugares[j]<<" es "<<preciosminimos[i][j]<<" euros."<<endl;
                    cout<<"Ruta:"<<lugares[i]<<"->"<<lugares[k]<<"->"<<lugares[j]<<endl<<endl;
                }else{
                    cout<<"El precio minimo para ir de "<<lugares[i]<<" a "<<lugares[j]<<" es "<<preciosminimos[i][j]<<" euros."<<endl;
                    cout<<"Vuelo directo."<<endl<<endl;
                }
            }
        }
    }
}

void floyd(int precios[N][N]){

    int preciosminimos[N][N];
    int matrizruta[N][N];

    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            matrizruta[i][j]=-1; //Creamos una matriz cuadrada de tamaño N llena de -1.
        }
    }

    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            preciosminimos[i][j]=precios[i][j]; //"Duplicamos" la matriz de precios original en la matriz preciosminimos sobre la que operaremos para obtener la ruta más barata.
        }
    }

    for(int i=0; i<N; i++){
        preciosminimos[i][i]=0; //Con esto nos aseguramos de que no hay errores del tipo: Viajar de Madrid a Madrid cuesta X.
    }

    for(int k=0; k<N; k++){
        for(int i=0; i<N; i++){
            for(int j=0; j<N; j++){
                if (i!=j && k!=j){ //Condición para optimizar el bucle.
                    if(preciosminimos[i][k]+preciosminimos[k][j]<preciosminimos[i][j]){
                        preciosminimos[i][j]=preciosminimos[i][k]+preciosminimos[k][j];
                        matrizruta[i][j]=k;
                    }
                }
            }
        }
    }

    preciosyrutas(precios, preciosminimos, matrizruta, lugares);
}



int main(){

    floyd(precios);

    return 0;
}