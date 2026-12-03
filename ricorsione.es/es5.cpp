#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 5 
Data una stringa, scrivi una funzione ricorsiva che restituisca una nuova stringa con i caratteri in ordine inverso.  */

string inversione(string s, int index)
{
    // caso base: siamo arrivati all'indice s.size() / 2, a metà 
    if(index == s.size() / 2)
        return s;

    // passo induttivo
    else{
        char tmp = s.at(index);
        s.at(index) = s.at(s.size()-1-index);
        s.at(s.size()-1-index) = tmp;

        index++;
        return inversione(s, index);
    }
}

int main()
{
    string str = "paper gangstar";

    cout << inversione(str, 0);

    return 0;
}