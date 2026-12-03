#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 8 
Scrivi una funzione ricorsiva che ribalta sul posto una stringa (non ne crea una copia). */

void ribaltata(string& s, int index)            // passaggio per reference
{
    // caso base: siamo arrivati a metà stringa
    if(index == s.size()/2)
        return;                                 // per ritornare indietro nella ricorsione

    // passo induttivo
    char tmp = s.at(index);
    s.at(index) = s.at(s.size()-1 - index);
    s.at(s.size()-1 - index) = tmp;

    index++;
    ribaltata(s, index);
}

int main()
{
    string lga = "no wanna no paper gangstar";

    ribaltata(lga, 0);
    cout << lga << endl;

    return 0;
}