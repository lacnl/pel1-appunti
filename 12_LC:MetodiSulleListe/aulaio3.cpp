// lezione 12 - 14 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

class List{
    public: 
        List();
        List(const List& s);
        ~List();

        void prepend(int x);
        void append(int x);

        void print() const;                         // il metodo lista riesce a stamapare senza modificare la lista
                                                    // si va a dire quali sono i metodi ch esi possono chiamare su const

        bool presente(int x) const;

        int stampa_posizione(int pos) const;

    private:
        struct Cella{
            int info;
            Cella* next;
        };

        Cella* head;

        void print_rec(Cella* pc) const;            // metodo che non si può chiamare da fuori
        void append_rec(Cella*& pc, int x);         // *& reference ad un puntatore

        bool presente_rec(Cella* pc, int x)const;

};

List::~List(){
    while(head != nullptr){
        Cella* pc = head;
        delete head;
        head = head->next;
        delete pc;
    }
    cout << "Distruttore di class" << endl;
}
// due costruttori per copia, uno di default ed uno per copia e due distruttori

List::List(){
    head = nullptr;
    cout << "Costruttore di default" << endl;
}

List::List(const List& s){                          // i paraemtri formali passati per reference non vengono distrutti
    Cella* pc = s.head;
    Cella* nc;
    head = nullptr;

    while(pc != nullptr){
        if(head == nullptr){                        // controlla se la lista è ancora vuota, altrimenti andrebbe in segmentation fault
            nc = new Cella;
            nc->info = pc->info;
            head = nc;                              // "per far agganciare head a nc"
        }
        else{
            nc -> next = new Cella;
            nc = nc -> next;
            nc -> info = pc -> info;
        }
        pc = pc -> next;
    }
    if(nc != nullptr){
        nc -> next = nullptr;
    }
    cout << "Costruttore per copia" << endl;
}

void List::print() const{
    /*
    Cella* pc = head;
    while (pc == nullptr){
        cout << pc -> info << endl;
        pc = pc -> next;
    }
    */
   print_rec(head);
}

// aggiuta
void List::print_rec(Cella* pc){                    // parametro che è il puntatore alla prima cella della lista
    // ipotesi induttiva: si sa stampare gli elementi di una lista dalla testa alla coda ma più corta di quella di partenza
    //  quindi stampo il primo elemento della lista e poi si chiede alla ricorsione di stampare tutti quelli che vengono dopo
    //  questa operazione non è legittima quando la lista è vuota perchè in tal caso non si ha nulla da stampare
    if(pc != nullptr){
        cout << pc->info << endl;
        print_rec(pc->next);
    }
}

void List::prepend(int x){
    Cella* nuova = new Cella;                       // chiama il costruttore
    nuova->info = x;
    nuova->next = head;
    head = nuova;
}

void List::append(int x){                           // funzione (iterattiva) pubblica che aggiunge un nuovo elemento in coda
                                                    // deve scorrere tutta la lista, arrivare all'ultimo elemento della lista (non a nullptr), che la identifico dal suo next che è nullptr
    /*
    if(head == nullptr){                            // si guarda se è lista vuota
        head = new Cella;
        head->info = x;
        head->next = nullptr;
    }
    else{
        Cella* curr = head;
        while(curr->next != nullptr){               // scorre la lista finchè non raggiunge l'ultima cella della lista
                                                    // non va in segmentation fault
            curr = curr->next;
        }
        curr->next = new Cella;                     // si attacca la nuova cella all'ultima della lista
        curr->next->info = x;
        curr->next->next = nullptr;
    }
        */
       append_rec(head, x);
}
// la soluzione iterativa è più efficiente

void List::append_rec(Cella*& l, int x){            // funzione privata
    // la ricorsione viene sviluppata sulla lungehzza della lista
    // ipotesi induttiva: si sa fare l'append di una lista più corta rispetto a quella di partenza
    //  nascondo la prima cella e chiamo la ricorsione su quello che rimane
    if(l != nullptr){
        append_rec(l->next, x);
    }
    else{
        l = new Cella;
        l->info = x;
        l->next = nullptr;
    }
}
/* quando si fa l'append sulla lista vuota si fa pc = new cella, cioè si sta modificando PC, ma in realtà non si vuole modificare la copia interna del PC,
 si vuole dire al chiamante che vi è stata allocata una nuova cella; per fare questo non si deve modificare una copia interna alla funzione del puntatore alla testa della lista,
 ma si deve andare a modificare la copia del parametro formale, perchè questo accada quel puntatore deve essere passato per reference e non per copia.
  Se si passasse il puntatore per copia (void List::append_rec(Cella* l, int x)) non farei niente perchè vado a modificare la copia locale della lista */

// dice se esiste o non esiste x dento alla lista
bool List::presente(int x) const{                   // il metodo presente non si aspetta che gli si vada a modificare il parametro, quidni si usa const (metodo const)
                                                    // ogni metodo che non va a modificare lo stato della lista è un metodo const, in modo da aver la possibilità di esser utilizzato in tutti quanti gli oggetti const reference 
    // test di proprietà universale o esistenziale? lo apriamo esistenziale ("il test esistenzialec ontrolla se c'è almento un elemento che rispetta la regola, il test universale controlla se la regola è rispettata da tutti")
    /*
    bool flag = false;                              // flag inizializzato a false
    Cella* pc = head;
    while(pc != nullptr && !(flag)){                // scorre elemento per elemento con puntatore pc e meccanismo di scorrimetno pc=pc->next
                                                    //  lo scorrimento si interrrompe quando il flag diventa true     
        flag = (pc->info == x);                     // per ogni elemento devo andare a testare se è quello che cerco oppure no, se è quello che cerco metto il flag a true, a false altrimenti
        pc = pc->next;
    }
    return flag;
    */
   return presente_rec(head, x);                    
   // un metodo const può chiamare solo altri metodi const
}
// funzione presente ricorsiova
bool List::presente_rec(Cella* pc, int x) const{            // Cella* pc senza reference perchè non si deve modificare la struttura della reference
    if(pc == nullptr)                                       // non si può fare quando la lista non ha nessun elemento perchè non si può controllare il primo elemento di una lista vuota perchè non esiste
        return false;
    else{                                                   // caso base: controllo il primo elemento della lista, se è quello che si sta cercando si ha finito
        return pc->info == x || presente_rec(pc->next, x);  // passo induttivo: se il primo elemento della lista non è quello che si sta cercando
                                                            //  si nasconde il primo elemento alla ricorsione (si chiama la ricorsione su pc->next) e si controlla se quello che si sta cercando è sul resto della lista
        // questo ordine delle condizioni dopo il return perchè tra i due test è più veloce testare pc->info == x, che se è true non si va a fare al chiamata ricorsiva (migliora le performance)
        // (se fosse stata una && e la prima condizione era falsa non serviva verificare la seconda)
        //  meccanismo: cortocircuitazione delle espressioni booleane
    }
}
/*
    * o *&
Domanda: Si deve modificare la struttura della lista o no?
    - Si. Se si deve modificare la struttura della lista serve la reference.
    - No. Se non si deve modificare la struttura della lista la reference non serve.

Sui tipi primitivi come puntatori, interi, double, .. non si ha un miglioramento dell'efficienza utilizzando le reference.
Un miglioramento dell'efficienza del codice si ha nei tipi strutturati come vector, lista e stringhe; con questi tipi evitare di fare la copia e fare la reference porta efettivamente ad un miglioramento.

Tutto il codice c++ fa un passaggio e diventa c. Ogni cosa che vediamo come reference e che interpretiamo con nomi alternativi alla fine diventa c e viene mappato con puntatori,
 quindi passare un intero o creare un puntatore dal punto di vista dell'efficienza del codice non fa differenza.
Nel caso in cui si ha un vettore di 10000 elementi, copiare fisicamente 10000 elementi oppure copiare un puntatore, copiare un puntatore è più efficente (un puntatore 8Byte 10000 elementi 40K in memoria).

Il compilatore è intelligente e se vede un passaggio per reference di un tipo primitivo non lo fa e lo sostituisce con un passaggio per copia.
*/

void List::stampax2(List& l) const{                 // no const List& l perchè riceve come parametro una const reference, ma poi si chiama un metodo, 
                                                    // la print, e il compilatore non sa se la print va a modificare lo stato di l, quindi bisogna dire che il metodo chiamato 
                                                    // non modifica la classe, per farlo si usa la const postfissa al nome della classe
                                                    // se non viene fatto il passaggio per reference non viene 
    l.print();
    l.print();
    //l.append(1);                                  // da errore perchè l'append non è un metodo const
}

int main(){
    List l;                                         // costruttore di default
    l.prepend(12);                                  // copy constructor dovuto alla lista l che vien epassata per copia
    l.prepend(25);
    //List l1 = l;
    stampax2(l);

    //l1.prepend(0);
    //l.print();
    //l1.print();
    return 0;
}                                                   // viene chiamato il distruttore del parametro formale l

/*
Nel vector si può fare insert ed aggiungere un elemento in testa al vettore ma questa operazione non ha complessità costante come con la prepend/push_front per le liste
 ma la complessità dell'insert non è costante, ovvero il numero di operazioni necessare cresce con la dimensione del vettore, perchè l'unico modo per aggiunger
 un elemento in testa del vettore è spostare in avanti gli altri elementi (es. se si hanno 100 elementi, bisogna spostarne in avanti 100 e poi aggiungere il nuovo davanti)

Nel caso in cui si ha un codice in cui si fa molte volte l'accesso diretto (es. ad un vettore di 1000 elementi si vuole accedere alla posizione 25 o alla posizione 723), con
 i vector quell'operazione si fa a tempo costante perchè il vector è memorizzato in maniera contigua dentro alla memoria, basta conoscere al prima cella del 
 vector, la dimensione dell'oggetto dentro al vector e si riesce a calcolare la posizione in cui si troverà l'elemento cercato.
 Mentre nelle liste si deve scorrere elemento per elemento fino ad arrivare alla posizione cercata, quindi l'operazione è a tempo lineare (ovvero cresce con la dimensione).

Quindi a seconda dell'utilizzo si utilizza un tipo piuttosto che un altro.
*/

void List::append(int x){                           // funzione (iterattiva) pubblica che aggiunge un nuovo elemento in coda
                                                    // deve scorrere tutta la lista, arrivare all'ultimo elemento della lista (non a nullptr), che la identifico dal suo next che è nullptr
    if(head == nullptr){                            // si guarda se è lista vuota
        Cella* nuova = new Cella;
        nuova->info = x;
        nuova->next = nullptr;
        head = nuova;
    }
    else{
        Cella* pc = head;
        while(pc->next != nullptr){               // scorre la lista finchè non raggiunge l'ultima cella della lista
                                                    // non va in segmentation fault
            pc = pc->next;
        }

        Cella* nuova = new Cella;
        pc->next = nuova;                     // si attacca la nuova cella all'ultima della lista
        nuova->info = x;
        nuova->next = nullptr;
    }
}

