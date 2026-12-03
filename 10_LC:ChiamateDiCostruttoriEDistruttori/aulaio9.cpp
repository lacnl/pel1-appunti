#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Foo {
    public:
        Foo();
        ~Foo();

        // dicharazione dei metodi
        void print();               // stampa lo stato della classe (stamap contenuto di x)
        void set(int a);            // consente di impostare in contenuto 
    
    private:
        //int x;
        //vector<int> v;              // classe dentro la classe
        int* x;
};
/*
CLASSE DENTRO ALLA CLASSE
E se lo stato di questa classe qui contenesse a sua volta una classe?
  Lo stato di questo è un vector, lo stato è a sua volta una classe
Cosa succede ai costruttori? Viene chiamato il costruttore di vector?
 Certo, ricorsivamente. Ogni volta che istanziate un oggetto si crea un ventaglio di costruttori ricursivamente che istanza tutto e il distruttore si rimangia tutto
*/


/*
Costruttore e distuttore sono metodi pubblici 
COSTRUTTORE
Il costruttore non ritorna nessun tipo ovvero void
Ha lo stesso nome della classe 

DISTRUTTRORE
Il distuttore è simile al contruttore ma è anticipato dalla tilde ~
*/

// costruttore di default
 Foo::Foo()
{
    x = new int;            // la new lavora su un tipo primitivo (int) che non ha costuttore 
    // se fosse x = new vector;   la new alloca lo spazio necessario a contenere tot oggetti foo e chiama il costruttore per ogni oggetto
    // si chiama il costruttore del tipo che si sta allocando
    *x = 0;
    //x = 0;                // il campo locale di mv1 e mv2 viene impostato a 0
    std::cout << "Chiamato costruttore di default" << std::endl;
}
/* Il costuttore viene chiamato due volte perchè dentro al main si hanno due oggetti (mv1 e mv2)
 quindi viene chiama il costuttore per l'oggetto mv1 e per l'oggetto mv2 */

// distruttore
Foo::~Foo()
{
    std::cout << "Distruttore di classe con x = " << *x << std::endl;
    delete x;               // per evitare il memory leaking
    // se c'è un vettore chiama il distruttore per ogni oggetto di vt

    //std::cout << "Distruttore di classe con x = " << x << std::endl; 
}
/* Il distuttore di mv2 viene fatto prima del distuttore di mv1 perchè gli oggetti sono nello stack (memoria dinamica), che scorre in modo 
 opposto rispetto alla creazione

  Le variabili mv1 e mv2 andranno a morire quando si chiude il blocco entro cui sono state definite  */


// definizione dei metodi
void Foo::print() {     // il metodo print appartiene alla classe Foo
    std::cout << *x << std::endl;
}

void Foo::set(int a) {
    *x = a;
}

/*
int prova(){
    globale.set(10);                    // da errore pk si vuole accedere alla variabile globale prima che essa esista
}*/
/* VARIABILE GLOBALE
La variabile globale cominciano a vivere prima dell'esecuzione del programma, vengono istanziati subito quando vengono allocati
L'allocazione di globale è la prima cosa che succede in un programma
La variabile globale viene distrutta dopo la terminazione del programma quando si esce dallo scope della main
*/
Foo globale;


int main() {
    std::cout << "Inizio del programma" << std::endl;

    /*
    // " { crea un blocco scope locale""
    {
        Foo mv1, mv2;                   // mv1, mv2 sono due oggetti di tipo Foo messi dentro lo Stack
                                        //  si creano in memoria due variabili x una associata a mv1 e una associata a mv2
        mv1.set(12);                    // assegna il valore 12 alla x associata a mv1 
        mv2.set(23);                    // assegna il valore 23 alla x associata a mv2

        // mv2.x = 23;     non è consentito pk x è un membro/campo privato della classe e tutto ciò che sta fuori dalla classe non deve avere accesso alla x
        //                   se ne accorge il compilatore 

        mv1.print();                    // stampa 12
        mv2.print();                    // stampa 32
    } 
    // " con } si esce dal blocco e gli oggetti crati dentro allo scope muoiono / viene chiamato il distruttore"



OGGETTO DINAMICO
// se alloco un oggetto o istanza di classe con la new vienen chiamato costruttore, se la dealloco con la delate viene chiamata distruttore (?)
    Foo* pf = new Foo;                  // crea un oggetto dinamico e chiama il costruttore
    // per accedere all'oggetto puntato da pf bisogna fare *pf.print / *pf.set
    //  per evidare "* ."" si usa l'operatore "->"
    pf->set(100); //uso freccia e no . perche è puntatore mentre myv1 e myv2 sono oggetti di tippo fu nello stack, a questa riga creo due ogg, un puntatore nello stack e l'altro di tipo fu in mem dinamica. 
    pf->print();

    // tutto ciò allocato con la new deve essere deallocato con la delete
    delete pf;                          // chiama il distruttore


    vector<int> vt(10);                 // crea un vettore di 10 elementi full
                                        //  il vettore vt è un oggetto, il costurttore e distuttori vengono quindi chiamati solo una volta

    vector<Foo> vtr(10);                // crea un vettore di 10 elementi che sono oggetti di tipo Foo
                                        //  il vettore vtr è un oggetto, e il vettore deve chiamare il costruttore di Foo 10 volte per creare ognuno di quei 10 oggetti
    */

    Foo x;                              // oggetto locale di tipo Foo sullo Stack, chiama in automatico il costuttore di default di Foo
    
    vector<Foo> vt(10);                 // oggetto vector sullo stack che contiene oggetti di tipo Foo
                                        //  e che chiama il costuttore dell classe vector che si occupa di allocare spazio per 10 oggetti e chiama il costtuttore di Foo 10 volte

    std::cout << "Fine del programma" << std::endl;
    return 0;
}

/* malloc vs new
MALLOC 
    alloca un'area di memoria sapendo soltanto qual è il numero di Byte che deve allocare e restituisce un puntatore generico
    è una funzione della standard library del C, dunque bisogna importarla con la stdlib.h, questa è la ragione per cui non ha nessun tipo (?)
    non riesce a chiamare i costuttori in maniera automatica
NEW 
    è tipata, vuol dire che gli specifico come parametro un tipo (restituisce il puntatore correttamente)
     non serve dire alla new quanto grande è Foo, si arrangia la new a capirlo e restituisce un puntatore a Foo, non serve fare nessun casting
    è un operatore del linguaggio
    riesce a chiamare i costuttori in maniera automatica quando si istanzia una struct o una classe
*/

/*
Esecuzione del programma:
    - creazione oggetto globale
    - chiamata al costuttore per l'oggetto globale

    - "Inizio del programma"

    - creazione dell'oggetto x
    - chiamata al costuttore di Foo per x

    - creazione dell'oggetto vt
    - chiamata al costuttore di vector, che scatena:
        - 10 chiamate al costruttore di Foo di fila per creare i 10 oggetti

    - "Fine del programma"

    (Distruzione in ordine inverso LIFO)
    - chiamata al distruttore di vector per vt, che scatena:
        - 10 chiamate al distruttore di Foo di fila

    - chiama al distuttore di Foo per x

    - chiamata al distruttore per l'oggetto globale
*/