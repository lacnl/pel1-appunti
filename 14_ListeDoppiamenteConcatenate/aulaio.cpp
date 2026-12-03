// lezione 14 - 21 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

class List{
    public:
        // versione n1
        // parametro passato per copia o per reference
        int& at(int pos);                   // ritorna la posizione della cella pos

        // versione n2 chaiamta nel caso in cui l'oggetto è una const reference
        // pametodo passato per const reference
        // const per valore di ritorno
        const int& at2(int pos) const;
}

int& List::at(int pos){                             // restituisce un int&(reference) e non un int, perchè la reference permette di avere un left value,
                                                    //  se fosse stato solo un intero, quello che restituisce la funzione è un valore e pertanto non lo potrei modificare perchè sarebbe un right value
                                                    // quindi per leggere e per scrivere fuori dal metodo at sul risultato di at bisogna passare il risultato come reference
    int i = 0;
    Cell* pc = head;
    while(i < pos && pc){
        i++;
        pc = pc->next;
    }
    assert(pc != nullptr);                          // nel caso in cui la posizione non esista nella lista, il pc diventa una nullptr, e in questo caso viene dato un errore di esecuzione

    return pc->info;
}
/* int& List::at(int pos) const 
Se si passa ad una funzione una lista per cost reference, generalmente, non si può chiamare il metodo at, perché il compilatore non ha modo di sapere se il metodo act modificherà o non modificherà la lista
 quindi quando si passa una lista per cost reference, su quell'oggetto si possono chiamare soltanto i metodi che sono dichiarati const. 
 Se si passa un oggetto by reference o per copia, si può chiamare la versione 1 del metodo at, ma se io passo un oggetto per cost reference, allora non posso chiamare la versione 1, perché la versione 1 
 non è un metodo const; quindi devo avere anche una versione in cui il metodo at sia un metodo cosnt, in questo modo posso chiamare l'act sia sul const reference che sulle altre, però se chiamo il metodo at
 su un oggetto const, non posso ritornare un int&, perché altrimenti, si andrebbe a modificare un oggetto che è una const reference
 Quindi, mettendo quel const int& come tipo di ritorno vieto, se utilizzate la act nel caso di un oggetto cost, di effettuare quell'assegnamento lì, quindi lo potete soltanto leggere

Restituisce un cost in modo tale che con un segnamento me lo posso modificare e dichiaro che il metodo act è un metodo cost contemporaneamente In questo modo, automaticamente il compilatore, se il metodo act 
viene chiamato su un oggetto non cost, chiamerà la versione 1, se viene chiamato su un oggetto cost, viene chiamato alla versione 2
*/

// ricorsiva
int& List::at_rec(Cell* h, int pos){
    // ipoptesi induttiva: posso individuare un elemento in qualsiasi posizione su una lista più corta di quello di partenza
    assert(h != nullptr);                           // se la lista è vuota non si ha nessun elemento da ritornare e quindi si da un errore con assert
    if(pos == 0)                                    // se pos = 0 con pos-1 si va in una posizione che non è valida
        return h->info;
    else
        return at_rec(h->next, pos-1);
}
/* es. Si ha una lista di 400 elementi, non si sa accedere alla posizione 82, però si sa accedere a qualsiasi posizione di una lista lunga al massimo
 399 elementi. Per risolvere il problema si nasconde il primo elemento ottenendo una lista un pò più corta; prima si voleva accedere alla posizione 82,
 posizone che ora nella lista accorciata è la posione 81, ovvero la nuovoa posizone diventa pos-1 */


/*
Da fare sia ricorsiva che iterattiva:
Cancellazione della posizione della lista
Eliminare tutti gli elementi pari di una lista
Eliminare tutti gli elementi della lista partendo dal primo finchè incontra il primo zero
*/
