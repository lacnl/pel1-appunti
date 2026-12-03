#include"stack.hpp"

#include<vector>
#include<cassert>
#include<iostream>

// File che contiene l'implementazione di tutti i metodi dichiarati dentro stack.hpp però l'implementazione è fatta con vector della standard library

// Il template sistem viene risolto in fase di compilazione, quindi le classi templetizzate non possono essere trattate con il pimpl

/*
Idioma PIMPL (Pointer to Implementation)
Oggetto / tipo che ha dimensione sempre uguale indipendentemente dai suoi dettagli.
Lo stato è un puntatore a una struttura
 Nel idioma pimpl per nascondere la parte privata della classe si dice che la parte privata della classe è costituita da 
 un unico puntatore ad una struttura che si chiama Impl (sta per implementazione).
*/

// (La dimensione del puntatore è indipendente dall'oggetto puntato)

using namespace std;

struct stack::Impl{                                 // Definizione di Impl
    vector<int> v;                                  // Impl è una struttura che contiene al suo interno un oggetto di tipo vector
};

stack::stack(){                                     // Costruttore
    // La memoria dinamica è gestita in automatico dal vector, ma poichè la struttura Impl viene creata dinamicamente tramite una new, si deve definire necessariamente un distruttore che faccia la delete di pimpl (per evitare memory leak)
    pimpl = new Impl;
    std::cout << "Costruito uno stack a vettore" << std::endl;
}

stack::stack(const stack& s){
    pimpl = new Impl;
    pimpl->v = (s.pimpl)->v;                        // copia profona delegata al vector?
}

stack::~stack(){                                    // Distruttore per liberare l'idioma PIMPL
    delete pimpl;
    std::cout << "Distrutto uno stack a vettore" << std::endl;
}

void stack::push(int x){
    pimpl->v.push_back(x);                          // dice che v appartiene a pimpl?
}

void stack::pop(){
    assert(pimpl != nullptr && !(pimpl->v.empty())); // pimpl non deve essere nullo e il vettore non deve essere vuoto
    pimpl->v.pop_back();
}

int stack::top() const{                            
    assert(pimpl != nullptr && !(pimpl->v.empty()));
    //return pimpl->v.back();                       // restituisce l'ultimo el del vettore
    return pimpl->v.at(pimpl->v.size() - 1);        // restituisce l'ultimo el del vettore
}

bool stack::isempty() const{
    assert(pimpl != nullptr);                       // controlla che pimpl non sia nullo
    return pimpl->v.empty();                        // restituisce vero se v è vuoto, falso altrimenti
}
