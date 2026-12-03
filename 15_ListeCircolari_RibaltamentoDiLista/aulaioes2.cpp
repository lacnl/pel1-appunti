// lezione 15 - 23 aprile 26

#include <iostream>
#include <vector>
#include <string>

using namespace std;

/*
Funzione che inverte la lista senza duplicare la lista
    1 -> 5 -> 7 -> 9
    9 -> 7 -> 5 -> 1 
*/

void flip(Cella*& l){
    // ipotesi induttiva: si riesce a ribaltare una lista più corta rispetto a quella di partenza
    // si toglie il primo elemento della lista / nascondo la ricorsione al primo elemento, ribalto il resto e l'elemento lo si raiggiunge infondo
    if(l != nullptr && l->next != nullptr){         // lista non vuota e lista con più di un elemento
        Cella* nuova = l->next;                     // puntatore al resto della lista
        flip(nuova);
        l->next->next = l;                          // l'elemento dopo punta all'elemento prima 
        l->next = nullptr;                          // l'ex primo elemento diventa l'ultimo, quindi il suo next deve essere nullptr
        l = nuova;                                  // l che è il puntatore alla testa deve essere uguale al puntatore alla nuova cella
    }
}

/*
      ----
    l | -|--|
      ----  |    -----------     -----------     -----------   
            |----|-> 1 |  -|-----|-> 2  | -|-----|-> 3  | -|-----> nullptr
                 ----------      -----------     -----------

                            ----                            ----
                          l | -|--|                   nuova | -|--|
                            ----  |                         ----  |
                                  |    -----------             ---↓-------
                                  |----|-> 2 |  -|-------------|-> 3  | -|-----> nullptr                  l->next->next = l
                                      ----------              -----------
                          
                            ----                            ----
                          l | -|--|         nullptr   nuova | -|--|
                            ----  |            ↑            ----  |
                                  |    --------|--             ---↓-------
                                  |----|-> 2 |  -|-------------|-> 3  | -|-----|                          l->next = nullptr         
                                       ---↑-------             -----------     |
                                          |                                    |
                                          |------------------------------------|

                            ----                            ----
                          l | -|--|         nullptr   nuova | -|--|
                            ----  |            ↑            ----  |
                                  |    --------|--             ---↓-------
                                  |    |   2 |  -|-------------|-> 3  | -|-----|                          l = nuova          
                                  |    ---↑-------             ---↑-------     |
                                  |       |                       |            |
                                  |       |-----------------------|------------|
                                  |                               |
                                  |-------------------------------|
____________________________________________________________________________________________

    ----                                                    ----
  l | -|--|                                 nullptr   nuova | -|--|
    ----  |                                    ↑            ----  |
          |    -----------             --------|--             ---↓-------
          |----|-> 1 |  -|-------------|-> 2 |  -|-------------|-> 3  | -|-----|                          l->next->next = l  
               -----------             ---↑-------             -----------     |
                                          |                                    |
                                          |------------------------------------|

    ----                                                    ----
  l | -|--|         nullptr                           nuova | -|--|
    ----  |            ↑                                    ----  |
          |    --------|--             -----------             ---↓-------
          |----|-> 1 |   |             |   2 |  -|-----|       |   3  | -|-----|                          l->next = nullptr            
               ---↑-------             ---↑-------     |       -----------     |
                  |                       |            |                       |
                  |                       |------------|-----------------------|
                  |                                    |
                  |------------------------------------|

    ----                                                    ----
  l | -|--|         nullptr                           nuova | -|--|
    ----  |            ↑                                    ----  |
          |    --------|--             -----------             ---↓-------
          |    |   1 |   |             |   2 |  -|-----|       |   3  | -|-----|                          l = nuova
          |    ---↑-------             ---↑-------     |       ---↑-------     |
          |       |                       |            |          |            |
          |       |                       |------------|----------|------------|
          |       |                                    |          |
          |       |------------------------------------|          |
          |                                                       |
          |-------------------------------------------------------|
                                                       
*/

// Il costo per ribaltare una lista di n elementi è lineare
//  se si fosse deciso di scrorrere le lista e non di usare un altro puntatore il costo sarebbe stato quadratico e si sarebbero fatto n scorrimenti