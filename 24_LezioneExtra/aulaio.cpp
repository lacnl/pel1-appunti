// lezione 24 - 28 maggio 26

#include <iostream>
using namespace std;

// SMART POINTER

class Prova{//r6
    public: 
        Prova();
        ~Prova();
        void presentati() const;
    private:
        int x;
}

Prova::Prova(){//r13
    cout << "Costruttore chiamato" << endl;
}

Prova::~Prova(){//r17
    cout << "Distruttore chiamato" << endl;
}

void Prova::presentati() const{
    cout << "Hello World! << endl";
}

void foo1(const unique_ptr<Prova>& a){
    a->presentati;
}

void foo2( unique_ptr<Prova>& a){
    a->presentati;
}


/*int main(){//r21
    //Prova* a = new Prova;                         questo viene sostituito da 
    unique_ptr<Prova> p = make_unique<Prova>();     // make_unique va a distanziare un oggetto di tipo prova
        //
        {
            unique_ptr<Prova> p1 = p;                   // mi aspetto che p1 e p puntino allo stesso oggetto
        }                                             // quando si chiude lo scope e p1 muore il puntatore di "porta dietro" anche l'oggetto puntato
                                                        // p dopo non punta più a quello che puntava prima pk p1 muorendo l'ha eliminato, questo porta al segmetation fault
                                                        // non si può assegnare ad un unique pointer il valore di un altro unique pointer, altrimenti va in segmentatio fault
        //
   {
        unique_ptr<Prova> p1 = move(p);             // move sposta l'ownership da p a p1

        p1->presentati();
   }
   cout << "sta per finire il programma" << endl;
}*/

/*
int main(){
    unique_ptr<Prova> p = make_unique<Prova>();
    unique_ptr<Prova> p1 = make_unique<Prova>();
    p1 = std::move(p);

    cout << "Sta per finire il programma" << endl;
}*/

int main(){
    shared_ptr<Prova> p = make_shared<Prova>();
    {
        shared_ptr<Prova> p1 = make_shared<Prova>();
        p1 = p;
    }
    p->presentati();
    cout << "sta per finire il programma" << endl;
}


/*
RAI - Resaurce Analization is Inizialization



Per distruggere una lista con gli smart pointer basta mettere il primo puntatore al primo elemento a nullptr (pk chiama automaticamente la delete anche del resto)???
*/