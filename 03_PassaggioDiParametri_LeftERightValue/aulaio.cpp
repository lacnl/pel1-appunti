// lezione 3 - 10 marzo 26
#include <iostream>

// PASSAGGIO DEI PARAMETRI
// in C il passaggio per parametri è esclusivamente per copia

using namespace std; 

void swap(int a, int b)
{
    int c = a;
    a = b; 
    b = c;
    
    // l'ambiente della funzione swap in questo caso contiene due parametri formali che sono a e b di tipo intero e contiene la variabile locale c
    // l'ambiente della funzine viene creato ad ogni chiamata della funzione e distrutto al termine della chiamata della funzione
    //  / quindi questi ambienti sono ambienti automatici che vengono automaticamente allocati ad ogni chiamata della funzione durante la fase di 
    //  esecuzione del programma
    //  e vengono distrutti, liberati dalla memoria ogni volta che termina l'esecuzione della funzione

}

int main()
{
    int x = 3;
    int y = 5;

    swap(x, y);     // x e y sono parametri effettivi e right value (quello che conta dei due parametri è il loro valore, non dove sono memorizzati)
    // il valore che viene calcolato in fase di esecuzione viene copiato dentro l'ambiente della funzione swap
    //  la chiamata alla funzione crea l'ambiente della funzione swap


    cout << x;
    cout << y;
    // stampa 3 e 5 perchè nel passaggio per copia i parametri effettivi sono right value

    return 0;
}

// -------------------------------------------------------------------------------------------------
struct st{
    int a;
    int* b;                         //int b[20];     20 interni, non è un puntatore è un vettore
    double c;
};
// st x;    si può chiamare st x senza la keyword struct (diversamente da C)

// se avessimo int a; int b; double c; vengono copiati almeno 16 Byte dal parametro al parametro effettivo

// non è vero che una strut ha la dimensione di una variabile strut 
// la struct ha la dimensione della somma dei suoi cambi come dimensione non è una cosa che nè C++ nè C garantisce, garantisce che è almeno grande
//  quanto lo sono i suoi campi perché può decidere di inserire dei caratteri di padding all'interno, 
//  (siccome c'è maggiore efficienza per lo spostare indirizzi pari o multipli di quattro dalla memoria al registro quello che tende a fare 
//  il compilatore è  allocare quei campi 
//   in modo tale che ciascuno cominci in un multiplo di due o di quattro)

// quando si fa il passaggio per copia si sta spostando 21 interi e 1 double



void foo(st par)
{
    par.a = 12;
    par.b[0] = 33;
    par.c = 3.14;

    free(par.b);        // crea un puntatore orfano     // problema di ownership 
}

int main()
{
    st x;               // l'area di memoria di x sullo stack contiene spazzatura

    x.b = (int*) malloc (sizeof(int) * 20);             // sizeof viene valutato staticamente (ovvero in compilazione)
    // in fase di compilazione l'operatore sizeof deve sapere quanto grande è l'oggetto che deve valutare
    // siccome la malloc avviene in esecuzione, crea una variabile dinamica (allocata durante l'esecuzione) che può essere di arbitraria dimensione
    // la sizeof applicata a st non può tenere conto di quanto è allocato dalla malloc, dirà che la st è grande un intero, un puntatore e un double

    foo(x);             // passa alla foo una copia di x e foo modifica solo la copia e non l'originale

    cout << x.a;        // sto facendo l'output di un valore imprecisato perché la x non è inizializzata e quindi il comportamento è imprevvedibile
}

/*
SHALLOW COPY (copia superficiale)
foo:
          -------
    par.a |  ★  |
          -------
          -------
    par.b |  α -|------------------------
          -------                       |
          -------                       |
    par.c |  •  |                       |
          -------                       |
                                        ↓
                                      -------------------------
                                      |   |   |   |   |   |   |
_______________________________       -------------------------
main:                                   ↑
          -------                       |
      x.a |  ★  |                       |
          -------                       |
          -------                       |
      x.b |  α -|------------------------
          -------
          -------
      x.c |  •  |
          -------

quando ho un puntatore all'interno di una struct copio il valore del puntatore (ma non l'oggetto puntato) creo puntatori confluenti
/ viene copiato il puntatore ma non viene duplicata la lista quando la si passa
(Il passaggio per indirizzo ha a cha vedere con il valore e non l'oggetto)
Nel momento in cui modifico l'oggetto puntato tramite il suo puntatore sto sto modificando lo stesso oggetto puntato dal puntatore confluente 
 che se ne sta nel chiamante

Il passaggio per indirizzo garantisce che si possa andare a modificare il contenuto di a, il contenuto di b e il contenuto di c, 
 quindi il passaggio per indirizzo non ha a che vedere con quello che succede all'oggetto puntato da B ma ha a che vedere con il valore di B

DEEP COPY
non copio il valore del puntatore ma copio il valore dell'oggetot puntato 
modifico la copia di un oggetto, il chiamante non se ne accorge

foo:
          -------
    par.a |  ★  |
          -------
          -------                         -------------------------
    par.b |  α -|-----------------------→ |   |   |   |   |   |   |
          -------                         -------------------------
          -------          
    par.c |  •  |          
          -------          
_______________________________
main:                      
          -------
      x.a |  ★  |          
          -------          
          -------                          -------------------------
      x.b |  α -|------------------------→ |   |   |   |   |   |   |
          -------                          -------------------------
          -------
      x.c |  •  |
          -------
*/


/* man getline
Alloco una stringa in maniera dinamica, fai un guess/stima di quanto potrebbe servirti (es. 100B). 
Alla getline passi un puntatore al puntatore all'area di memoria (double pointer), la getline acquisisce l'input: se ci sta dentro (es dentro ai 100B) 
 restituisce. Altrimenti se non ci sta dealloca la memoria dinamica iniziale che si ha allocato, rialloca più memoria per farci stare l'input e 
 restituisce l'oggetto puntato; questo vuol dire che alla getline non devo passare un puntatore all'area di mem dove deve scrivere, perchè potrebbe 
 modificare il puntatore che gli si passa e per fargli modificare il puntatore che gli si passa si deve passare un puntatore ad un puntatore, per 
 leggere la stringa, 
 (quando la getline modifica la dimensione dello spazio da noi allocato aumentandolo non c'è modoo di sapere quanto è grande l'area puntata (sizeof 
 non si può usare pk opera staticamente))
Il secondo parametro della getline è un puntatore ad un intero che contiene il numero di byte che noi abbiamo collocato e alla fine dell'esecuzione 
 della getline questo conterrà il numero di byte che la gerline ha allocato per noi
Quindi per leggere la stringa si deve passare il puntatore ad un puntatore all'area di memoria da noi allocata e un puntatore ad una variabile 
 intera in cui voi ci avete scritto dentro quanti byte avete allocato
*/

/*
NEW 
per allocare un oggetto dinamico

new vs malloc
1. la new è un operatore del linguaggio (non si può chiamare una variabile new, perchè new è una keyword del c++) e la malloc è una funzione di 
libreria
2. siccome la new è un operatore è tipata, quello su cui lavora la new è un tipo 
 la malloc restituisce un puntatore generico (*), mentre la new restituisce un puntatore tipato (int*) 
 (no casting di tipo con la new)

DELETE
*/
int* a;         // in c++, pk il tipo è int*, * fa parte del tipo non dell'identificatore (a) (si preferisce fare due righe per due identificazioni)
// int *a;         in c, pk se faccio int *a, b; a è ptr a intero e b è intero

a = new int;    // non inizializza la memoria 
// a = new int [20];    alloca 20 oggetti di tipo int in modo contiguo, restituisce il puntatore al primo Byte della sequenza dei 20 int allocaati

delete a;       // non cambia il contenuto di a come la free (bisogna metterlo a null)
// delete[] a;          elimina l'area di memoria quinidi i 20 oggetti, a non punta al singolo oggetto ma ad una sequenza di oggetti 
                // dopo la delete a è un puntatore orfano
a = nullptr;    // si può usare NULL per retrocompatibilità ma meglio nullptr


/*
GARBAGE COLLECTOR (C++ non ce l'ha)
programma che si attiva quando inizia a mancare la memoria e controlla nella sua tabella tutti gli oggetti che sono stati allocati in memoria e guarda nello stato del 
 programma durante l'esecuzione se ci sono dei puntatori a quello spazio di memoria. quando troca uno spazio di memoria che non è associato a nessun puntatore lo marca come librero, 
 quello spazio di memoria lì viene chiamato garbage
*/