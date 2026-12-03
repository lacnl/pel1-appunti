// lezione 14 - 21 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
LISTE DOUBLY LINKED
         ------                                                  ------
    head |   -|------|                                      |----|-   | tail
         ------      |                                      |    ------
                     |                                      |
                   --|------------    ---------------    ---|-----------
        nullptr <--|-  |     |  <|----|-  |     |  <|----|-  |     |   |
                   |   |     |  -|----|>  |     |  -|----|>  |     |  -|----> nullptr
                   ---------------    ---------------    ---------------        
                   prev       next

Ciascuna cella contiene due puntatori, un puntatore che chiamiamo prev e un puntatore che chiamiamo next
Normalmente si terrà sia un puntatore head sia un puntatore tail
    head è il puntatore alla prima cella della lista
    tail è il puntatore all'ultima cella della lista
    (quindi la lista si può scorrere sia da sx a dx che da dx a sx)

I svantaggi delle liste doppiamente concatenare sono lo spazio, perchè ad esempio per ogni intero si dalvano due puntatori, uno alla cella sucessiva ed uno alla cella precedente

Le operazioni di inserimento e di rimozine in testa o in coda hanno tempo costante.
L'operazione di accesso ad un elemento in una specifica posizione di una lista avviene in tempo lineare poiche per accedere alla n-esima posizione bisogna partire dalla testa e
 scorrere tutti i nodi uno ad uno usando un ciclo e facendo fisicamente n salti per raggiungere l'n-esimo elemento.
*/

class ListDL{
    public:
        ListDL();                                   // costruttore di default che creerà la lista vuota
        ListDL(const ListDL&);                      // copy constructor

        void prepend(int n);
        void append(int n);
        void print() const;
        int& at(int pos);
        const int& at(int pos) const;

        void remove(int pos);               // posto giusto della remove??

        void delete(int pos);                       // delete

    private:
        struct Cella{
            int info;
            Cella* next;                            // puntatore next
            Cella* prev;                            // puntatore prev
        };
        Cella* head;
        Cella* tail;
};


ListDL::ListDL(){                                   // costruttore di default
    head = nullptr;
    tail = nullptr;                                 // head e tail a nullptr perchè si vuole partire dalla lista vuota
}


void ListDL::prepend(int n){
    Cella*pc = new Cella;
    pc->info = n;
    pc->prev = nullptr;
    pc->next = head;

    if(head == nullptr){                           // è uguale a if(!head)
        head = pc;
        tail = pc;
    }
    else{
        head->prev = pc;                            // la vecchia testa punta indietro alla nuova cella
        head = pc;                                  // la nuova cella diventa la testa
    }
}
// nella prepend con le liste doppiamente concatenate il puntatore tail si deve modificare solo nel caso della lista vuota, in questo caso si modifica tail in mod che punti alal stessa cella
/* prepend
                     ------                                                            ------
                head |   -|------|                                                |----|-   | tail
                     ------      |                                                |    ------
                                 |                                                |
                               --|------------    ---------------     ------------|--
                 |-------------|     |     <|----|-  |     |    <|----|-  |     |    |
                 |             |     |     -|----|>  |     |    -|----|>  |     |   -|----> nullptr
                 |             --↑------------    ---------------     ---------------        
                 |               |                                    prev       next
                 |               |
               --↓------------   |
    nullptr <--|-  |     |   |   |
               |   |     |  -|---|
               ---------------        
               prev       next               
*/


// identica a prepend ma si scambiano i ruoli di head e di tail
void ListDL::append(int n){
    Cella*pc = new Cella;
    pc->info = n;
    pc->next = nullptr;
    pc->prev = tail;
    if(tail == nullptr){
        tail = pc;
        head = pc;
    }
    else{
        tail->next = pc;
        tail = pc;
    }
}
// nell'append si deve sempre modificare il puntatore alla coda, mentre il puntatore alla testa si modifica solo nel caso della testa vuota


/*
Nella lista semplice per rimuovere un elemento si deve modificare il puntatore che sta nella cella precedente e portarlo avanti di uno. Quando si vuole rimuovere
un elemento non si deve dunque arrivare alla sua posizione, perchè altrimenti arrivando alla posizione dell'elemento che si vuole rimuovere si deve andare a 
modificare il puntatore della cella prima ma non si ha niente che permetta di tornare indietro, quindi se devo eliminare l'n-esimo elemento devo scorrere la
lista fino all'elemento n-1.
(es: Se in una lista semplice si dovesse andare a eliminare tutti i numeri pari iterattivamente, non si deve andare a controllare se la cella in posizione i 
contiene un elemento pari o no, perchè una volta che scopro se c'è un elemento pari e la devo cancellare, serve trornare indietro alla cella precedente, ma 
non lo si ha il puntatore per tornare indietro, quindi se devo cancellare tutti i numeri pari devo andare a vedere se la cella next info contiene un numero pari
in modo tale che il mio puntatore che scorre sta sulla cella precedente rispetto alla cella sucessiva che contiene l'elemento che potrei cancellare.
Se si risolve ricorsivamente il problema non si pone perchè grazie all'uso delle reference si mette a posto un puntatore senza problemi
Nelle liste doppiamente concatenate questo problema non esiste perché avendo il puntatore che va avanti e il puntatore che va indietro, se voglio cancellare la 
 posizione iesima della lista posso fermarmi la posizione iesima e posso tranquillamente tornare indietro di uno o andare avanti di uno.)
*/
void ListDL::remove_rec(int pos){
    remove_rec(head, tail, pos);
}

// iterativa
void ListDL::remove(int pos){
    Cella* pc = head;
    int i = 0;
    while(i < pos && pc != nullptr){
        i++;
        pc = pc->next;                              // pc punta alla cella che si vuole cancellare
    }
    if(pc != nullptr){
        if(pc->prev == nullptr)                     // non c'è una cella prima, sto cancellando il primo elemento della lista
                                                        // if(pc == head)
            head = pc->next;                        //  quindi bisogna modificare il puntatore alla testa
        else
            pc->prev->next = pc->next;              // bisogna perendere il puntatore next della cella precedente alla pc e metterlo uguale al puntatore next di pc
        if(pc->next == nullptr)                     // non c'è la cella dopo, sto cancellando l'ultimo elemento della lista
            tail = pc->prev;                        //  quindi bisogna modificare il puntatore alla coda
        else
            pc->next->prev = pc->prev;
        delete pc;
    }
}

/*
remove su lista semplice
    -----      ---------------      ---------------      ---------------
    |  -|------|-> 1     |  -|------|-> 3     |  -|------|-> 9     |  -|-----> nullptr
    -----      ---------------      ---------------      --------------- 

    -----      ---------------      ---------------      ---------------
    |  -|------|-> 1     |  -|---|  |   3     |  -|---|--|-> 9     |  -|---> nullptr
    -----      ---------------   |  ---------------   |  --------------- 
                                 |                    |
                                 |--------------------|
    */

/*
Il controllo della palindromia sulla lista doppiamente concatenata, perchè si guarda il primo e l'ultimo, sposto i puntatori verso il centro; mentre nella
 lista semplice fare li controllo palindromia è molto più complicato perchè se si ha il puntatore all'ultima cella della lista non si riesce a tornare indietro
*/

/*
Se si toglie il primo elemento di una lista doppiamente concatenata, quella che si ottiene non è un lista doppiamente concatenata
La lista doppiamente concatenata ha la caratteristica di avere un puntatore a prev ed un puntatore a next e che la prima cella ha il puntatore prev che punta
a nullptr e l'ultima cella ha il puntatore next che punta a nullptr, ma se si toglie il primo elemento della lista e si passa il resto, il puntatore a prev del 
nuovo primo elemente non punta a nullptr ma punta ancora all'elemento precedente della lista originale.
*/

/* 
La cancellazione e l'inserimento di un elemento in testa o in coda nelle liste doppiamente concatienate si fa in tempo costante
Anche con nella lista semplce si può tenere un puntatore alla testa ed uno alla coda, in questo caso qualsiasi manipolazione della testa si fa in tempo costante, 
 l'inserimento in coda si fa in tempo costante, ma la rimozione di un elemento dalla coda della lista si fa in tempo lineare perchè con il puntatore tail si
 deve tirare indietro di uno dopo aver rimosso la cella, ma conla lista semplice non si può torare indietro il puntaroe tail di uno perchè non si ha il prev,
 perciò si deve riscorrere la lista dall'inizio, dunque la sua complessità è lineare.
*/

/*
Si usa il vettore quando devo fare spesso l'accesso diretto all'elemento i, dove i è arbitrario. 
Si usa la lista quando si lavora sempre tra i primmi o ultimi elementi della collezione / quando si fanno tante aggiunte eo rimozioni in testa eo coda.
*/