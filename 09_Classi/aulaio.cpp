// lezione 9 - 31 marzo 26
#include <iostream>
#include <string>

using namespace std;

/* CLASSI 
tra stuct e classi cambia la visibilità di default, nel senso che nelle struct tutti i campi e le funzioni che dichiari sono per 
 default visibili all'esterno, mentre nelle classi per default sono non visibili all'esterno. 

Il comportamente dei metodi nelle possono dipendere dallo stato della struct su cui il metodo è stato chiamato
 quindi lo stesso metodo stampa può comportarsi in maniera diversa, e in questo caso lo fa, a seconda dello stato dell'oggetto associato a quella struct

Tutti i metodi della struct hanno accesso ai campi della struct senza doverli passare come parametro
*/

struct prova{
    // campi
    float x; 
    int y;
    string a;
    // stato dell'oggetto (?)
    // tutti i campi messi insieme sono lo stato della struct

    // metodi - funzioni dichiarate all'interno della stuct
    void stampa(){
        cout << "Hello world!" << a;
    }
}; 

/*
Quando si passa come parametro un oggetto di tipo prova, faccio la copia bit per bit dello stato della struct che è il parametro efettivo dentro al parametor formale

Le funzioni non vengono duplicate per ogni oggetto, le funzioni soon uniche e quando vengono eseguite la funzione sa su qual estato deve andare a lavorare
*/

int main()
{
    prova ogg;
    ogg.x = 3.14;
    prova o1, o2;           // sta allocando in memoria due struct con le stesse caratteristiche

    o1.x = 23.12;
    o2.x = 14.33;
    // le due x sono due oggetti distinti

    // stampa Hello world! con cout << "Hello world!";
    o1.stampa();

    o1.a = "Andrea";        // Andrea è associato all'oggetto o1
    o2.a = "Matteo";        // Matteo è associato all'oggetto o2

    // stampa Hello world! Andrea con cout << "Hello world!" << a;
    o1.stampa();            // chiamata del metodo stampa nell'oggetto o1
    o2.stampa();            // stampa Hello world! Matteo
    
    
    return 0;
}