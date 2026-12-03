// lezione 8 - 26 marzo 26
#include <iostream>
#include <vector>

using namespace std;

// funzione che dice se e è presente dentro al vettore v
bool presente(const vector& v, int e, int da, int a)           // passaggio per const reference e non per copia per questione di performance
{
    // ipotesi induttiva: so dire se è presente l'elemento e in un vettore più piccolo di v
    if(da > a)                                                 // l'array è vuoto
        return false;
    else if(v.at(da) == e)
       return true;
    else
        return presente(v, e, da+1, a)

    // alternativa
    // return (da <= a) && (v.at(da) == e || presente(v, e, da + 1, a));
}


// supponiamo v ordinato
// se ho 100 elementi per trovare un numero dividendo ogni volta e scartando la parte dove non rienstra servono log di 10
// ricerca binaria (fa meno accessi in memoria rispetto la ricerca semplice)
bool binaria(const vector<int> v, int e, int da, int a)
{
    if(da > a)
        return false;
    else
    {
        int n = (da + a) / 2;
        if(v.at(n) == e)
            return true;
        else
        {
            if(e > v.at(n))
                return binaria(v, e , n + 1, a);
            else
                return binaria(v, e, da, n - 1);
        }
    }
}

/*
dato un array restituire la somma degli ultimi elementi consecutivi dell'array che non superi il valore dato
es: 
    s = 30
    2, 13, 4, 9, 8, 2, 10
    si prende 9 + 8 + 2 + 20 = 29
*/ 
int somma_max(const vector<int>&v, int s, int da, int a)
{
    if(da > a)
        return 0;
    else
    {
        if(v.at(a) <= s)
            return v.at(a) + somma_max(v, s - v.at(a), da, a - 1);
        else    
            return 0;                                               // return 0 pk si vogliono elementi consecutivi
    }
}

// il C++ è un linguaggio Turing completo, ovvero è un linguaggio molto espressivo

// decidere se una stringa è palindroma
bool palindroma(const string& s, int da, int a)
{
    if(da > a || da == a)
        return true;
    else
    {
        if(s.at(da) != s.at(a))
            return false;
        else
            return palindroma(s, da + 1, a - 1);
    }
}
