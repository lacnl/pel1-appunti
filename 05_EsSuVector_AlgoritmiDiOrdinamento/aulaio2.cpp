#include <iostream>

using namespace std;

/* esercizio
Cambia il bubble sort facendo si che la parte ordinata sia sotto la soglia 
        0   -----
    |       |   |
    |       |   |       parte disordinata
    |       |   |
    |   -------------   soglia
    |       |   |
    |       |   |       parte ordianta
    V       |   |    
        n-1 -----
*/

// l'elemento va dall'alto verso il basso e la soglia dal basso verso l'alto

void bubblesort(vector<int>& v)
{
    // la soglia dal basso sale verso l'alto
    // si da per scontato che la parte da soglia in avanti sia già ordinata, perchè all'inizio la parte ordinata deve essere vuota
    //  "si parte da presupposto che sia tutto in disordine e si controlla dal primo all'ultimo"
    // l'elemento in soglia fa parte dell'insieme disordinato in questo caso 
    //  (se avessi voluto fare che soglia è incluso nella parte orinata, si sarebbe dovuto far partire soglia da v.size())
    for(int soglia = v.size()-1; soglia > 0; soglia--)
    {
        // l'elemento da confrotntare scendo verso il basso
        // se la parte disordinata va da 0 a soglia(compresa) allora i deve scorrere da 0 a soglia-1(compreso)
        //  pk l'ultimo scambio/controllo viene fatto tra la posizione i e la posizione i+1
        for(int i = 0; i < soglia; i++)                     // o (int i = 0; i <= soglia-1; i++)
        {
            // se l'elemento sopra è più grande si quello sotto swap
            if(v.at(i) > v.at(i+1))
                swap(v.at(i), v.at(i+1));
        }
    }
}




/* esercizio
se scorrendo la parte disordinata non effettuo nessuno scambio, allora la parte disordinata è in realtà ordinata, 
 quindi tutto il vettore è ordinato e posso terminare l'algoritmo
*/

// nel ordinamento con bubble sort, se il ciclo interno non effettua nessuno swap, allora considero che l'array è ordinato
//  e si può interrompere l'esecuzione del programma

// proprietà esistenziale (serve un flag boleano inizializzato a false, ogni volta che si trovano due numeri che non sono ordinati e si eseguen lo swap si mette il flag a true)
void ordina(vector<int> &v)
{
    bool flag = true;
    for(int soglia = v.size()-1; soglia > 0 && flag; soglia--)  // trasformare questo for in while per rispettare l'uso preferenzaiale dei cicli
    {
        flag = false;
        for(int i = 0; i < soglia; i++)
        {
            if(v.at(i) > v.at(i+1))
            {
                swap(v.at(i), v.at(i+1));
                flag = true;
            }
        }
    }
}
//-----------------------------------------------------------------------








//es1: cambia il bubble sort facendo si che la parte ordinata sia sotto la soglia 
void bubbleSort(vector<int> &v) { /*La funzione bubbleSort prende un vettore di interi per riferimento (&) e ordina i 
                                    suoi elementi in modo crescente.
                                    Passare per riferimento significa che eventuali modifiche al vettore all'interno della 
                                    funzione influenzeranno il vettore originale.*/
   
    for (int soglia = v.size() - 1; soglia > 0; soglia--) { /* Ciclo esterno: iteriamo dalla fine del vettore fino al primo
                                                               elemento; 
                                                               'soglia' rappresenta il limite superiore della parte 
                                                               disordinata del vettore.*/

        for (int j = 0; j < soglia; j++) { /* Ciclo interno: scorriamo gli elementi dalla posizione 0 fino alla soglia; 
                                              j rappresenta l'indice corrente.*/
                                             
            
            if (v.at(j) > v.at(j + 1)) { /*Controlliamo se l'elemento corrente è maggiore dell'elemento successivo.
                                           Se l'elemento in posizione 'j' è maggiore di quello in 'j + 1', significa 
                                           che sono disordinati e devono essere scambiati.*/

                swap(v.at(j), v.at(j + 1)); /* Eseguiamo lo scambio degli elementi. La funzione 'swap' scambia i valori 
                                               degli elementi nelle posizioni specificate.*/
            }
        }
    }
    // Al termine della funzione, il vettore 'v' sarà ordinato in ordine crescente.
}




/* es2: se scorrendo la pt disordinata non effettuo nex scambio, allora la pt disordinata è in realtà ordinata quindi 
tt il vettore è ordinato e posso terminare l'algoritmo.

Per ottimizzare l'algoritmo di Bubble Sort, possiamo aggiungere un flag per verificare se abbiamo fatto degli scambi 
durante un passaggio. Se non abbiamo effettuato alcuno scambio, significa che l'array è già ordinato e possiamo terminare 
l'algoritmo*/

void optimizedBubbleSort(vector<int> &v) { /* Prende un vettore di interi per riferimento e ordina i suoi elementi in modo
                                              crescente utilizzando una versione ottimizzata dell'algoritmo Bubble Sort.*/

    bool scambiato; //Dichiarazione di una variabile booleana per monitorare se sono stati effettuati scambi

    
    for (int soglia = v.size() - 1; soglia > 0; soglia--) { //Ciclo esterno: iteriamo dalla fine del vettore fino al primo el
        scambiato = false; // Resetta il flag per ogni passaggio, inizializzandolo a false

        
        for (int j = 0; j < soglia; j++) { /* Ciclo interno: scorriamo gli elementi dalla posizione 0 fino alla soglia.
                                            'j' è l'indice corrente che ci permette di accedere agli elementi del vettore*/

            
            if (v.at(j) > v.at(j + 1)) { /* Controlliamo se l'elemento corrente è maggiore dell'elemento successivo,
                                            se l'elemento in posizione 'j' è maggiore di quello in 'j + 1', sono 
                                            disordinati e devono essere scambiati*/

                
                swap(v.at(j), v.at(j + 1)); //Eseguiamo lo scambio degli elementi
                
                scambiato = true; //La funzione imposta il flag a true se è avvenuto uno scambio
            }
        }

        // Controlliamo se non ci sono stati scambi durante questo passaggio
        if (!scambiato) break; // Se il flag è ancora false, significa che il vettore è già ordinato, quindi terminiamo l'algoritmo
    }
    // Al termine della funzione, il vettore 'v' sarà ordinato in ordine crescente
}