// lezione 4 - 10 marzo 26
#include <iostream>

using namespace std; 

/* VETTORI E STINGHE
vector è una classe fornita dalla stadard library
il tipo del vettore è tra <>
 tra <> può esserci anche vector per essere un vector di vector
 il tipo è deciso staticamente

la dimensione può essere decisa dinamicamente

TEMPLATE
il vector è un tipo chiamato templetizzato, ovvero che fa uso dei templete 
il template è lo strumento tra parentesi <> che consente di stanziare un vettore di un tipo specifico, il tipo che specifico dentro <> deve essere
 noto staticamente
il template viene risolto in fase di compilazione

MECCANISMO DEI TEMPLATE
in C il codice è strettamente legato al tipo di dato: per applicare la stessa logica ad argomenti di tipo diverso è necessario duplicare e 
 riscrivere manualmente le funzioni, in C++ no
Il programmatore non scrive funzioni diverse in base al tipo, ne scrive una sola usando un nome inventato per il tipo 
 per convenzione il nome inventato è T (per Type) e funge da segnaposto. 
 Durante la compilazione, quando il compilatore incontra una chiamata a quella funzione, genera automaticamente una copia reale della funzione, 
 sostituendo tutte le T con il tipo specifico richiesto in quel momento
 (Nel codice eseguibile non esiste alcuna funzione generica: il compilatore provvede a generare e compilare tante copie fisiche della funzione 
 (chiamate istanziazioni) quanti sono i tipi di dato concreti passati come argomento durante le chiamate.)
*/

// STACK - memoria "statica" / automatica, automatica pk lo spazio viene creato e distrutto automaticamente ogni volta che si entra o si esce 
//  da una funzione, la variabile è nota in fase di compilazione
// HEAP - memoria dinamica, la variabile è nota in fase di esecuzione (si usa solo quando si vede esplicitamente la new o la malloc)

int main()
{
    // c'è retrocompatibilià quindi un vettore in C++ lo si può creare come lo si può creare in C
    int va[10];                 // alloca 40 Byte per gli interi (4 Byte * 10 elementi) in memoria statica (stack)
                                // non ci sono puntatori allocati 

    int* vb = new int [10];     // questa quantità può essere nota anche dinamicamente (in fase di esecuzione)
                                // alloca 40 Byte in mem dinamica (heap) + un puntatore (vb) che sta nello stack, quindi vengono allocati due oggetti 
    

    vector<int> v0;             // tipo del vettore tra <>, sta a dire che v0 è un vettore di interi
    vector<int> v(100);         // vettore di 100 elementi inizializzati a 0    (in C con int v[100] l'array non era inizializzato)
    // la dimensione la si può decidere dinamicamente e non staticamente come il tipo

    vector<double> vd;

    // per stamapre la dimensione di v, stamperà 100
    cout<<v.size();             // v può essere vista come una struct che contiene anche delle fuznioni oltre che a campi / variabili
                                // size è un metodo, ovvero una funzione che sta dentro ad una struct

    cout<<vd.size();            // 0

    v[3] = 12;
    cout<<v[3];                 // v[3] è right value (valore)
// OVERLOADING DEGLI OPERATORI, meccanismo del C++ che permette di "insegnare" al compilatore come utilizzare i normali operatori matematici o 
//  logici (+, -, ==, [], ...) su tipi di dato complessi creati da noi (classi o struct), invece che solo sui tipi base primitivi (int, float, ...)
    // sconsigliato usare [] perchè sono unsafe, se c'è un errore si legge/scrive in un area di mem non allocata/fuori dai limiti
    // meglio usare at, che blocca l'esecuzione del programma se si vuole accedere fuori dalla mem allocata controllando se la posizione è legittima
    cout<<v.at(3);
    v.at(3) = 12;               // v.at(3) è left value (posizione)
                                // firma della fuznione at: int& at(size_t pos);
                                //  la funzione at restituisce un nome alternativo (reference) per la posizione 3 / per l'oggetto 3 del vettore e 
                                //  li dentro ci si va a scrivere
                                //  quando restituisco una reference si ha l'effetto di porterci scrivere dentro senza dover dereferenziare

    v.resize(50);               // per cambiare la dimensione del vettore, 
                                //  se la dim nuova è più piccola della dim corrente, gli ultimi (50) elementi (coda dell'array) vengono buttati via
                                //  se è più grande, si allunga l'array e vengono aggiunti zeri alla fine dell'array

    v.push_back(23);            // aggiunge il 23 come 51-esimo elemento dell'array
    
    // i vector sono ad accesso diretto, ovvero per accederci devo sapere la loro posizione, per questo sono collocati in modo contiguo in memoria
    // le liste sono ad accesso lineare, per accedere a qualsiasi elemento bisogna sempre parteire dalla testa 
    // i vector (dati) sono in memoria dinamica (heap), in memoria dinamica le cose si possono spostare
    // lo stack è rigido può crescere e decrescere solo danna cima

    // l'array è caratterizzato da due grandezze: size e capacity
    //  la capacity è lo spazio massimo che è stato allocato per l'array nella memoria, quindi fintanto che la size è minore della capacity 
    //  si può allungare l'array senza avere costi di copiatura
    // (non serve sapere la capacity)

    /*
    esempio
    int& b = v.at(23);      // b contiene l'indirizzo del 24-esimo elemento del vector v
    v.resize(20);           // vector v si rimpicciolisce e tiene solo gli elementi 0-19, distruggendo quello che viene dopo
    b = 12;                 // b (è una reference) contiene ancora l'indirizzo della cella di mem distrutta e generea un comportamento indefinito
    quest'esempio crea un problema perchè crea una reference orfana
    */

}