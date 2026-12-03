// lezione 16 - 28 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
STACK / PILA
 push               inserisce un elemento nello stack
 pop                rimuove un elemento dallo stack
 top                legge un elemento dallo stack 
 isempty            restituisce true se stack vuoto, restituisce false altrimenti
 
 last-in first-out (lifo) 
 con la pop si rimuove dallo stack l'elemento aggiunto più di recente allo stack

es:
    push(3)     push(5)     push(9)     pop()      push(12)     pop()   pop()   pop()
    3           5           9           5          12           5       3       vuoto
                3           5           3          5            3
                            3                      3

    dal basso verso l'alto si aggiunger 3, 5 e 9, con pop si toglie l'elemento più in alto, si aggiunge 12 in alto e poi si toglie 12, 5 e 3
    
LIFO 
POSTFISSA                       INFISSA
 5 3 +                           5 + 3
 5 3 + 10 *                      (5 + 3) * 10
 5 3 10 * +                      5 + 3 * 10

 1 2 + 3 7 + *                  (1 + 2) * (3 + 7)
 1 3 6 + + 4 *                  ((6 + 3) + 1) * 4

*/

/*
Su una lista semplice se la push corrisponde all'inserimento in testa, quando si fa la pop si estra dalla testa della lista 
 (nelle liste semplici è piu facile fare inserimenti e rimoszioni in testa -> complessità costante)
Sul vector la push conviene farla in fondo al vettore 
 (per fare un inserimento in testa bisognerebbe spostare tutti gli elementi dopo avanti di uno -> complessità linere)
 l'inserimento in coda ad un vector è a tempo costante tranna quando il vector esaurisce lo spazio e deve riallocare la memoria copiando tutti gli elementi

la parte pubblica della classe non cambia implementazione in base alla scelta tra vector e lista / lo stato della classe non interferisce con la 
parte pubblica della classe 
*/
class Stack{
    public:
        stack();
        ~Stack();
        Stack(const Stack& s);

        void push(int n);
        void pop();
        int top() const;
        bool is_empty() const;

    // implementazione a lista
    private:
        struct Cella{
            int info;
            Cella* next;
        };
        Cella* head;                                // puntatore in cima dello stack

    // implementazione a vector
    private:
        vector<int> n;
};

/*
es1
completare classe Stack con le liste

es2
data una lista semplice eliminare l'ultima sequenza contigua di numeri pari
*/



/*
CODA / QUEUE
*/