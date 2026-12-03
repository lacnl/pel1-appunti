#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 1 
Dato un vettore di interi, scrivi una funzione calcoli ricorsivamente la somma degli elementi 
positivi del vettore. La funzione può avere come parametro formale solo il vettore. */

// per ciclare un vettore con la ricorsione o si crea una funzione che può contenere l'indice oppure si elimina l'elemento usato dal vettore (erase)

int sum(vector<int> x)
{
    // caso base
    if(x.empty())
        return 0;

    // passo induttivo
    // estraggo il primo elemento del vettore e lo metto in una variabile
    int n = x.front();                          // front da il valore
    // cancello il primo elemento dal vettore
    x.erase(x.begin());                         // begin da l'indirizzo

    // se n è positivo
    if(n > 0)
        return n + sum(x);
    // se non è positivo si chiama lo stesso la ricorsione    
    else
        return sum(x);
}

/* 
.front()
    front da l'elemento / il contenuto
    vector<int> v = {10, 20, 30};
    cout << v.front();                  // Stampa direttamente il numero "10"
    v.front() = 99;                     // Cambia il 10 in 99! 

.begin()
    begin da la coordianta / iteratore / l'indirizzo
    vector<int> v = {10, 20, 30};
    // cout << v.begin(); // ERRORE! Non puoi stampare una coordinata in questo modo!

    // Per vedere il valore usando begin(), devi "dereferenziarlo" con l'asterisco (proprio come i puntatori)
    cout << *v.begin(); // Ora stampa "10"
    */

int main()
{
    vector<int> v = {0, 1, 2, -3};
    cout << sum(v);

    return 0;
}