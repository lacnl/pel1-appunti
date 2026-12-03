// lezione 19 - 12 maggio 26 + lezione 20 - 14 maggio 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
RUZZLE
Scopo del gioco: individiare delle parole che possono essere formate usando le lettere adiacenti e ogni lettera può essere usata una sola volta
---------------------
| C  | B  | U  | O  |
---------------------
| B  | A  | E  | L  |
---------------------
| E  | S  | T  | R  |
---------------------
| I  | V  | A  | L  |
---------------------
Parole possibili: basta, casa, vasta

Nella parte finale del gioco, il programma elenca tutte le parole riscontrabili nel tabellone
Problema: data una stringa dire se c'è modo di formare la stringa rispettando le regole del gioco con il tabellone

Per cercare la parola es. Sole si cerca nella tabella la prima lettera, c'è, si va a cercare al seconda lettera, non c'è nè nessuna
se c'è la s, si inizia a cercare la o tra le sue lettere circondanti, se trovo due o si devono provare tutte e due, ecc
la lettera appena utilizzata non si può più utilizzare per questa parola.

Si crea un altra matrice come per es matrice di boleani che mi dice se ho usato o meno quella lettera. Se si crasse invece una matrice di interi, invece di dire soltato se la
lettera è stata usata o meno, si può dire in che pos l'ho usata
*/

// crea il tabellone
vector<vector<char>> tab;                           // crea il tabellone

tab.resize(4);                                      // crea 4 righe
// inizializza la matrice 4x4
for(int i = 0; i < 4; i++)
    tab.at(i).resize(4);                            

tab.at(i).at(i) = 'b';                              // tab.at(i).at(i) restituisce una reference a un char

/*
----
| -|--|
----  |   ----     -------------
      |-->| -|---->|  |  |  |  |
          ----     -------------
          | -|---->|  |  |  |  |
          ----     -------------
          | -|---->|  |  |  |  |
          ----     -------------
          | -|---->|  |  |  |  |
          ----     -------------


---------------------
| F  | F  | F  | F  |
---------------------
| F  | F  | F  | F  |
---------------------
| F  | F  | F  | F  |
---------------------
| F  | F  | F  | F  |
---------------------
Matrice inizializzata a tutti false man mamo che si fa la ricerca si mettono i valori a true
Risolvendo il problema guardando ricorsivamente se si riescono a trovare n-1 lettere della stringa, ma questo risolverebbe il porblema di dire solo se la sringa c'è sul tabellone,
ma non forza le lettere ad essere contigue.
Per risolvere il problema si chiede alla ricorsione se è in grado di trovare la parola partendo da una certa posizione. La prima lettera la si deve cercare in tutto il tabellone, 
e la lettera sucessiva si deve cercare per forza solo nelle 8 posizioni che cricondano la lettera appena trovata
*/

/*
Con la ricosione c'è il problema che se si ha la parola sole e si chiede alla ricorsione di trovare ole, la ricorsione magari trova ole
ma le lettere non è detto che siano continue / adiacenti, bisogna dire alla ricorsione da dove partire
*/

// Dizionario Hunspell: File di testo che contiene tutte le parole della lingua italiana

bool trova_parola(const vector<vector<char>>& m, const string& p){
    vector<vector<bool>> used(4);                   // crea 4 righe (ogni riga è inizializzata come un vettore interno vuoto)
    for(int i = 0; i < 4; i++){                     // itera su ciascuna riga del vettore esterno
        used.at(i).resize(4);                       // crea 4 colonne / ridimesnina l'i-esima riga allocando n elementi e li inizializza automaticamente con il valore di default (per i bool è false)
    }

    // si usa il pattern della proprietà esistenziale, bisogna verificare se esiste una lettera partendo dalla quale si può costruire tutto
    bool risp = false;
        // int risp = 0;                                                   per la funzione trova_ric_conCounter
        // bool risp = false;                                              per la funzione trova_ric_conPercorso
        // bool risp = false;                                              per la funzione trova_ric_conOrdine
    for(int r = 0; r < 4; r++){
        for(int c = 0; c < 4; c++){
            if(trova_ricorsiva(m, p, used, r, c))   // il carattere sucessivo deve trovarsi in una posizione adiacente a quella del carattere precedente
                risp = true;
            // resp += trova_ric_conCounter(m, p, used, r, c);             per la funzione trova_ric_conCounter
            // if(trova_ric_conPercorso(m, p, used, r, c)) risp = true;    per la funzione trova_ric_conPercorso
            // if(trova_ric_conPercorso(m, p, used, r, c)) risp = true;    per la funzione trova_ric_conOrdine
        }
    }
    return risp;
}


bool trova_ricorsiva(const vector<vector<char>>& m, const string& p, vector<vector<bool>>& used, int r, int c){ // m passato per const reference pk non si vuole modificare il tabellone (per reference e non per copia per ragioni di efficienza)
                                                                                                                // p passato per const reference pk non si vuole modificare la parola 
                                                                                                                // used passato per reference pk si potrebbe voler modificarlo
    // Ipotesi induttiva: So trovare una parola più corta di p, dato che alcune celle si possono usare altre no partendo da una posizione arbitraria dentro al tabellone
    if(p == "")                                     // se la stringa che devo cercare è la stringa vuota (caso base)
        return true;                                // è vero che il tabellone contiene la stinga vuota

    else{                                           // se non si ha la stringa vuota, vuol dire che il primo carattere di quella stinga deve trovarsi nella posizione r,c
        if(p.at(0) != m.at(r).at(c) || used.at(r).at(c))    // se in posizione r,c non c'è la lettera che devo andare a cercare, significa che la parola non può iniziare in pos r,c
                                                            // e se la posizione r,c è già stata utilizzata in precedenza, la parola non può iniziare in pos r,c
            return false;
        else{                                               // se in posizione r,c c'è la lettera che devo andare a cercare, significa che ci sia completamente la parola sole
            bool risp = false;
            used.at(r).at(c) = true;                // si marca che è stata usata la prima lettera della parola nel tabellone degli stati
            
            for(int i = r-1; i <= r+1; i++){        // si cercano tutte
                for(int j = c-1; j <= c+1; j++){    // le possibilità
                    if(i >= 0 && i < 4 && j >= 0 && j < 4){ // si controlla se la posizione i,j è una posizione valida
                        if(trova_ricorsiva(m, p.substr(1, p.length()-1), used, i, j)){                          // bisogna togliere la prima lettera della stringa
                                                                                                                // substr - data la stringa p restituisce i caratteri della stringa p che vanno da 1 a fine stringa (lunghzza stringa (-1 pk si toglie la prima lettera))
                                                                                                                // stringa_da_modificare.substr(posizione_di_partenza, numero_di_caratteri_da_metterci_dentro)
                            risp = true;            // restituisce true se trova la parola
                        }
                    }
                }
            }
            used.at(r).at(c) = false;               // ogni chimata ricorsiva quando ha finito lascia il tabellone used com'era
            return risp;
        }     
    }
}

// Variante 1: Si suppone che si voglia che la soluzione conti il numero di modi in cui si può formare una parola -> si trasforma l'esistenziale in un accumulatore
bool trova_ric_conCounter(const vector<vector<char>>& m, const string& p, vector<vector<bool>>& used, int r, int c){
    if(p.length() == 1 && p.at(0) == m.at(r).at(c) && !used.at(r).at(c))// se la stringa contiene solo un carattere si ritorna 1, 1 sono i modi per formare quella parola
        return 1;

    else if(p.at(0) != m.at(r).at(c) || used.at(r).at(c)){
        return 0;
    }
    else{
        int risp = 0;
        used.at(r).at(c) = true;

        for(int i = r-1; i <= r+1; i++){
            for(int j = c-1; j <= c+1; j++){
                if(i >= 0 && i < 4 && j >= 0 && j < 4){
                        risp += trova_ric_conCounter(m, p.substr(1, p.length() -1), used, i, j);
                }
            }     
        }
        used.at(r).at(c) = false;
        return risp;
    }
}

// Variante 2: Si vuole che la matrice dei boleani tenga il true sulle lettere usate per la soluzione e abbia false in tutti gli altri posti
//  se non si trova la risposta si ritorna la matrice come è stata data, se la risposta si trova si lascia il true sulla risposta, in modo tale che al chiamate si può dire anche quali 
//  lettere ha usato per formarla
// il programma ora deve trovare soltanto una soluzione (sempre che ci sia) / appena trova una soluzione smette di cercare
bool trova_ric_conPercorso(const vector<vector<char>>& m, const string& p, vector<vector<bool>>& used, int r, int c){ 
    if(p == "")
        return true;

    if(p.at(0) != m.at(r).at(c) || used.at(r).at(c))
        return false;
    else{
        bool risp = false;
        used.at(r).at(c) = true;
        
        for(int i = r-1; i <= r+1; i++){
            for(int j = c-1; j <= c+1; j++){
                if(i >= 0 && i < 4 && j >= 0 && j < 4){
                    if(trova_ricorsiva(m, p.substr(1, p.length()-1), used, i, j)){
                        risp = true;
                    }
                }
            }
        }
        if(!risp) // si cancella la traccia solo se si è fallito nel trovare la parola
            used.at(r).at(c) = false;
        return risp;     
    }
}
/*
Principio dell'uso preferenziale dei cicli
L'uso preferenziale del ciclo for dide che tutte le variabili della guardia del ciclo devono essere modificare esclusivamente nell'intestazione del ciclo
*/

// Variante 3: Si vuole sapere le lettere usate e l'ordine in cui si usano queste lettere
bool trova_ric_conOrdine(const vector<vector<char>>& m, const string& p, vector<vector<int>>& used, int r, int c, int passo){  // matrice used ora matrice di interi
                                                                                                                    //  0 se la lettera non è stata usata e poi conta l'ordine in base alla pos della lettera che si vuole
                                                                                                                    // passo parametro che dice quale n-esima lettera si sta cercando
    if(p == "")
        return true;

    else{
        if(p.at(0) != m.at(r).at(c) || used.at(r).at(c))
            return 0;
        else{
            bool risp = false;
            used.at(r).at(c) = passo;                                                                               // si scrive dentro l'n-esimo passo corrente
            while(!risp){
                for(int i = r-1; i <= r+1; i++){
                    for(int j = c-1; j <= c+1; j++){
                        if(i >= 0 && i < 4 && j >= 0 && j < 4){
                            if(trova_ric_conOrdine(m, p.substr(1, p.length()-1), used, i, j, passo 1+)){            // si passa al passo sucessivo
                            }
                        }
                    }
                }
            }
            if(!risp) // si cancella la traccia solo se si è fallito nel trovare la parola
                used.at(r).at(c) = 0;
            return risp;
        }     
    }
}

/*
Principio di località spaziale della cache
Dato l'accesso di memoria di un elemento, si accede ad un alto elemento allocato vicino a quello che mettiamo noi
Principio di località temporale
Quando si accede ad un elemento si ha alte probabilitù di accedere allo stesso elemento a breve
*/