#include <iostream>
#include <string>

using namespace std;

/*
Coordinate polari
le coordiante polari mi dicono che in realtà quello che io voglio è la distanza del punto dall'origine, indicamente la chiamiamo M, e poi 
 l'angolo che viene formato con l'origine, chiamato alfa


la programmazione ad oggetti si prefigge come primo scopo quello di dire tu puoi rappresentare lo stato dell'oggetto come ti pare, perchè il 
 programmature che userà la tua struct non potrà accedere allo stato del tuo oggeto, potrà interagire con l'oggetto soltanto tramite alcuni metodi

Lo stato dell'oggetto è l'insieme degli attributi dell'oggetto / dei campi dell'oggetto 
*/

// class
struct punto{
    // alla parte privata non si può accedere 
    private:
        double x;
        double y;

    // alla parte pubblica si può accedere
    public: 
        void setx(double nx);
        void sety(double ny);
        void setm(double nm);           // si vuole cambiare il modulo dell'oggetto, si vuole mantenere lo stesso angolo
        void setalfa(double na);
        void stampa();
}; 

// per dicharare i metodi
void punto::setx(double nx)              // per dire che il metodo appartiene alla classe
{
    x = nx;
}

void punto::sety(double ny)
{
    y = ny;
}

void punto::setm(double nm)
{
    // ...
}

int main()
{
    // chi usa il main non ha idea se a contiene la rappresentazione dello stato cartesiana o la rappresentazione dello stato polare 
    //  perchè userà soltanto le chiamate ai metodi pubblici (principio di incapsulamento)
    punto a;
    a.setx(12);
    a.sety(33);
    a.setm(100);
    a.stampa();

    // a.x = 13;    da errore pk x è un campo privato (x è definita nella parte privata) e dunque non è possibile accedervi

    
    return 0;
}