// lezione 13 - 16 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
OVERLOADING DEGLI OPERATORI
List a, b, c;

// l'operatore ha significato diverso sulla base dell'oggetto su cui opera

c = a + b;                                          // c è la concatenazione della lista a con la lista b, a e b non vengono modificate

a == b;                                             // significa che gli elementi sono uguali e nello stesso ordine oppure sono uguali ma non necessariamente 
                                                    //  nello stesso ordine sta a noi implementare la semantica

c = a;                                              // c.operator=(a), vuol dire chiamare l'operatore di assegnamento sull oggetto c passandogli come parametro l'oggetoo a
                                                    //  l'oggetto su cui viene chiamato l'operatore di assegnamento è c
c = a = b;                                          // c.operator=(a.operator=(b))
                                                    //  si legge da dx quindi prima si fa a = b e poi il risultato viene copiato dentro a c
// l'operatore di assegnamento deve distruggere il contenuto della lista
*/

const List& List::operator=(const List& s){         // const List& List è un tipo di ritorno
                                                    // operator= è un operatore
                                                    // const List& s è una const reference
                                                    // const List& è il tipo
                                                    // l'oggetto su cui è chiamato è 
    if(this != &s){                                 // nel caso in cui a=a, s sarebbe lo stesso oggetto di this, e quando si va a disrtuggere quello che sta a sx dell'assegnamento
                                                    //  sto distruggendo anche quello che c'è a dx dell'assegnamento -> l'argoritmo non funziona nel caso di autoassegnamento 
                                                    //  -> si mette una protezione all'autoassegnamento, ovvero si controlla che l'utente non stia facendo l'autoassegnamento (a=a)
                                                    //  ovvero si controlla se gli oggetti hanno lo stesso indirizzo di memoria (this != &s)
                                                    // "il pericolo dell'autoassegnamento è che l'op. = distrugge quello che c'è a sx, ma se quello che sta a sx è lo stesso di quello
                                                    //   che sta a dx, li si sta distruggento entrambi e nel momento in cui si vuole fare la copia ci si trova la lista vuota invece di
                                                    //   trovare il contenuto di a=a"
        Cella* pc;
        while(head != nullptr){
            pc = head;
            head = head->next;
            delete pc;
        }
        Cella* pcs = s.head;
        while(pc != nullptr){
            if(!head){
                head = new Cella;
                head->info = pcs->info;
                pc = head;
            }
            else{
                pc->next = new Cella;
                pc = pc->next;
                pc->info = pcs->info;
            }
            pcs = pcs->next;
        }
        if(head)
            pc->next = nullptr;
    }
    
    return *this;                               // this è un puntatore che punta all'oggetto che sta eseguendo il metodo
                                                // this è puntatore, *this è l'oggetto
                                                // deve ritronare se stesso
                                                // deve ritornare un tipo list
                                                // this è una paraola chiave che identifica l'oggetto che sta eseguendo il metodo
// il metodo non ritorna una List*, mentre this ha tipo List*, il metodo restituisce un oggetto list, quindi se this ha tipo List* devo restituire *this per defernziare il puntatore

// alla lista si può assegnare un vector
// Si può assegnare alla lista qualsiasi cosa porchè si sappia creare una semantica per trasformare l'oggetto che sta a dx nell'oggetto che sta a sx
//  es: assegnare ad una lista un intero: si crea una lista che contiene solo quell'intero
}