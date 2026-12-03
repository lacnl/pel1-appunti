#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 4 
Data una stringa, scrivi una funzione ricorsiva per contare quante vocali contiene. */

int count_vocali(string s)
{
    // caso base
    if(s.empty())
        return 0;

    // passo induttivo
    else{
        char c = tolower(s.front());                                    // prendo il primo carattere della stirnga (e lo riscrivo in maiuscolo per il confronto)
        // è distruttiva: s.erase(s.begin());                                             // elimino il primo elemento della stinga

        if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u')
            return 1 + count_vocali(s.substr(1));                      // con .substr(1) la stinga parte a leggere la stringa dal "1" indice
        else
            return count_vocali(s.substr(1));
    }
}

int main()
{
    string str = "paper gangstar";

    cout << count_vocali(str);

    return 0;
}