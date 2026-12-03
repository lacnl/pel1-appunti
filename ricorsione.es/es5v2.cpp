#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 5 
Data una stringa, scrivi una funzione ricorsiva che restituisca una nuova stringa con i caratteri in ordine inverso.  */

string inversione(string s)
{
    // caso base: stringa vuota 
    if(s.empty())
        return "";                                          // return "" ritorna nulla

    // passo induttivo
    else
        return inversione(s.substr(1)) + s.front();         // dalla si andrà a prendere la stringa straslata a dx di uno
                                                            // quando si tocca return "" e si torna indietro si aggiunge prima s.front() dell'ultima lettera e 
                                                            //  poi man mano si va verso la prima
}

int main()
{
    string str = "paper gangstar";

    cout << inversione(str) << endl;

    return 0;
}