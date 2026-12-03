// lezione 17 - 30 aprile 26 + lezione 18 - 7 marzo 26

// File sorgente
// contiene solo il main
// Il file main.cpp è completamente blind rispetto all'implementazione della struttura dati che sta utilizzando

#include<iostream>

#include"stack_list.hpp"                                 // stack.hpp è un header file creato da noi
//#include"stack_vec.hpp"
// si può includere solo una delle implementazioni alla volta

/* Se si fa la somma delle dimensioni dei campi della struct, il risultato sara minore uguale alla dimensione efettiva della struct
Questo succede per motivi di efficieneza è più facile accedere a oggetti memorizzati in indirizzi di memoria pari invece che dispari,
quindi se si mette dentro ad una struct un char seguito da un intero è molto probabile che l'ottimizzatore compilatore metta un byte di padding
tra il char e l'int in modo tale che l'intero cominci da un indirizzo pari. 
(Invece se si allocassero due variabili all'inteno di un vettore, esse vegono messe contigue. Questa contiguità permette l'accesso diretto)*/


int main(){
    stack s;                                        // stack s è una variabile locale, quindi allocata nello stack
                                                    //  lo stato di questa classe viene allocato nello stack (lo stato della classe è il puntatore head)
                                                    //  / quando si dichia un oggetto di tipo stack nello stack viene alocato un puntatore
                                                    /* Per le variabili locali (Stack) e per le variabili globali (Area Dati) la dimensione degli oggetti da allocare deve essere nota stativamente, 
                                                        ovvero a tempo di compilazione. Il compilatore deve sapere esattamente quanti byte riservare.
                                                       Per la memoria dinamica (Heap) tutto ciò che viene allocato dinamicamente non richiede che la dimensione sia nota a compile time, ma può
                                                        essere decisa e conosciuta a tempo di esecuzione. */
                                                    // lo stack ha politica Last In First Out
    s.push(2);                                      // stack: [2] il 2 è in cima
    s.push(15);                                     // stack: [15, 2] il 15 è in cima
    s.push(43);                                     // stack: [43, 15, 2] il 43 è in cima

    while(!s.isempty()){
        std::cout << s.top() << std::endl;          // stampa l'elemento in cima 
        s.pop();                                    //  e poi lo elimina: [43, 15, 2] -> [15, 2] -> [2]
    }
    return 0;
}


/*
main della lez 18 - 7 marzo 26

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
*/
