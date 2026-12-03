#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 6 (difficile) 
Scrivi una funzione ricorsiva che stampi tutte le permutazioni di una stringa che contiene tutti 
caratteri diversi. 
Suggerimento: modifichiamo il problema in modo da scrivere una funzione che stampi tutte le 
permutazioni di una stringa seguite da una stringa fissa. Per esempio, se il primo parametro è 
la stringa da permutare e il secondo la parte fissa, se chiamo permuta(“abc”, “de”) l’output 
sarà “abcde”, “acbde”, “bacde”, “bcade”, “cabde”, “cbade” (l’ordine è arbitrario).  Chiamando 
la funzione con il secondo parametro “” abbiamo il nostro problema risolto. */

void permutazione(string lettere, string lprese)
{
    // caso base: se la stringa delle lettere da prendere è vuota ho finito
    if(lettere.empty()){
        cout << lprese << endl;
        return;                         // si torna indietro
    }
    
    // passo induttivo
    else{
        for(int i = 0; i < lettere.size(); i++)
        {
            // prendo la lettera
            char lettera = lettere.at(i);

            // tolgo la lettera presa dalle lettere da prendere
            string new_lettere = lettere.substr(0, i) + lettere.substr(i + 1);                 // prendo le lettere prima e dopo la lettera presa
            // aggiungo la lettera presa alle lettere prese
            string new_lprese = lprese + lettera;

            // chiamata ricorsiva
            permutazione(new_lettere, new_lprese);
        }
    }    


}

int main()
{
    string a = "abc";
    string b = "de";

    permutazione(a, b);

    return 0;
}