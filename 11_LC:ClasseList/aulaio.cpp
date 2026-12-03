// lezione 11 - 14 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Foo {
    public:
        Foo();                  // metodo: costruttore di default
        // il costruttore di default non ha nessun parametro

        Foo(const Foo& s);      // metodo: copy constructor
        // il copy constructor riceve come parametro una const reference della stessa classe che stiamo definendo
        //  fa una copia fisica del contenuto dello stato della classe
        /* se non definisco un copy costructor (laciando fare al c++ la shallow copy di default) e faccio un passaggio dei parametri per copia, 
            il programma va in segmentation fault 
            perchè nel momento in cui faccio la copia del parametro effettivo, quello che viene copiato fisicamente è l'indirizzo del puntatore
            Di conseguenza quando la funzione termina e il parametro formale perde lo scope, viene chiamato il suo distuttore che va a distruggere
            l'oggetto allocato dallo stesso puntatore e va in segmentation fault quando anche il parametro efettivo originale dovrà essere distrutto 
            e il suo distuttore cercherà di andare a libereare un'area di memoria che è già stata distrutta */
        // in questo caso la copy constructor fa la copia dell'oggetto puntato e non del puntatore (deep copy)
        //  (con la deep copy non viene copiato il puntatore ma viene copiato l'oggetto puntato)

        // sono constuttori, lo si nota dal fatto che hanno lo stesso nome della classe
        // i costuttori non ritornano nessun tipo


        Foo(int a);             // firma (/dichiarazione) del costuttore Foo che ha come parametro un intero

        ~Foo();                 // distruttore
        void print();
        void set(int a);
    
    private:
        int* x;
};

Foo::Foo(){                                                     // costruttore di default
    x = new int;                // constructor
    *x = 0;
    std::cout<<"Chiamato costruttore di default"<<std::endl;
}

Foo::Foo(const Foo& s)          // costruttore per copia copy constructor
{
    x = new int;
    *x = *(s.x);                // s.x è il campo x del oggetto s
                                //  s è il parametro formale, è nome del parametro
                                // s->x, l'operatore -> prima deferenzia l'identificatore e poi accede al campo
                                //  ma in questo caso s non è un puntatore, s è una const reference quindi non è possibile fare *s
                                // con *(s.x) dell'oggetto s prendo il campo x e poi vado a vedere cosa contiene deferenziando con asterisco
                                // x dichiarato privato però l'oggetto che sto definendo accede al campo x di s che è il parametro formale; la regola è quando io definisco lo stato privato
                                //  di una classe non è privato rispetto all'istanza è privato rispetto al tipo, vuol dire che qualsiasi oggetto di tipo Foo può accedere alla parte privata di qualsiasi
                                //  altro oggetto a patto che sia di tipo Foo, mentre un oggetto di un altro tipo non può accedere alla parte privata.
                                //  / fra di loro gli oggetti dello stesso tipo possono andare a lavorare sulla parte privata purchè appartengano alla stessa famiglia



    std::cout << "Copy constructor" << endl;
}

Foo::Foo(int a){                // definizione (/implementazione) del costruttore che ha come paramtro un intero
    x = new int;
    *x = a;
    std::cout << "Costruttore con parametro intero" << endl;
}

Foo::~Foo(){                    // distruttore
    std::cout << "Distruttore di classe con x = " << *x << std::endl;
    delete x;
}

void Foo::print() {
    std::cout << x << std::endl;
}

void Foo::set(int a) {
    *x = a;
}

void funzione(Foo a){
    a.print();
} 

Foo mia_funzione(const Foo& a){ // 
    return a;
}

int main()
{
    std::cout << "Inizio del programma" << std::endl;
    //Foo x;                    // chiama il copy constructor
    //funzione(x);

    Foo x = 12;                 // inizializza l'oggetto x, si crea l'oggetto e gli si dice qual'è il suo valore,
                                //  il c++ va a vedere se c'è un costruttore che consente di passare da intero a Foo
                                //  in questo caso il costruttore c'è ed è Foo(int a) e quindi si riesce a fare l'inizializzazione
                                // "il compilatore vede che si sta creando un Foo a sx e si sta danto un int a dx, dunque cerca dentro alla classe Foo 
                                //   se esiste un costruttore che accetta un int, lo trova (Foo(int a))"e lo usa per costruire x"
                                // questa è un'inizializzazione non un assegnamento
    //  nell'inizializzazione si crea in quel momento un oggetto e si dice qual è il valore iniziale di quell'oggetto, con questo meccanismo c'è il costruttore
    //   in questo caso non si ha la memoria e quindi bisogna inizializzarla
    //   l'oggetto su cui si sta andando a scrivere una copia non ha un prededente stato, ma lo si deve creare da zero
    //   il copy constructor viene chimato con l'inizializzazione
    //  nell'assegnazione si ha già un oggetto e gli si sta dando un nuovo stato che sostituisce quello che aveva prima
    //   in questo caso ho la memoria e devo cambiarla
    //   lo stato dell'oggetto a sinistra viene buttato via
    
    Foo y = x;                  // oggetto automatico
                                // "il compilatore vede che si sta creando un Foo a sx e gli si sta passando la variabile x, ma x è un oggetto di tipo Foo, 
                                //   quindi il c++ vece Foo a sx e Foo a dx, cerca un costuttore che penda un Foo come parametro e trova il copy constructor
                                //   (Foo(const Foo& s)) e lo chiama" 
    // Foo* y = new Foo(x);     // copy constructor             // oggetto dinamico, oggetto stanziato in memoria dinamica

    Foo z = mia_funzione(x);    // 

    std::cout << "Fine dle programma" << std::endl;

    return 0;
}
    /*
    SHALLOW COPY
                 x
                -----              ---------
     a          |  -|--------------|-> 127 |
                -----      |       ---------
                           |
                x          |
                -----      |
     b          |  -|-------
                -----

    x è un puntatore 
    a è un oggetto che ha un puntatore ad un intero (es 127) e indrizzo di memoria (es 0x00ffa45)
     lo stato di a è x (il puntatore)
    se si vuole fare una copia di a, per esempio si sta facendo un passaggio dei parametri per copia, il parametro formale si 
     chiama b, b ha il suo stato e ha un x; orea si deve copiare lo stato di a dentro a b, se non si fa nulla il c++ fa una shallow
     copy, ovvero va a vedere il valore contenuto in x, lo copia e lo metto dentro a x e punterà all'area di memoria dove sta il 127.
     Ora dentro lo stato di b c'è 127, quindi sembra che b sia una copia di a, ma b non è completamente indimpendente da a, ma c'è un problema
      di confluenza dei puntatori, cioè ci sono due puntatori uno appartenente ad a ed uno appartenente a b tutti e due che puntano allo stesso oggetto (127)
    Ma se si modifica l'oggetto puntato dal puntatore x di a viene automaticamente modificato anche l'oggetto puntato dal puntatore x di b
    E nel momento in cui viene chiamato il distruttore della classe b, il disturttore farà la delete dell'oggetto puntato anche da a, ovvero l'oggetto 127 viene distrutto
     e se poi si prova ad riaccedere a quell'elemento (127) si va in segmentation fault o si va ad accedere ad un area di memoria che non è stata riservata
    La shallow copy va bene nel caso in cui lo stato di una classe è un vettore (non un puntatore ad un vettore) perchè quando fa il copia dello stato della classe andrà a 
     chiamare il copy constructor definito del vector ricorsivamente

    DEEP COPY
                x
                -----              ---------
     a          |  -|--------------|-> 127 |
                -----              ---------
                x
                -----              ---------
     b          |  -|--------------|->     |
                -----              ---------
    e poi tramite il copy constructor
                x
                -----              ---------
     a          |  -|--------------|-> 127 |
                -----              ----|----
                x                      |
                -----              ----↓----
     b          |  -|--------------|-> 127 |
                -----              ---------

    Per copiare l'oggetto puntato e non il puntatore
    Il campo x della classe sarà 0x00ab54f
    Diversamente dalla shallow copy con la deep copy modificando l'oggetto della classe di b non is modifica anche l'oggetto della classe di a
    Se non si ridefinisce il copy costructor il c++ implementa ocme semantica di defult la shallow copy  
    La deep copy si usa specialmente quando si hanno dei puntatori dentro allo stato della classe
    */