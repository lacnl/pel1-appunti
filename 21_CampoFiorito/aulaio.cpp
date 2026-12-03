// lezione 21 - 19 maggio 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
CAMPO FIORITO
Si ha un tabellone coperto di n righe e n colonne. Sotto ciascuna cella del tabellone si può avere un fiore. Si scopre all'inzio una cella a caso, lo
scopo è non beccare un fiore, nel tabellone ci sono es 10 o 15 fiori e si devono scoprire le celle in modo tala da non colpite i fiori.
Se si clicca su una cella che contiene un fiore si ha perso.
Se si clicca su una cella che non contieen un fiore, la cella che si scopre può essre grigia ovvero tutt'attorno nelle 8 celle limitrofe non ci sono fiori
 oppure può essere una cella che contiene un numero n, ciò significa che nelle celle limitrofe ci sono n fiori.
 quando si clicca su una cella senza fiore e senza numero vengono scoprete anche tutte le celle limitrofe che non contengono un numero o fiore

Rappresentazione:
    0 rappresenta la cella vicina a nessun fiore
    -1 rappresenta il fiore
    1 - 8 rappresentano i fiori vicini a quella cella
// Si usa una matrice di bool per segnare se una cella è stata scoperta o meno (inizializzata tutta a false)
    // false rappresenta la cella coperta
    // true rappresenta la cella scoperta

Al posto di usare due matrici una per i valori  e una per i booleani coperto/scoperto, 
 per indicare che una cella è coperta si somma 100 al suo valore reale
    100 = 100 + 0 rappresenta la cella coperta vicina a nessun fiore
    99 = 100 - 1 rappresenta il fiore
    101-8 = 100 + 1-8 rappresenta i fiori presenti vicini a quella cella
Quando una cella viene scoperta le si sottrae 100 tornando al valore reale < 9
*/

class campoFiorito{
    public:
        campoFiorito(int r, int c);
        ~campoFiorito();
        void aggiungiFiori(int n);
        void play(int r, int c);
        int controlloPartita() const;

    private:
        vector<vector<int>> tab;
        int fiori;
};

// il costruttore non deve fare nulla pk non si è fatta nessuna allocazione dinamica (new)
campoFiorito::campoFiorito(int r, int c){
    tab.resize(r);
    for(auto& riga:tab)
        riga.resize(c);
    fiori = 0;
}

// quando viene distrutto l'oggetto campo fiorito automaticamente si chiamano i distruttori dei vector 
campoFiorito::~campoFiorito(){}

// Funzione per generare e posizionare i fiori
void campoFiorito::aggiungiFiori(int n){
    // Si inizializza la matrice
    for(auto& riga:tab){                            // ciclo foreach
                                                    // auto stanziato staticamemte pk i tipi in c++ sono statici
                                                    // ad ogni iterazione la variabile riga prende coma valore una riga di questa tabella
                                                    // & perchè altrimenti sarebbe una copia - riga ad ogni iterazione del ciclo crea una copia dell'oggetto che sta dentro una certa riga del tab
        for(auto& cella:riga){
            cella = 100;                            // iniziallizza tutte le celle a 100 ovvero a celle vuote coperte 
        }

        // Si genera i fiori
        // Si mette un fiore dentro al tabellone per n volte
        for(int i = 0; i < n; i++){
            // Si mette un fiore dentro al tabellone in modo casuale e non sovrapposto ad altri fiori
            int row, col;
            /* Si suppone di avere un tabellone 10x10, si estrae un numero da 1 a 100 es 23, ora sono rimaste 99 celle, ora si può estrarre da 1 a 99,
            si estra un nuovo numero es 23. il numero estratto non è la n-esima cella ma è la n-esima posizione libera, dunque bisogna andare a cercare
            la n-esima es 23-esima cella libera sul tabellone (si avrà efettivamente la pos 24).
            Con questo algoritmo si va a distribuire tutti i numeri in modo uniforme */
            /* Per mettere una mina si sceglie una riga e una colonna, si controlla che non ci sia già una mina in quella posizone, se c'è già una mina
            si ripete l'estrazione, se invece è libero si mette la mina*/
            do{
                row = rand() % tab.size();          // rand() % k restituisce un numero casuale int tra 0 e k-1
                col = rand() % tab.at(0).size();
            // n (n di fiori) deve essere minore o uguale al numero di totale di celle del tab, altrimenti il ciclo while va avanti all'infinito cercando una cella libera che non esiste
            } while(tab.at(row).at(col) == 99);     // se c'è già un fiore 
            tab.at(row).at(col) = 99;               // si mette il fiore coperto rapp con il 99 (-1 (fiore) + 100 (stato cella coperta))

            // Si aggiornano i numeri limitrofi
            // Si mettono i numeri intorno ai fiori, ogni volta che si mette un fiore alle celle che lo circondano va messo un +1
            for(int r = row-1; r <= row+1; r++){
                for(int c = col-1; c <= col+1; c++){
                    if(r >= 0 && r < tab.size() && c >= 0 && c < tab.at(0).size() && tab.at(r).at(c) != 99){ // si controlla che la caselal sia dentro al tab e che non contenga 99
                        tab.at(r).at(c)++;
                    }
                }
            }
        }
    }
}

// Funzione che simula la pressione del pulsante in posizione r,c e modifica il tabellone
void campoFiorito::play(int r, int c){
    if(r >= 0 && r < tab.size() && c >= 0 && c < tab.size() && tab.at(r).at(c) >= 99){ // se la cella ha un fiore o un numero
        tab.at(r).at(c) -= 100;                     // si scopre la cella
        if(tab.at(r).at(c) == 0){                   // se il valore della cella appena scoperta è 0
            for(int i = r-1; i <= r+1; i++){        // bisogna scoprire tutte le celle intorno
                for(int j = c-1; j <= c+1; j++)
                    play(i, j);                     // la ricorsione si fa sulle celle ancora coperte
            }
        }
    }
}

// Funzione che tiene a mente lo stato della partita
// sconfitta se c'è un fiore scoperto
// vittoria se tutte le caselle sono scoperte ma tutti i fiori sono coperti
// continua in tutti gli altri casi
// Si contano quante celle scoperte ci sono e se ci sono fiori scoperti. Se si trovano un numero di celle coperte che corrisponde al numero di fiori
//  e non si trova nessun fiore scoperto vuol dire che coperti sono solo i fiori
int campoFiorito::controlloPartita() const{
    bool scoperta = false;
    int controcopertello = 0;                       // conta le celle coperte

    for(const auto& riga:tab){                      // const dettato dal const della firma della funz
        for(auto cella:riga){                       // si usa la semantica per copia pk si stanno usando int e qui usare la reference non porterebbe alcun beneficio //???
            if(cella >= 99)                         // cella coperta
                coperte++;
            else{
                if(cella == -1)                     // fiore scoperta
                    scoperta = true;
            }
        }
    }
    if(scoperta)
        return -1;                                  // si è cliccata la mina, si è perso
    if(coperte == fiori)                            // sono rimaste coperte solo le mine, si ha vinto
        return 1;
    return 0;                                       // continua a giorcare
}

// Quando si perde contiguità si perde efficienza sulla cache

// Quando c'è il tipo di mezzo l acosa è decisa staticamente

// rand() genera un numero enorme e il modulo lo "taglia" costringendolo nel range delel grandezza prestabilita