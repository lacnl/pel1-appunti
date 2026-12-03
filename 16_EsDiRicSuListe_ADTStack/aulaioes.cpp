// lezione 16 - 28 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Cella{
    int info;
    Cella* next;
}

// funzione che cancella dalla fine della lista che cancella gli ultimi n elementi della lista e ritorna quanti ne è effettivamente riuscita a cancellare
/*
    l   2 - 7 - 9 - 15 - 13 - 8
    n   4
        2 - 7
*/

/* Per risolvere il problema iterativamente bisognerebbe cancellare un elemento alla volta, partendo dall'ultimo, cancellandolo e tornando indietro al 
penultimo, ma con la lista semplice non si può tornare indietro quindi questa soluzione non funziona

Un altra soluzione potrebbe essere fare una passata per contare la lunghezza della lista, calcolare il numero di elementi da lasciare e cancellare gli elementi
partendo dal i-esimo elemento, ma questa soluzione richiede due passate delle lista

Un altra soluzione potrebbe essere fare una n passate della lista per cancellare l'ultimo elemento partendo ogni volta dal primo, ma la complessita di questa 
soluzione è la lungezza della lisa moltiplicata per il numero degli elementi che si volgiono cancellare*/

/* 
Dato che si hanno due parametri, la ricorsione si deve basare o sul parametro n o sul parametro l

se si fa la ricorsione sulla lunghezza della lista
 ipotesi induttiva: la ricostione sa calcolare un numero arbitrario di elementi dal fondo della lista la cui lunghezza è più corta di l. 
 Ritorna il numero di elementi effettivamente cancellati.
 questa soluzione richiede soltanto una passata della lista
*/
int elimina_fine(Cella*& l, int n){
    // casi base
    if(l == nullptr || n <= 0)                      // n <= 0 serve solo ad evitare di scrorrere la lista se non serve, ma il programma sarebbe stato corretto comunque
        return 0;
    // passo induttivo
    else{
        int k = elimina_fine(l->next, n);           // per fare la ricorsione sulla lunghezza della lista si nasconde la prima cella della lista
        if(k < n){                                  // se le celle cancellate sono di meno delle celle da cancellare
            delete l;                               //  si cancella la cella corrente
                                                    // ! la delete non mette il puntatore a nullptr !
            l = nullptr;                            //  quindi bisogna farlo manualmente
            return k + 1;                           // k celle cancellate dalla ricorsione più una fatta da noi manualmente (la +1 è la cella cancellata in testa alla lista)
        }
        else
            return n;                               // restituisce il numero di celle che ha eliminato
    }
}

/* Se la funzione fosse dichiarata void, non si potrebbe più sapere quante celle ha cancellato la ricorsione, di conseguenza al ritorno della chiamata ricorsiva, non
si può sapere se si deve cancellare la cella corrente oppure no.
La soluzione al problema potrebbe essere passare la n per reference, in modo tale che si comporti come un contatore condiviso tra tutti i frame della ricorsione
 che scala verso lo zero man mano che si cancella */
void elimina_fine_v2(Cella*& l, int& n){
    // ipotesi induttiva: riesco a cancellare un numero arbitrario di celle di lista più corta rispetto ad l
    if(l != nullptr && n > 0){                                                                  // incontra questo
        elimina_fine_v2(l->next, n);                // la ricorsione scenede fino all'ultimo el
        if(n > 0){                                                                                                 // risale da qui
            delete l;
            l = nullptr;
            n--;
        }
    }
}


/* 
 Se si fa la ricosione su n
  (ipotesi induttiva - quello che la ricorsione sa fare per voi)
  ipotesi induttiva: sono in grado di eliminare al massimo n-1 elementi nella lista di lunghezza qualsiasi e la funzione ritorna quanti sono stati effettivamente rimossi
  questa soluzione ha una complessità molto alta, vicina all'n*n
*/ 
int elimina_fine_sum(Cella*& l, int n){
    // casi base
    if(l == nullptr || n <= 0){                                                     // incontra il caso base
        return 0;                                                                   //  e ritorna 0
    }

    // passo induttivo
    else{
        int k = elimina_fine_sum(l, n-1);           // la ricorsione scende fin qui                             // e poi risale da qui

        if(k < n && l != nullptr){
            if(l->next == nullptr){
                delete l;
                l = nullptr;
            }
            else{
                Cella* pc = l;
                while(pc->next->next != nullptr){
                    pc = pc->next;
                }
                delete pc->next;
                pc->next = nullptr;
            }
            return k + 1;
        }
        return k;
    }
}