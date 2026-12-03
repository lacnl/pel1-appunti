// lezione 18 - 7 maggio 26 + lezione 19 - 12 maggio 26

#include <iostream>
#include <vector>
#include <string>
#include <cassert>

/* 
LISTE
Nella LISTA SEMPLICE (si ha solo un puntatore alla testa) le operazioni in TESTA hanno costo COSTANTE, le operazioni in CODA hanno costo LINEARE 
 (pk non sapendo dove finisce la lista, si deve partire da head e scorrere tutti i nodi uno per uno, con il while, finchè non si trova l'ultimo).
Nella LISTA SEMPLICE CON PUNTATORE ALLA CODA (si aggiunge al ptr head un putnatore che traccia l'ultimo elemento tail o last) le operazioni in TESTA
 hanno costo COSTANTE, l'inserimento in CODA ha costo COSTANTE (tail->next = new_cella e aggiornamento tail) e la rimozione in coda ha costo 
 LINEARE (pk next punta all'ultimo nodo, ma affichè next punti al penultimo nodo non si può tornare indietro da ultimo a penultimo, si deve ripartire
 dalla testa e scorrere tutta la lista).
Nella LISTA DOPPIAMENTE CONCATENATA (ogni nodo ha un ptr next (avanti) e un ptr prev (indietro)) tutte le operazioni hanno costo COSTANTE.

VETTORI
Nel VETTORE le operazioni in TESTA hanno costo LINEARE (pk bisogna spostare tutti gli altri elementi), le operazioni in CODA hanno costo COSTANTE
Nel VETTORE CIRCOLARE tutte le operzazioni hanno costo COSTANTE

QUEUE
Nelle queue si deve avere un puntatore alla prima cella della lista e uno all'ultima cella della lista la enqueue deve essere mappata per aggiungere in 
coda mentre la dequeue deve rimuovere in testa, 
altrimenti con la dequeue rimuovendo l'ultimo elemnto della lista, l suo puntatore alla cella sucessiva dovrebbe venir aggiornato tirandolo indietro di uno.

Costo costante - non dipende dalla dimensione / non dipende dal numero di elementi
Costo lineare - dipende dalla dimensione / dipende dal numero di elementi

Le code / queue vengono gestite con le liste (liste concatenate) pk le operazioni di inerimetno e prelievo vengono fatte in tempo costanten
o con i vettori utilizzando due indici ovvero last che salva l'indice dell'elemento più vecchio inserito e next che salva la prossima posizione libera //???

Si usa il vettore perche perché garantisce la contiguità che è garantita dal fatto che si ha l'accesso diretto
Le liste, invece, posizionano i nodi "in giro per la memoria", il che significa non avere efficienza nell'accesso spaziale.
Tuttavia, aggiungere in testa o togliere in coda a un vettore richiede lo spostamento degli elementi in tempo lineare. 
 */

using namespace std;

/*
CODE / QUEUE
Strutture dati con ordine si inserimento e prelievo FIFO
First In First Out (FIFO)

enqueue(7)              7
enqueue(12)             7 12
dequeue()               12
enqueue(14)             12 14
dequeue()               14

Ogni volta che si estrae, si estrae dalla coda l'elemento che sta dentro da più tempo
*/


class Queue{
    public:
        Queue();
        //Queue(const Queue& c);                    // la copy constructor deve avere la const reference come parametro e non il passaggio per copia
                                                    // pk il parametro formale non deve essere modificato, passaggio per refernce pk si sta definendo
                                                    // una struttura per copia 
                                                    // / reference pk non si vuole copiare l'oggetto, const pk non si vuole modificare il parametro formale  
        ~Queue();

        void enqueue(int x);
        void dequeue();

        int head() const;                           // qui il const significa che non si modifica la struttura dati / non is modifica lo stato dell?oggetto
                                                    // / la chiamata che si sta facendo è idempotente
        //int first() const;
        bool is_empty() const;
    
    private:
        vector<int> v[100];
        int next, last, elem;
};

/* Quando si fanno le code con i vector teniamo il vettore con un indice che indica il prossimo elemento da rimuovere ovvero quello che è dentro da più tempo (last)*/

Queue::Queue(){//Queue::Queue() : v(100)            // Costruttore: inizializza direttamente le variabili della classe
    next = 0;                                       // next e l'indice della prossima posizione libera del vettore
                                                    //  next è sempre più grande di last pk usiamo l'aritmetica modulare
    last = 0;                                       // last è l'indice dell'elemento più vecchio nel vettore
    // Coda vuota: se next e last sono uguali la coda è vuota
    // Coda con n elementi (es vector grande 4, con esatamente 4 elementi nella queue): last e next sono uguali
    elem = 0;
}
/*      ---------------------------------
        |   |   |___|___|___|___|   |   |
        ----------↑---------------↑------
                last             next

        ---------------------------------
        |___|___|   |   |   |   |___|___|
        ----------↑---------------↑------
                next            last
        (se si usasse un vettore normale senza la logica circolare (resto della divisione), i due indici next (dove si inserice) e last (dove si preleva) potrebbero solo crescere ed andare avanti
        facendo avanzare gli indici senza mai usare il modulo gli indici andranno avanti all'infinito e next non tornerebbe mai alla casella 0 ma raggiungendo la fine dello spazio disponibile, magari
        avendo ancora delle caselle libere a inizio della coda (se si sono fatte delle dequeue che prelevano dalla testa))
        (Si abbia un vettore grande quanto si vuole e nel vettore, nello stampo dell'oggetto ci si mette l'indice del primo elemento contenuto nella queue e l'indice dell'ultimo elemento che ho inserito. 
        Quando si fa la dequeue ci si segna da qualche parte che il pirmo elemento della coda ovvero il più vecchio non se ne sta in posizione zero del vector ma sta in posizione uno e quindi si ha datto 
        la dequeue in tempo costante. Poi devo fare un altra dequeue e si toglie il 12, si prende il prelievo e si va avanti di uno, poi facccio una enqueue, si prendo il 4 e si sposta avanti, ecc
        Quella porzione si sposta verso dx, il vector si ingrandirà lasciando indietro molto spazio non utilizzato. Quando il limite dx raggiunge la fine del vettore, si sa che all'inizio del vettore c'è 
        dello spazio non utilizzato, quindi invece di prendere l'indice di dove si deve andare a fare l'inserimento e di tirarlo avanti di uno dove non ci sarà spazio, lo si prende e lo si riporta all'inizio)

        ---------------------------------
        |   |   |   |   |   |   |   |   |               coda vuota
        ---------↑-↑---------------------
            next |
                last

                next
                |
        ----------↓------
        |___|___|___|___|                               coda piena 
        ----------↑------
        0   1    2|  3
                last

Problema: Con questa codifica non si riesce non si riesce a distinguere se la coda è piena o vuota, pk entrambe la modifica hanno la stessa coppia di last e next (last = next).
Soluzione 1: Se si ha un vector di n elementi, la queue ne può contenere al massimo n - 1 e poi è considerata satura.
Soluzione 2: Si utilizza uno stato, stato inizializzato con un intero, per contare quanti elementi ci sono dentro alla coda (sol più efficiente pk se ho tipi non int dentro la coda spreco mem). */

Queue::~Queue(){
    // non serve fare nulla, il vector si distrugge da solo. 
    //(vector è una classe scritta dai cratori del c++ e al suo interno ha già un suo distruttore; quando la Queue viene distrutta viene chiamato anche il distruttore del vector)
}

void Queue::enqueue(int x){
    if(elem < 100){                                 // per fare il "giro" (Coda Circolare), se si arriva a elem 99, (99+1)%100 fa 0, si ritorna all'inizio
        v.at(next) = x;
        next = (next+1) % 100;
        elem++;
    }
    else{
        // gestisce l'allungamento del vettore
        // coda piena, non si può fare nulla o si può ridimensionare il vettore
        cout << "Errore: coda piena!" << endl;
    }
}

void Queue::dequeue(){
    if(elem > 0){
        last = (last + 1) % 100;
        elem--;
    }
}

int Queue::head() const{
    assert(elem > 0);                               // se elem > 0, sicuramente la coda non è vuota
    return v.at(last);
}

bool Queue::is_empty() const{
    return (elem == 0);
}


/* REFERENCE E METODO AT()
L'accesso tramite la funzione at() della libreria standard restituisce una reference all'oggetto, non una copia.
Questo è utile perché permette al chiamante di modificare direttamente l'elemento nel vettore.
Se si ha metodi const (il metodo promette di non modificare lo stato della coda), non può restituire una reference normale, perché altrimenti chi 
chiama la funzione potrebbe usare quella reference per modificare i dati interni, violando la promessa del const.
Se si vuole restituire una reference per evitare copie inutili, ma si vuole mantenere il metodo const, si deve restituire una const reference (es const int&)
(le const reference sono utili quando si restituiscono oggetti molto grandi (es puntatori) (per risparmiare mem e tempo di copia). Sui tipi primitivi il vantaggio è minimo) */