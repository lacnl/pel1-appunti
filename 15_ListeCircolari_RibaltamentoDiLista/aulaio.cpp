// lezione 15 - 23 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
LISTE CIRCOLARI

    -----
    |  -|---> nullptr       lista vuota
    -----

    l                       il puntatore l punta ad una cella arbitraria della lista
    -----   --------
    |  -|---|->  | | 
    -----   --------

    l                      
    -----   ---------   ---------   ---------   ---------
    |  -|---|->  | -|---|->  | -|---|->  | -|---|->  | -|---|       lista circolare
    -----   ---↑------  ---------   ---------   ---------   |
               |                                            |
               |--------------------------------------------|

*/

struct Cella{ 
    int info;
    Cella* next;
};

class ListCirc{
    public:
        ListCirc();
        ListCirc(const ListCirc& c);
        ~ListCirc();

        void insert(int n);
        void print() const;

    private:
        struct Cella{
            int info;
            Cella* next;
        };
        Cella* l;
};

// per stampare tutti gli elementi della lista
void ListCirc::print()const{
    Cella* pc = l;
    if(pc != nullptr){
        /*
        while(pc->next != l){       // pc->next interromperebbe il ciclo
            cout << pc->info;
            pc = pc->next;
        }
        questo algoritmo non stamperebbe l'ultimo elemento della lista
        es: lista circolare con due celle: 7 e 4.
            l punta a 7 e poi stampa 7
            si fa pc = pc->next e pc punta a 4
            il while(pc->next != l) controlla dove punta il next del 4, che punta a 7, quindi la condizuione pc->next != l è falsa e il ciclo si interrompe non stampando 4
        */

        /* Si parte ad esplorare la lista, si pianta un paletto che dice da dove si è partiti e quando si inizia ad iterare si scorre tutto fino a 
        quando non si rivede il paletto. Il nostro paletto è l.*/
        do{
            cout << pc->info;
            pc = pc->next;
        } while(pc != l);
    }
}

// inserimento
void ListCirc::insert(int n){
    Cella* nuova = new Cella;
    Cella->info = n;

    if(l != nullptr){                               // lista non vuota, si inserisce la nuova cella tra l e l->next
        nuova->next = l->next;
        l->next = nuova;
    }
    else{                                           // lista vuota, la nuova cella deve chiudere il cerchio su se stessa
        nuova->next = nuova;
        l = nuova;
    }
}
// funziona anche nel caso in cui la lista ha solo un elemento
/*
                            -------
      ----                |-|>  |-|-| 
    l | -|--|             | ------- |
      ----  |    ---------|--     --↓--------    -----------   ----------
            |----|-> 4  |  -|-----|-> 22 | -|---|-> 31 | -|---|- 55 | -|---|
                 ----↑------      -----------    -----------   ----------  |
                     |-----------------------------------------------------|

L'inserimento tra il primo e il secondo elemento è un inserimento a tempo costante
Se si volesse inserire l'elemento tra "l'ultimo" e il "primo" (o in qualsiasi posizione verso la fine) il numero di operazioni da fare è lineare 
perchè sarebbe necessario scorrere la lista
*/

bool ListCirc::presente(int n) const{
    if(l == nullptr)
        return false;
    
    bool flag = false;
    Cella* pc = l;
    
    do{
        if(pc->info == n)
            flag = true;
        pc = pc->next;
    } while(pc != l && !flag);
    return flag;
}

// elimnia tutte le celle con la codifica n
void ListCirc::elimina(int n){
    // da fare per casa
    /* bisogna scorrere la lista circolare, controllare l->next->info e non l->info cosicchè non si deva tornare indietro, cancellare la cella della lista: 
    bisogna creare un nuovo puntatore punta alla cella che vuole cancellare, si mettono apposto i puntatori e alla fine si fa il delete della cella che si 
    vuole cancellare */
}

/* Si possono fare le liste circolari doppiamente concatenate con una serie di puntatori che girano in senso orario ed una serie di puntatori che girano
in senso antiorario */

/* Se si fa la ricorsione sulla lista circolare, non si può andare a fare la ricorsione sul numero di elementi della lista, servono due parametri: un puntatore
 ad un punto della lista e un puntatore a next e si sviluppa la ricosrione sul numero di cella che stanno tra il seconodo parametro e il primo. Il primo 
 parametro non si sposta mai e poi chiamo la ricorione su n->next */