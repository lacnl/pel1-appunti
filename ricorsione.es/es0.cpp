#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
Scrivere una funzione ricorsiva che calcoli il massimo comun divisore (MCD) tra due interi 
positivi sfruttando la seguente proprietà:  
P1: se a>b allora MCD(a,b) = MCD(a-b,b). 
Per esempio, se a=22 e b=14 allora il MCD(22,14)=MCD(8, 14) 
*/
int MCD(int a, int b)
{
    // caso base
    // se a e b sono uguali il loro MCD è il loro valore
    if(a == b)
        return a;

    // passo induttivo
    else{
        if(a > b)
            return MCD(a-b, b);
        else
            return MCD(a, b-a);
    }
}