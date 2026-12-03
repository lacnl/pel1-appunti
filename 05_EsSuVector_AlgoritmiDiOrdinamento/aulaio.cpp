// lezione 5 - 17 marzo 26
#include <iostream>

using namespace std; 

/*
parametro - segnaposto, variabile che si dichiara nella definizione della funzione
argomento - valore concreto che si passa ad una funzione quando la si chiama nel main (o in un altra funzione)
*/

// funzione che scrive
void leggi(vector<int> &v)              // vettore passato per reference perchè si vuole modificare il vettore
                                        // v è un nome, non serve il nome del parametro sia uguale al nome dell'argomento
{
    int n;
    cin >> n;

    v.resize(n);
    // se so per certo che ho un vettore vuoto, posso fare la push back (pk aggiunge un elemento in coda e aumenta la size del vettore)

    for(int i = 0; i < n; i++)          // for pk si sa quante iterazioni si vogliono fare
    {
        cin >> v.at(i);
    }
    /* ciclo for each
    for(int &x : v)         // int &x è una reference obbligatoria, altrimenti se non la si mette x sarebbe solo una copia del v-esimo elemento, 
                            e quindi modificando x non si modificherebbe anche v
        cin >> x;
    */
}

// funzione che stampa
void stampa(vector<int> v)              // vector<int>&v non crea una copia ma stampa direttamente l'array origianle v
                                        // const vector<int>&v passa per reference il vettore ma non lo può modificare dentro alla funzione pk c'è costante(const)
                                        //  cin >> v.at(0);     // da errore pk c'è const (senza la const si potrebbe fare)
{
    for(int x : v)          // int x è un passaggio per copia, non serve fare la reference, basta fare la copia (v-esimo elemento copiato in x ad ogni iterazione)
                            // (int x al posto di int &x per una questione di "pulizia del codice", dalla sintassi si capisce che questo codice non modifica il vettore)
                            // int &x è scorretto dal punto di vista logico (non si vuole modificare il vettore) ma è più efficiente in quanto non si sta duplicando il vector
    {
        cout << x << ' ';               //std::cout << x << ' ';
    }
}

int main()
{
    vector<int> v;
    leggi(v);
    stampa(v);
}

/* PASSAGGIO PER CONST REFERENCE
 aggiungo la parola chiave const prima del parametro formale e poi faccio un passaggio per reference
 sta ad indicare che v (in const vector <int> &v) sarà un nome alternativo per il parametro alternativo ma dentro la funzione non modifico v
 quindi il chiamante che legge la firma della funzione sa che solo per un motivo di efficienza non si va a duplicare il vector e che non si va a modificare il vector
 Se dentro al corpo una funzione dove si è passato il vettore come parametro const lo si va a modificare, il compilatore restituisce un errore
 */

// gli ambienti delle funzioni vengono stanziati durante l'esecuzione del programma (dinamicamente)
//  l'ambiente della funzione vuol dire allocare tutti i parametri formali (passati per copia) e poi allocare tutte le variabili locali della funzione
//  l'ambiente si crea con la chiamata della funzione e si distrugge (/viene rimosso dalla memoria) con il termine della funzione della funzione

// funzione che cerca, decide se un elemento è presente nel vector
bool presente(int x, const vector <int> &v) // passaggio per const reference (const vector <int> &v) pk non ci interessa modificare v
{
    // nel caso esistenziale si parte con il flag a false e lo metto a true appena trovo qualcosa che soddisfa la mia proprietà
    bool flag = false;
    for(int y : v)
    {
        if(y == x)
            flag = true;
    }

    /*
    int i = 0;
    while(!flag && i < v.size()){
        if(v.at(i) == v)
            flag = true;
        i++;
    }
    */

    return flag;
}


bool tuttipari(const vector<int> &v)
{
    // nel caso universale assumo che sia true e poi vado a cercare un controesempio ovvero un oggetto dentro alla mia collezione che non soddisfi la mia proprietà
    bool pari = true;
    for(int elemento : v)
    {
        // pari = pari && (elemento % 2 == 0);
        if(elemento % 2 != 0)
            pari = false;
    }
    return pari;
}


bool isprime(int n)
{
    // proprietà univesale (ogni numero non è un divisore, quindi devo trovare un divisore)
    if(n > 1)
    {
        bool prime = true;
        for(int i = 2; i < n-1; i++)
        {
            if(n % i == 0)
                prime = false;
        }
        return prime;
    } else  
        return false;
}

/* funzione che trova il valore massimo
si inizializza la variabile massimo con il primo elemento della collezione e poi si scorrono la rimanente parte della collezione, 
 per vedere se c'è un elemento più grande del massimo che ho trovato
Idem per trovare il valore minimo
Problema non definito se la collezione è vuota
*/



// ALGORITMI DI ORDINAMENTO
/*
    0   -----
        |   |
        |   |       parte ordinata
        |   |
    -------------   soglia
        |   |
        |   |       parte disordianta
        |   |    
    n-1 -----

gli elementi nella posizione da 0 a soglia-1 sono ordinati e più piccoli degli elementi nella parte disordinata
 nella posizione da soglia a n-1
*/

// INSERTION SORT o SELCTION SORT (bha uuuuuuuuu)
void ordine_IS(vector<int> &v)
{
    for(int soglia = 0; soglia < v.size()-1; soglia++)      // -1 pk l'ultimo elemento è già ordinato
    // si vuole spingere la parte ordinata sempre più grande e comprimere la parte disordinata in una posizione sempre più piccola
    {
        // prendi il più piccolo della posizione soglia v.size()-1 e mettilo in posizione soglia
        int posmin = soglia;
        for(int j = soglia+1; j < v.size(); j++)
        {
            if(v.at(j) < v.at(posmin))
                posmin = j;                                 // in posmin la posizionoe dell'elemento più piccolo della parte disordinata
        }
        int c = v.at(soglia);
        v.at(soglia) = v.at(posmin);
        v.at(posmin) = c;
    }
}
// si trova l'elemento più piccolo della parte disordinata (con lo scorrimento e poi lo scambio) e lo si scambia con la posizione soglia

// SELECTION SORT
void ordine_IS(vector<int> &v)
{
    for(int soglia = 0; soglia < v.size()-1; soglia++)
    {
        int posmin = soglia;
        for(int j = soglia+1; j < v.size(); j++)
        {
            if(v.at(j) < v.at(posmin))
                posmin = j;
        }
        int c = v.at(soglia);
        v.at(soglia) = v.at((posmin));
        v.at(posmin) = c;
    }
}

/*
    0   -----
        |   |
        |   |       parte ordinata
        |   |
    -------------   soglia
    |-->|___|
    |   |   |       
    |   |   |
    |   |   |       parte disordianta
    |   |___|
    |   |___|
    |   |___|
    |---|-  |    
    n-1 -----

si parte dal fondo dell'array, si controllano gli ultimi due elementi, prendere il più piccolo di questi due elementi e metterlo nella
 posizione appena sotto la soglia, ossia se due elementi sono ordinati li lascio così come sono, se sono disordinati li scambio

    5--------| 1
    1-----| 5| 5
    3-| 2-|    2
    2-| 3      3

Il bubble sort accede agli elementi della memoria che sono sempre contigui
Il selection sort confronta celle di memria che sono in posizioni distanti tra loro (diversamente dal bubble sort)
*/

// BUBBLE SORT
void ordine_BS(vector<int> &v)
{
    // la soglia parte da 0 e scende verso il basso
    for(int soglia = 0; soglia < v.size()-1; soglia++)
    {
        // parte dal fondo e sale fino alla soglia
        for(int j = v.size()-1; j > soglia; j--)
        {
            // se l'elemento sotto è più piccolo di quello sopra, li scambio
            if(v.at(j) < v.at(j-1))
                swap(v.at(j), v.at(j-1));
        }
    }
}
// la soglia va verso giù e il ciclo più interno che scorre dal basso verso l'alto