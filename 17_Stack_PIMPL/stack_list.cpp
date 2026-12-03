
// file sorgente
// contiene l'implementazione e la definizione dei nomi
// contiene l'implementazione dello stack basato su una lista semplice
// File che contiene l'implementazione dell'header stack_list.hpp che usa le liste

#include<cassert>                                   // si possono importare le lib dello standard c con in prefisso c

#include"stack_list.hpp"                            // il file viene cercato nella cartella corrente

// implementazione stack con le liste
// In un implementazione a liste tutte le cose che vanno nello stack non sono contigue l'una all'altra / gli elementi (nodi) dello stack non sono allocati in modo contiguo
//  i nodi vengono creati dinamicamente e sparsi nella memoria dinamica (Heap), per questo ogni cella deve contenere un puntatore al nodo ducessivo 

// costruttore
stack::stack(){
    head = nullptr;
}

stack::stack(const stack& s){                       // copy constructor con passaggio di parametri per deep copy
    head = nullptr;

    // se si va a scorrere s.head e non pc si va a dstruggere la lista al parametro formale (non si può mod pk si è promesso che è const)
    Cell* pc = s.head;                              // pc scorre la lista del parametro formale
                                                    // . e non -> pk si sta passando una reference a s, il parametro formale è una reference quindi lo tratto come un oggetto e non come un puntatore
                                                    //  l'op -> per deferenziare il puntatore e poi andare a prendere un campo all'interno dell'oggetto puntato dal puntatore
    Cell* curr = head;                              // curr serve a scorrere la lista che si sta creando - curr deve puntare sempre all'ultima cella creata
                                                    // head dichiarato nella class stack inizialmente contiene garbage, poi assume il valore di nullptr

    while(pc != nullptr){                           // scorre la lista del parametro formale - questa riga ci dice che sta avvenendo uno scorrimento di lista
        if(curr != nullptr){                        // se curr non punta a nullptr la lista non è vuota dunque si deve inserire un nodo sucessivo della lista
            // crea una nuova cella
            curr->next = new Cell;                  // si sta inserendo il primo nodo della lista o un sucessivo nodo della lista
            curr = curr->next;                      // curr punta all'ultima cella crata dalla lista
            curr->info = pc->info;
            //curr->next = nullptr;                 // inefficiente "ci sta ma si può fare anche appena dopo il ciclo while dato è solo l'ultimo el a puntare a nullptre e in questo modo curr->next viene sovrascritto diverse volte"
        }
        else{                                       // se curr punta a nullptr la lista è vuota dunque si deve inserire il primo nodo della lista - l'inserimento in testa è l'unico caso in cui si mod head
            // inserisce una cella in testa, in questo caso la prima cella della lista pk è il caso in cui la lista è vuota
            head = new Cell;
            //head->next = nullptr;                 // inefficiente "ci sta ma si può fare anche appena dopo il ciclo while dato è solo l'ultimo el a puntare a nullptr e in questo modo head->next verrà quasi sicuramente sovrascritto"
            head->info = pc->info;
            curr = head;                            // il nodo curr viene puntato da head
        }
        pc = pc->next;                              // anche questa riga ci dice che sta avvenendo uno scorrimento di lista
    }


    if(curr != nullptr)                             // se ho creato almento una cella nella lista
        curr->next = nullptr;                       //  il next dell'ultima cella deve andare a nullptr / non deve puntare a nulla
}

stack::~stack(){                                    // distruttore della lista      
    while(!isempty()){                              // scorre iterativamente la lista e 
        pop();                                      // distrugge cella per cella
    }
}

void stack::push(int x){                            // inserimento in testa
    Cell* nuova = new Cell;
    nuova->info = x;
    nuova->next = head;
    head = nuova;
}

void stack::pop(){                                  // rimuove in testa
    assert(head != nullptr);                        // se la condizione dell'assert è falsa l'esecuzione del programma viene interrotta e viene segnalata la condizione che è stata falsificata
                                                    // se il prog vuole accedere a head e head = nullptr (lista è vuota) il prog andrabbe in segmentation fault
    Cell* pc = head;    
    head = head->next;
    delete pc;
}

int stack::top() const{                             // legge e restituisce il valore della testa
    assert(head != nullptr);
    return head->info;
}

bool stack::isempty() const{
    return (head == nullptr);
}
