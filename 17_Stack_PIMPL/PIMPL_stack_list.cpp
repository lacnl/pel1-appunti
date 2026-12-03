#include <cassert>
#include <iostream>

// Impl è la singola cella della lista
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
            pimpl->info = pc->info;
            pimpl->next = nullptr;
            curr = pimpl;
        }
        pc = pc->next;
    }
}

stack::~stack() {
    // Distrugge cella per cella scorrendo la lista
    while (pimpl != nullptr) {
        Impl* pc = pimpl;
        pimpl = pimpl->next;
        delete pc;
    }
}

void stack::push(int x) {
    Impl* nuova = new Impl;
    nuova->info = x;
    nuova->next = pimpl;
    pimpl = nuova;
}

void stack::pop() {
    assert(pimpl != nullptr); // Se fallisce, lo stack è vuoto
    Impl* pc = pimpl;
    pimpl = pimpl->next;
    delete pc;
}

int stack::top() const {
    assert(pimpl != nullptr);
    return pimpl->info;
}

bool stack::isempty() const {
    return (pimpl == nullptr);
}





























// no zio pera
stack::stack(){
    pimpl = nullptr;
    std::cout << "Fatto uno stack a liste" << std::endl;
}

stack::~stack(){
    while(pimpl != nullptr){
        Impl* pc = pimpl;
        pimpl = pimpl->next;
        delete pc;
    }
    std::cout << "Fatto uno stack a liste" << std::endl;???
}
