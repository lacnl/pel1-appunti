// lezione 22 - 21 maggio 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;


/* problema della otto regine
posizionare 8 regine in modo che non si mangino a vicenda
il programma deve dire se è fattibile e se si come

struttura dati vector di vector 8x8 di tipo int
    se 0 è una casella libera
    se -1 c'è la regina
    se 1 è una casella sottotiro

Per risolvere il problama si usa la strategia di risoluzione backtracking
dunque si prova a risolvere il problema con una soluzione arbitraria, se il problema non si risolve con quella scelta, annullo la scelta che 
 ho fatto e si prova a farne un altra

meglio sarebbe fare:
struttura dati vector di vector 8x8 di tipo int
    se 0 è una casella libera
    se -1 c'è la regina
    se n > 0 casella sotto tiro da n regine
per mettera la regina la devo mettere dove c'è la casella libera e poi in cremento di +1 il valore delle caselle sottotiro
per toglere la regina la si deve sostituire con lo stato di caselal libera e poi si decrementa di -1 il valore delle caselle prima sottotiro

Si usa la ricorsione (quando si devono fare tanti tentativi meglio usare la ricorsione)
ricorione sul numero di regine
si suppone di saper disporre n-1 regine sulla scacchiera, si riesce a disporte n?

Si prova a mettere un regina e si segnano le zone dove non possono starci le altre. a questo punto si chiede alla ricorione di mettere le rimanenti
 7 regine
la ricorsione può dirci se è stata capace o no di mettere le rimanenti 7 regine.
 se è capace è finita, si ha la soluzione
 se non è capace, bisogna togliere la regina da dove è stata messa e metterla in un altra posizione e si fa ripartire la ricorsione
  se la ricorsone risponde sempre di no e non si hanno più posti in cui provare a mettere la prima regina, vuol dire che non ci sono soluzioni al problema

Dato che si hanno 8 righe, 8 colonne e 8 regine da mettere, le regine sono in 8 righe e 8 colonne diverse
 dunque le posizioni per la prima regina non sono 8x8=64 ma 8, e la seconda regina è sulla seconda col se la prima è nella prima col ecc..
*/

int main(){
    vector<vector<int>> s;
    s.resize(8);
    for(int i = 0; i < 8; i++)
        s.at(i).resize(8);
    if(otto_regine(s, 8))
        stampa(s);
    else
        cout << "Nessuna soluzione trovata" << endl;
}

bool otto_regine(vector<vector<int>>& s, int q){    // s è la scacchiera
                                                    // q è il numero di regine
    // se si hanno 0 regine non si deve fare niente - soluzione
    if(r == 0)
        return true;

    // se si devono piazzare 8 regine si deve lavorare sulla col 0, se se ne devono piazzare 7 si deve lavorare sulla col 1 ...
    else{
        int c = s.size() - q;                       // per capire la colonna su ci ci si deve mettere s.size() numero toto di colonne - n regine da posizionare
        bool found = false;
        int r = 0;
        while(!found && r < s.size()){              // bisogna provare tutte le righe di c
            if(s.at(r).at(c) == 0){                 // r può ospitare una regina? per saperlo si va a controllare il suo valore (se è 0)
                posiziona(s, r, c);
                if(otto_regine(s, q - 1)){          // bisogna provare a vedere se c'è una soluzione facendo la chiamata ricorsiva
                    found = true;                   //  che se restituisce true vuol dire che ha prodotto la soluzione
                    // togli(s, r, c); così restituisce il tabellone senza i calcoli
                }
                else{                               // l'unica scelta che è stata fatta è quella di mettere la regina in pos r,c,
                    togli(s, r, c);                 //  se non funziona bisogna toglierla di lì
                    r++;                            //  e metterla sull'r sucessivo
                }
            }
            else
                r++;                                // se non riesco a mettere la regina in quella posizione provo la posizione sucessiva
        }
        return found;
    }
}

// decide le celle che si vanno a modificare
void posiziona(vector<vector<int>>& s, int r, int c){
    for(int i = 0; i < s.size(); i++){              // passa tutte le caselle
        for(int j = 0; j < s.size(); j++){          // della scacchiera
            if(i == r || j == c || j-i == c-r || j+i == c+r){// se la caselle i,j è sotto tiro dalla regina posizionata in r,c 
                                                    //  per capirlo si guarda se è nella stessa rig o col o nella diagonale di regina
                                                    //  diagonale da sx a dx, gli el sono in diagonale se sono uguali in sottrazione rig - col
                                                    //  diagonale da dx a sx, gli el sono in diagonale se sono uguali in somma rig + col
                s.at(i).at(j)++;                    // allora incremento la cella
            }
        }
    }
    s.at(r).at(c) = -1;                             // mette la regina
}
/* questa funzione è inefficiente, pk si chiede per ogni cella se è buona oppure no. implementare
un ciclo per le righe, un ciclo per le colonne, un ciclo per la diag principale, un ciclo per la diag secondaria
*/

void togli(vector<vector<int>>& s, int r, int c){
    for(int i = 0; i < s.size(); i++){              // passa tutte le caselle
        for(int j = 0; j < s.size(); j++){          // della scacchiera
            if(i == r || j == c || j-i == c-r || j+i == c+r){// se la caselle i,j è sotto tiro dalla regina posizionata in r,c 
                                                    //  per capirlo si guarda se è nella stessa rig o col o nella diagonale di regina
                                                    //  diagonale da sx a dx, gli el sono in diagonale se sono uguali in sottrazione rig - col
                                                    //  diagonale da dx a sx, gli el sono in diagonale se sono uguali in somma rig + col
                s.at(i).at(j)--;                    // allora incremento la cella
            }
        }
    }
    s.at(r).at(c) = 0;                              // mettoglie la regina
}

// stampa la scacchiera
void stampa(const vector<vector<int>>& s){
    for(const auto& r : s){                         // si usa const pk è const il parametro formale
        for(auto c : r){
            if(c == -1)
                cout << "Q";
            else
                cout << ".";
        }
        cout << endl;
    }
}

// modificare l'algoritmo per contare quante soluzioni ci sono
// modificare l'algoritmo per contare quante soluzioni ci sono senza simmetrie