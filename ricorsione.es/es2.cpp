#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 2  
Dato un vettore con almeno un elemento, scrivi una funzione ricorsiva che calcoli il massimo di quel vettore. */ 

int massimo(const vector<int>& v, int max, int index)
{
    // caso base: arrivati all'ultimo elemento del vettore
    if(index == v.size())                           // con v.size() - 1 si salta l'ultimo numero
        return max;                                 // finiti i controlli, si ritorna il massimo trovato  

    // passo induttivo
    else{
        if(v.at(index) > max)
            max = v.at(index);
        
        return massimo(v, max, index+1);
    }
}

int main()
{
    vector<int> v = {0, 49, 2, -2};

    cout << massimo(v, v.front(), 1);           // primo elemento è l'ipotetico massimo
                                                // si parte degli elementi dopo il primo elemento per fare il contronto con il primo elemento

    return 0;
}