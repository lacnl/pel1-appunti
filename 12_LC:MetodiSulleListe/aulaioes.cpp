#include <iostream>
#include <vector>
#include <string>

using namespace std;

// stampa l'elemento che si trova in posizioen pos
//  se l'elemento in posizione pos non esiste stampa: non esiste

class List{
    public: 
        List();
        List(const List& s);
        ~List();

        void prepend(int x);
        void append(int x);

        void print() const;

        bool presente(int x) const;

        int stampa_posizione(int pos) const;

    private:
        struct Cella{
            int info;
            Cella* next;
        };

        Cella* head;

        void print_rec(Cella* pc) const;
        bool append_rec(Cella*& pc, int x);

        bool presente_rec(Cella* pc, int x) const;

};

List::~List(){
    while(head != nullptr){
        Cella* pc = head;
        head = head->next;                          // si sposta in avanti
        delete pc;                                  // elimina la vecchia cella
    }
    cout << "Distruttore di classe" << endl;
}

List::List(){
    head = nullptr;
    cout << "Costruttore di default" << endl;
}

List::List(const List& s){
    Cella* pc = s.head;
    Cella* nc;
    head = nullptr;

    while(pc != nullptr){
        if(head == nullptr){
            nc = new Cella;
            nc->info = pc->info;
            head = nc;
        }
        else{
            nc->next = new Cella;
            nc = nc->next;
            nc->info = pc->info;
        }
        pc = pc->next;
    }
    if(nc != nullptr){
        nc->next = nullptr;
    }
    cout << "Costruttore per copia" << endl;
}

void List::print() const{
   print_rec(head);
}

void List::print_rec(Cella* pc) const{
    if(pc != nullptr){
        cout << pc->info << endl;
        print_rec(pc->next);
    }
}

void List::prepend(int x){
    Cella* nuova = new Cella;
    nuova->info = x;
    nuova->next = head;
    head = nuova;
}

void List::append(int x){
       append_rec(head, x);
}

bool List::append_rec(Cella*& l, int x){
    if(l != nullptr){
        append_rec(l->next, x);
    }
    else{
        l = new Cella;
        l->info = x;
        l->next = nullptr;
    }
}

bool List::presente(int x) const{
   return presente_rec(head, x);
}

bool List::presente_rec(Cella* pc, int x) const{
    if(pc == nullptr)
        return false;
    else{
        return pc->info == x || presente_rec(pc->next, x);
    }
}

void stampa2(List& l){
    l.print();
    l.print();
}

int main(){
    List l;
    l.prepend(12);
    l.prepend(25);

    stampa2(l);

    return 0;
}