#include"stack_vec.hpp"

#include<cassert>
#include<cassert>

// In un implementazione a vettore tutte le cose che vanno nello stack sono contigue l'una all'altra (i vector hanno allocazione contigua che garantisce l'accesso diretto)

using namespace std;

stack::stack(){                                      // costruttore di default
    // non serve scrivere nulla qui dentro perchè 
    //  quando nasce lo stack il c++ chiama automaticamente il costruttore del std::vector che crea un vettore vuoto
};

stack::stack(const stack& s){                       // costruttore di copia
    v = s.v;                                        // la deep copy è delegata al vector che alloca memoria e copia gli elementi uno a uno
}

// Niente distruttore
// non serve implementare ~stack() perchè quando l'oggetto stack muore nel main, il distruttore automatico di std::vector si occupa di liberare la memoria (Heap)

void stack::push(int x){
    v.push_back(x);                                 // aggiunge x alla fine del vector
}

void stack::pop(){
    assert(!v.empty());                             // l'assert deve scattare se è vuoto
    v.pop_back();                                   // rimuove x dalla fine del vector
}

int stack::top() const{
    assert(!v.empty);                               // controlla che v non sia vuoto
    return v.at(v.size() - 1);                      // ritorna l'ultimo elmento del vector
}

bool stack::isempty() const{
    return v.empty();                               // restituisce true se il vettore è vuoto, falso altrimenti
}

// completo???
/*
struct stack::Impl{
    int info;                                       // la struttura Impl è una
    Impl* next;                                     // cella di una lista
};

stack::stack(){
    pimpl = nullptr;
}

stack::stack(const stack& s){
    pimpl = nullptr;
    Impl* pc = s.pimpl;
    Impl* curr = pimpl;

    while(pc != nullptr){
        if(curr != nullptr){
            curr->next = new Impl;
            curr = curr->next;
            curr->info = pc->info;
            curr->next = nullptr;
        }
        else{
            pimpl = new Impl;
        }
    }
}
*/