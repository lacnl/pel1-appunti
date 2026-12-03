// File header che va bene sia per stack_list.cpp che per stack_vect.cpp
// File header contiene tutte le dichiarazioni e la definizione della classe stack
// Nel header file non compare l'implementazione dello stato della classe.
// Lo stato della classe è un puntatore (solitamente chiamato Impl)

/*
Idioma PIMPL (Pointer to Implementation)
Oggetto / tipo che ha dimensione sempre uguale indipendentemente dai suoi dettagli.
Lo stato è un puntatore a una struttura
 Nel idioma pimpl per nascondere la parte privata della classe si dice che la parte privata della classe è costituita da 
 un unico puntatore ad una struttura che si chiama Impl (sta per implementazione).
*/

// Definizione della classe stack
class stack{
    public:
        stack();
        stack(const stack& s);
        ~stack();

        void push(int x);
        void pup();
        int top() const;

        bool isempty() const;

    private:
        struct Impl;                                // dichiarazione di tipo, dice che esiste una struttura Impl
                                                    // non è uno stato della classe pk dice al compilatore che da qualche parte esiste Impl come concetto ma ora non occupa spazio 
        Impl* pimpl;                                // Variabile puntatore
                                                    // essendo l'unica variabile rappresenta lo stato della classe e garantisce che la sua dimensione sia fissa 
};