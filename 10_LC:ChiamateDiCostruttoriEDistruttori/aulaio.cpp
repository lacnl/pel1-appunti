// lezione 10 - 2 aprile 26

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


// definizione dei metodi
void Foo::print() {     // il metodo print appartiene alla classe Foo
    std::cout << x << std::endl;
}

void Foo::set(int a) {
    x = a;
}


int main() {
    std::cout << "Inizio del programma" << std::endl;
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


    std::cout << "Fine del programma" << std::endl;
    return 0;
}