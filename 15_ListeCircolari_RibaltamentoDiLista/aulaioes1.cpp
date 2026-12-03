// lezione 15 - 23 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
Funzione ricorsiva che cancella tutte le celle uguali consecutive lasciandonoe una soltanto uno della sequenza
    2 - 1 - 1 - 1 - 7 - 7 - 3 - 3 - 4 - 4 - 4 - 0 
    2 - 1 - 7 - 3 - 4 - 0
*/

void elimina_doppi(Cella*& l){                      // & perchè si sta modificando la struttura della lista
    // ipotesi induttiva: si è in grasiamo in grado di rimuovere le celle uguali consecutive su una lista un po' più corta rispetto a quella di partenza
    // caso base: lista vuota e lista con un elemento
    if(l != nullptr && l->next != nullptr){
        if(l->info == l->next->info){               // se l'elemento corrente è uguale a quello dopo
            Cella* pc = l->next;                    // crea un puntatore all'elemento sucessivo rispetto a quello corrente
            l->next = l->next->next;                // il puntatore della cella corrente alla cella sucessiva punta ell'elemento dopo l'elemento sucessivo
            delete pc;                              // elimina la seconda cella uguale (puntata da l->next)
            elimina_doppi(l);                       // chiamata ricorsiva
        }
        else
            elimina_doppi(l->next);                 // chiama la ricorsione sulla lista accorciata partendo dal secondo elemento
    }
}
/* per togliere la prima occorrenza al posto della seconda
 ...
    if(l->info == l->next->info){
        Cella* pc = l;
        l = l->next
        delete pc;
 ... */

// se fosse stata una lista doppiamente concatenata si sarebbe dovuto modificare anche il puntatore prev della cella l->next->next che è diverso da nullptr

// Le liste semplisi si prestano molto bene alla ricorsione, le liste doppiamente concatenate no