// lezione 6 - 19 marzo 26
#include <iostream>

using namespace std; 

// funzione che corre la stringa carattere per carattere, controllare se il carattere è un carattere minuscolo, se lo è deve trasformarlo da minuscolo in maiuscolo
// (il tipo char è un tipo numerico)
void upcase(string &s)
{
    /* ciclo fro each che scorre non per posizione ma per elemento
    for(char&x : s)
    {
        if(x >= 'a' && x <= 'z')
            x = x - 'a' + 'A';
    }

    
    /*
    AUTO
    è una parola chiave che serve per dichiarare degli oggetti e ogni volta che dalla dichiarazione il compilatore (auto risolta staticamente ovvero dal compilatore)
     è in grado di inserire il tipo di x dal contesto, dice che non serve che gli veng detto cos'è il tipo di x
    
    // auto serve per capire in modo automatico il tipo di qualcosa in base a cosa gli è stato assegnato

    for(auto&x : s)
    {
        if(x >= 'a' && x <= 'z')
            x = x - 'a' + 'A';
    }
    */

    for(int i = 0; i < s.size(); i++)
    {
        if(s.at(i) >= 'a' && s.at(i) <= 'z')
        {
            s.at(i) -= 32;                      // 32 = 'a' - 'A'
                                                // s.at(i) = s[i]
        }
    }
}

int main()
{
    string mys;
    cin >> mys;
    upcase(mys);
    cout << mys;

    // auto risolto in fase statica
    auto b = 13;                // b diventa di tipo intero
    auto a = 'k';               // a diventa di tipo char
    auto pi = 3.14f;            // pi diventa di tipo float

    //auto x;                   // da errore, pk non riesce dalla dichiarazione a capire il tipo di x

    return 0;
}