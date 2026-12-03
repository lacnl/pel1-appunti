// lezione 23 - 26 maggio 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
orale
30 min
15 min es
    es sulla ricorsione
    + commento
15 min domande
    discussione es e forse del compito
    a cosa serve quando viene chiamato in copy constructor e come lo si realizza (firma del copy constructor)
    overloading dell'operatore di assegnamento, qual'è la firma dal overloading dell'operatore di assegnamento, pk serve la protezione dall'autoassegamneto
        nell'overloading dell'assegnamento (per operatore di somma, di uguaglianza,..)
    definisci i tipi per una lista doppiamete concatenata e fammi vedere come facciamo un inserimento in testa ad una lista doppiamente concatenata
    pendi uno stack e dimmi qual'è la politica di insermento in uno stack e discutimi la sua implementazione con liste semplici o con vector
    spiegami l'idioma pimple a cosa serve e pk lo utilizziamo
    scorrimi i vettori con preposizione(?), con il ciclo fro each o con gli iteratori

    + cose di pel2
    parlami della move semnatic in c++
*/

/*
  
coda |gamam|
...

testa |alfa|
      ---   ----------    ------------      ------ 
    t | |---|->|   | <|---|- |    | <|---|- |    |          
nullpre <---|- | 12| -|---|> | 12 | -|---|> | 33 | -|---> nullptr 
            -----------   ------------      ------


vector<int>m(n*3)
0      3       6     9     12
------------------------------------
| | | |6|12|12|-1|2|3| | | |3|33|-1|
------|-------|------|-----|-------|    n=5
                                        t|6|
                                        c|12|
*/

class Listvect{
    public:
        void printf() const;
        ListVect();
        void prepend(int x);
        void popback();

    private:
        vector<int> m(n*3);
        int t;
        int c;
        int f; // testa del nuovo blocco libero
}

void ListVect::print() const{
//...
}

/*

0              3       6      9            12
| -1 | ? | 9  |6|12|12|-1|2|3| 0 | ?  | -1 |3|33|-1|            f vale 0    (f | 0 |)
--------------|-------|--------------|-----|-------| n=5


inserimento in testa del val 13

0              3       6      9            12
| -1 | 13 | 9  |6|12|12|-1|2|3| 0 | ?  | -1 |3|33|-1|            f  ora vale 9    (f | 9 |)
--------------|-------|--------------|-----|-------| n=5


//...
si sovarascrive sopra la pt 12

0              3       6       9             12
| -1 | 13 | 9  |6|12|12|-1|2|3| 0 | ?  | -1 | -1 | ? | 9 |            f  ora vale 12    (f | 12 |)
---------------|-------|------|-------------|------------| n=5
*/

void ListVect::ListVect(){                                    // construttore
    t = c = -1;
    f = 0;
    for(int pc = 2; pc < (n-1)*3; pc = 3){
        m.at(pc) = pc + 1;
    }
    m.at(n*3-1) = -1;
}

    if(f >= 0){
        int next = f;
        f = m.at(f+2);
        m.at(next) = -1;
        m.at(next + 1) = x;
        m.at(next + 2) = t;
        if(t >= 0)
            m.at(t)= next;
        else
            c = next;
        t = next;
    }
}

void ListVect::append(int x){
    if(f >= 0){
        int next = f;
        f = m.at(f+2);
        m.at(next) = c;
        m.at(next + 1) = x;
        m.at(next + 2) = -1;
        //
        if(c >= 0)
            m.at(c)= next;
        else
            t = next;
        c = next;
    }
}

void ListVect::popback(){
    if(c >= 0){                     // per vedere se la lista ha almento un elemento
        int tochange = m.at(c);
        // inserimento in testa dentro al blocco delle vuote
        m.at(c + 2) = f;
        f = c;
        if(tochange == -1)
            t = -1;
        else
            m.at(tochange +2) = -1;
        c = tochange;
    }
}

// void ListVect::popfront()