#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
CLASSI CONTAINER
Classi che servono a immagazzinare dei dati secondo una determinata politica
*/

/* la class List è implementata anche nella standard library del c++, è templatizzata come i vector, ovvero può essere una lista di interi,
lista di double, ecc.. (std::list<int>, std::list<double>,..)
la libreria standard definisce dei metodi che possono essere chiamati dentro alla class list come insert, push_back, pop_back, push_front, pop_fornt 
    push_front (/prepend) che fa l'inserimento in testa di una lista (prende un nuovo elemento e lo insetisce al primo posto spingendo tutto il resto indietro)
     la complessità del metodo sta ad indicare quante operazioni vengono fatte per ottenere quel risultato
     la sua complessità è costante, ciò significa che comunque venga implementata quando si fa un aggiunta in testa alla lista, la quantità di 
      operazioni che si vanno a svolgere non dipende dalla lungehzza della lista
    push_back (/append) che fa l'inserimento in coda alla lista (prende un vuovo elemento e lo inserisce all'ultimo posto)
     la sua complessità non dipende dalla lunghezza della lista dato che non deve scorrere tutta la lista per mettere il nuovo elmento alla fine, 
     perchè ha sia un puntatore in testa(head) che un puntatore in coda(tail)
    pop_back rimuove l'elemento in coda
     ha il puntatore alla coda, non serve scorrere tutta la lista quindi la sua complessità è costante

La lista implementata con la standard library è doppiamente concatenata, ovvero ha sia un puntatore alla testa che uno alla coda e ogni cella sa chi le sta dietro e chi davanti
     Dato che ha sia un puntatore alla teste che uno alla coda, la lista implementata con la stadard library è doppiamente concatenata, ovvero c'è un puntatore alla cella
sucessiva ma anche un puntatore alla cella precedente
*/

class List{                                     // classe lista
    public: 
        List();                                 // constructor di default
        List(const List& s);                    // copy constructor

        void prepend(int x);                    // fa l'aggiunta in testa
        //void append(int x);                   // fa l'inserimento in coda
    /* per il momento la lista è un container che consente solo di aggiungere cose, non se ne possono rimuovere
    lista concatenata, ovvero ha un puntatorfe alla testa a cui si allacciano tot elementi
    posso fare la pirnt della lista
    c'è il construttore di default crea la lista vuota e c'è il copy constructor */
        void print();
        void stampa2(List l);

    private:
        struct Cella{
            int info;
            Cella* next;
        };

        Cella* head;
};
/* il mio oggetto lista sarà un puntatore alla testa di lista */

List::List(){                                   // costruttore di default
    head = nullptr;
    cout << "Costruttore di default" << endl;
}

List::List(const List& s){                      // copy constructor
                                                // i paraemtri formali passati per reference cosicchè non vengono distrutti
    Cella* pc = s.head;                         // pc è una copia del puntatore alla prima cella puntata
    Cella* nc;
    head = nullptr;

    while(pc != nullptr){                       // controllo che pc non sia arrivato alla fine della lista
                                                // r32
        // si deve scorrere la lista memorizzata dentro s e copiare elemento per elemento dentro la lista dell'oggetto che sto creando
        // copia la prima cella della lista di partenza
        if(head == nullptr){                    // se head == nullptr significa che è il primo elemento
                                                // "all'inizio della funzione nc è stato dichiarato solo con Cella* nc, ma nc non punta a nulla, quindi se si 
                                                //  provasse ad accedere al campo next che non esiste, il programma andrebbe in segmentation fault
                                                //  / se la lista è vuota il programam va in segmnetation fault"                               
            nc = new Cella;                     // istanzio una nuova cella
            // crea una copia della lista dentro all'oggetto che sto andando a creare
            // si deve distinguere la prima cella da tutte le altre celle, pk soltanto nella prima cella si va a modificare lo stato della classe che è head mentre in tutte le altre celle head non deve essere modificato 
            //  ci si accorge che è la prima cella pk si è definito head = nullptr e se head = nullptr, head sarà uguale a nuova cella e il contenuto info della cella allocata per head deve essere uguale a pc->info
            //   e poi mi tengo un puntatore nc che punta all'ultima cella che ho creato

            /*
            creare una copia della lista
            pc è un puntatore 
            s è il parametro formale, s sta in memoria dinamica
            devo creare un nuovo oggetto che deve essere una copia di s, il nuovo oggetto ha il suo puntatore che è il puntatore head, il copy costructor fa la shallow copy - metodo non vincente
            parto con la lista vuota, ho un puntatore chiamato pc, pc punta dove punta s.head e ho un altro puntatore nc che punta a nullptr
            */

            nc->info = pc->info;                // scorro
            head = nc;                          // nc ovvero l'ultima cella creata è uguale a head
        }
        else{
            nc->next = new Cella;
            nc = nc->next;
            nc->info = pc->info;
        }
        pc = pc->next;                           // scorrimento, pc->next porta avanti pc
        // pc parte dalla testa della lista di sne poi scorre tutta la lista perchè vede pc != nullptr
        // non si può scrorrere s.head pk il parametro formale è una const reference e pk se anche lo si facessi si andrebbe a distruggergli la lista
    }
    if(nc != nullptr){
        nc->next = nullptr;
    }
    cout << "Costruttore per copia" << endl;  // r48 (per prof)
}                                                // (tutte le variabili locali vengono distrutte, ma le variabili locali sono entrate nel pc e nc (s non viene distrutto perchè è un parametro passato per reference))

void List::print(){
    Cella* pc = head;
    while (pc != nullptr){      // while (pc == nullptr)
        cout << pc->info << endl;
        pc = pc->next;
    }
}

void List::prepend(int x){
    Cella* nuova = new Cella;
    nuova->info = x;
    nuova->next = head;
    head = nuova;
}

void List::stampa2(List l){
    l.print();
    l.print();
}

int main(){
    List l;                                     // chiamata al costruttore di default
    l.prepend(12);
    l.prepend(25);
    l.stampa2(l);                               // quando chiamo la funzione chiamo anche il construttore per copia
    l.print();

    List l1 = l;                                // copia di l in l1
    l1.prepend(0);                              // modifica di l1 con aggiunta di 0
    l.print();                                  // stampa 25 12
    l1.print();                                 // stampa 0 25 12
    // l e l1 sono due oggetti tra di loro indipendenti
    return 0;
}

// il programma genera garbage pk quando muore il parametro formale l, siccome è stato passato per copia andrebbe distrutto, ma questo programma non distrugge quella memoria dinamica allocatao per l e per tutti gli oggetti di tipo list