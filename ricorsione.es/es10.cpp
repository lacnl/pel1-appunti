#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 10 
Dato un intero positivo, scrivi una funzione ricorsiva che restituisce una stringa che contenga 
la rappresentazione binaria del numero in cui il primo carattere è il  bit più significativo. */

string binario(int n){
    // caso base: numero non divisibile per due
    if(n == 0)
        return "";
    // passo induttivo
    else
        return binario(n/2) + to_string(n % 2);         // prima si va alla fine e poi si prende il valore quando si torna indietro
                                                        // to_string trasforma l'intero in stringa (per poi mettere in coda con la +)
}

int main()
{
    int pos = 3;

    cout << "il numero " << pos << " in binario è " << binario(pos) << endl;

    return 0;
}