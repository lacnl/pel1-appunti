#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 3 
Scrivi una funzione ricorsiva che, dato un intero non-negativo calcoli la somma delle sue cifre. 
Tip: ricorda che se prendi il numero 452, puoi isolare l’ultima cifra (2) facendo 452%10 e ti rimane da analizzare il 45 che è 452/10.  */

int sum_cifre(int pos)
{
    // caso base: vi va avanti finchè il numero è minore di 10
    if(pos < 10)
        return pos;

    // passo induttivo
    else{
        return pos%10 + sum_cifre(pos/10);
    }
        
}

int main(){
    cout << sum_cifre(123);

    return 0;
}