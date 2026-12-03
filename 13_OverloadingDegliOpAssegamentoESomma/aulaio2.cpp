#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
OPERATORRE SOMMA
b + c                                               // chiama il metodo + sull'oggetto b passandogli c come parametro
b.operator+(c)
*/

// crea una lista che contiene gli elementi di entrambe le liste, senza modificare le originali 
List List::operator+(const List& l)const{           // const messo come suffisso per il metodo sta ad indicare che l'oggetto che esegue il metodo, non sarà modificato dall'esecuzione del metodo
                                                    // const List& l)const garantisce che b non venga modificato
    List res = *this;                               // crea una nuova lista
    Cella*pc = l.head;                              // puntatore per scorrere la lista c
    while(pc){
        res.append(pc->info);                       // res.append pk l'append è riferita a res
        pc = pc->next;
    }

    return res;                                     // su res chiama il copy constructor
                                                    // il tipo di ritorno deve essere una lista
                                                    // se res sta per morire e si vuole creare una sua copia non serve copiarlo tutto veramente, ma la copia che si va a 
                                                    //  creare va a rubare lo stato di res e res morirà per finta, perchè in realtà la copia si è presa lo stato di res
                                                    //  e quando verrà chiamato un distruttore su rest, il distruttore di rest non distruggerà nulla. (move semantic)

}
/* 
MOVE SEMANTIC
se creo qualcosa che poi deve morire, gli rubo lo stato e poi faccio morire quella cosa
serve ad evitare ad evitare di copiare un oggetto

a = b + c;                                          // b+c crea un oggetto temporaneo res, quest'oggetto temporaneo si accorge che l'op. + aveva una variabile che stava per morire
                                                    //  per mettere l'oggetto temporaneo dentro a non è una copia perchè l'oggetto temporaneo va a morire

a = b + 5;                                          // voglio aggiungere 5 come ultimo elemento della lista, quindi a deve essere una copia di b più 5 aggiunto alla fine
                                                    // per farlo basta dichiarare il metodo List List::operator+(const int n)const che cra uan copia di se stesso e poi fa l'appent dell'intero
                                                    // si sta chiamando l'operator somma su b che è una classe

a = 5 + b                                           // si sta chiamando l'operatore somma sul 5, ma l'operator class non può essere chiamato su un intero (tipo primitivo) e non una classe 
                                                    //  e quindi non si è in grado di ridefinire l'operator somma
                                                    // per risolvere questo probelma la classe b può definire delle funzioni frien della classe ma che non appartengono alla classe
                                                    //  friend della classe significa che possono accedere alla parte privata della classe
*/