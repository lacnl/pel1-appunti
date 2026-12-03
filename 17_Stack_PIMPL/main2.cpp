// lezione 18 - 7 marzo 26

#include<iostream>
#include"PIMPL_stack.hpp"

int main(){
    stack s;

    for(int j = 0; j < 1000; j++){
        for(int i = 0; i < 10000; i++){
            s.push(6);
            s.push(12);
            s.push(43);
        }
    }

    while(!s.is_empty()){
        s.pop();
    }

    return 0;
}

/* ??? non so se ho capiro bene ???
Vettore
Avendo scelto il PIMPL quando si va ad accedere all'elemento del vector bisogan ogni volta seguire il puntatore del pimpl per andare a prendere il 
vector e poi il puntatore dentro la struttura vector della standard library per andare ad accedere all'elemento dentro al vettore. 
Quindi ogni volta si fanno due passaggi in memoria.

Lista
La lista ha sempre un unico passaggio in memoria perchè si va sempre a lavorare in testa alla lista. 
Per questo facendo la metà dei passaggi in memoria rispetto all'implementazione con il vettore, per questo programam è più efficiente scegliere 
l'implementazione con lista. 

PIMPL peggiora l'efficienza dei programmi. */