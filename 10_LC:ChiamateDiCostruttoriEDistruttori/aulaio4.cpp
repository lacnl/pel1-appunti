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
        int x;
};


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
    x = 0;              // il campo locale di mv1 e mv2 viene impostato a 0
    std::cout << "Chiamato costruttore di default" << std::endl;
}
/* Il costuttore viene chiamato due volte perchè dentro al main si hanno due oggetti (mv1 e mv2)
 quindi viene chiama il costuttore per l'oggetto mv1 e per l'oggetto mv2 */

// distruttore
Foo::~Foo()
{
    std::cout << "Distruttore di classe con x = " << x << std::endl; 

}
/* Il distuttore di mv2 viene fatto prima del distuttore di mv1 perchè gli oggetti sono nello stack (memoria dinamica), che scorre in modo 
 opposto rispetto alla creazione

  Le variabili mv1 e mv2 andranno a morire quando si chiude il blocco entro cui sono state definite  
*/


// definizione dei metodi
void Foo::print() {     // il metodo print appartiene alla classe Foo
    std::cout << x << std::endl;
}

void Foo::set(int a) {
    x = a;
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

    // " { crea un blocco scope locale""
    {
        Foo mv1, mv2;                   // mv1, mv2 sono due oggetti di tipo Foo
                                        //  si creano in memoria due variabili x una associata a mv1 e una associata a mv2
        mv1.set(12);                    // assegna il valore 12 alla x associata a mv1 
        mv2.set(23);                    // assegna il valore 23 alla x associata a mv2

        // mv2.x = 23;     non è consentito pk x è un membro/campo privato della classe e tutto ciò che sta fuori dalla classe non deve avere accesso alla x
        //                   se ne accorge il compilatore 

        mv1.print();                    // stampa 12
        mv2.print();                    // stampa 32
    } 
    // " con } si esce dal blocco e gli oggetti crati dentro allo scope muoiono / viene chiamato il distruttore"


    std::cout << "Fine del programma" << std::endl;
    return 0;
}

/*
Esecuzione del programma:
    - creazione oggetto globale
    - chiamata al costuttore per l'oggetto globale

    - "Inizio del programma"

    - creazione oggetto mv1
    - chiamata al costuttore per l'oggetto mv1 che mette la x di mv1 a 0
    - creazione oggetto mv2
    - chiamata al costuttore per l'oggetto mv2 che mette la x di mv2 a 0

    - chiamata al metodo set di mv1
    - chiamata al metodo set di mv2

    - chiamata al metodo print di mv1
    - chiamata al metodo print di mv2

    - chiamata al distruttore per l'oggetto mv2
    - chiamata al distruttore per l'oggetto mv1

    - "Fine del programma"

    - chiamata al distruttore per l'oggetto globale
*/