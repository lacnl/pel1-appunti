#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Avendo una lista semplice si vuole implementare un metodo che scambi celle della lista due a due, se il numero di elementi è dispari l'ultimo elemento non si scambia
//  si sbambiano i puntatori, non i valori
void List::swap_rec(Cella*& l){                     // reference al puntatore cella, perchè si volgiono scambiare i puntatori e non i valori
    // ipotesi induttiva: riesco a fare lo scambio su tutte le liste più corte di quella di partenza
    // caso base: lista vuota e lista con un solo elemento
    if(l != nullptr && l->next != nullptr){
        Cell*pc = l;                                // pc punta alla stessa cella che punta l
        l = l->next;                                // sposta l avanti di uno
        pc->next = l->next;
        l->next = pc;
        swap_rec(pc->next);
    }
}