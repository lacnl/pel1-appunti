#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
         |-- private / protected
classe --|
         |-- public


class nome{
    public: 
        <- metodi pubblici
    
    private:
        <- metodi privati + 
           stato della classe

        Il metodo può essere definito dentro la classe
        void foo(){                     inline - definizione del metodo inline, significa che si da sia la dichairazione del metodo ma anche la
            ...                          sua implementazione (si dichiara e si definisce)
        }
};

Il metodo può essere definito dopo la classe
    void foo(){                         definizione postposta del metodo, significa che si sta facendo la dichiarazione dentro la classe, ma la 
        ...                              definizione del metodo la fai dopo 
    }


Il metodo deve essere dichiarato dentro la definizione della classe, ma può essere definito o dentro la classe o dopo la classe

*/

vector<int> v(100);                     // crea 100 elementi, li alloca dentro la mem dinamica, vengono settati a 0
                                        //  quando si dichiara un vettore, si sta dichiarando un'istanza di una classe
int b;                                  // tipo primitivo del linguaggio non inizializzato

/*
Le classi hanno un metodo pubblico particolare, questo metodo pubblico particolare si chiama costruttore di classe 
Il costruttore di classe viene chiamato ogni volta che si deve istanziare un oggetto di quella classe, in particolare quando io lo si va a dichiarare
 Quindi, per esempio, se ritorno all'esempio della classe punto, nella mia parte pubblica voglio definire il costruttore di classe.
 volete che quando io dichiaro il punto voglio che abbia messo sull'origine del piano cartesiano
Le caratteristiche del costruttore sono:
 - Il metodo ha lo stesso nome della classe, quindi se la classe si chiama Punto, il costruttore deve chiamarsi Punto
 - Non ritorna di un tipo, quando il costruttore non richiede nessun parametro, cioè non ha nessun parametro formale, come nel mio caso, viene chiamato costruttore di default.

Quando il costruttore è di default, cioè non vuole nessun parametro, posso scrivere anche semplicemente...
Quindi se si specifica il costruttore di default, cioè non nvuole nessun parametro, ogni volta che dichiarate un oggetto di quella classe,
 verrà chiamato il costruttore di default di quella classe e voi potete inizializzare l'oggetto che avete creato al valore che si preferisce.

Una classe può avere quanti costruttori si vuole purché i costruttori si distinguano dall'elenco dei parametri formali.
 Quindi non posso avere un secondo costruttore di default. Ma se io faccio uno costruttore di default con due parametri di float, allora lo posso fare.
 Non posso avere ad esempio due costruttori, tutti e due che prendono due parametri di float.
 Quando dico che i costruttori devono distinguersi per l'elenco dei parametri intendo dire del tipo dell'elenco dei parametri formali,
 non per il nome dei parametri formali.
 Quindi potete avere un costruttore di default, e poi quanti altri costruttori si vogliono.

Ogni volta che si stanzia un oggetto, un nuovo oggetto di una classe, viene chiamato il suo costruttore
Se c'è un costruttore ci sarà anche un distruttore che viene chiamato, sempre implicitamente dal compilatore, ogni volta che muore un oggetto, 
 quindi per esempio, perché finisce il suo scope oppure perché termina il programma oppure perché faccia la delete
Quindi il costruttore viene chiamato alla dichiarazione dell'oggetto, e il distruttore viene chiamato quando si chiude il blocco in cui 
 l'oggetto è stato dichiarato.
Con gli oggetti dinamici, quindi allocati con la new, e deallocati con la delete. La new chiamerà il costruttore, la delete chiamerà il distruttore.

Il distruttore si chiama anche lui con lo stesso nome della classe, però anticipato dalla tilde ~.

Il distruttore non può avere parametri. Il distruttore può avere soltanto quella firma, ne potete avere uno solo.

Il distruttore serve per evitare memory leaking.
*/

// -----------------
vector<int> v;
v.resize(100);

{
    string s;
    cin >> s;
    // ..
} // s muore


class punto{
    public:
        punto();
        // ...
    private:
        double x;
        double y;
};

punto::punto(){
    x = 0;
    y = 0;
}

punto a();      // costruttore chiamato
punto a;        // costuttore di default