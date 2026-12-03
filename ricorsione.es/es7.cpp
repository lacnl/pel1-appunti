#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 7 
Scrivi una funzione ricorsiva che decide se due vettori sono uguali. Nota che i vettori possono 
avere dimensione diversa (e quindi non sono uguali). */

bool uguali(vector<int> v1, vector <int> v2)
{
    // caso base: grandezze diverse
    if(v1.size() != v2.size())
        return false;
    // caso base: lettere diverse
    if(v1.size() == 0)                      // se si tolgono tutti gli elementi pk uguali significa che i vettori sono uguali
        return true;

    int v1front = v1.front();
    int v2front = v2.front();

    v1.erase(v1.begin());                   // con erase serve begin ovvero la coordinata
    v2.erase(v2.begin());

    if(v1front != v2front)
        return false;

    // passo induttivo: controllo il resto del vettore tolto l'elemento iniziale
    else
        return uguali(v1, v2);
}

int main()
{
    vector<int> vtr1 = {1, 2, 3, 9};
    vector<int> vtr2 = {1, 2, 3, 4};

    if(uguali(vtr1, vtr2))
        cout << "i vettori sono uguali" << endl; 
    else
        cout << "i vettori non sono uguali" << endl; 

    return 0;
}