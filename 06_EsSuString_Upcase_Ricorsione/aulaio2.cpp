#include <iostream>
#include <vector>

using namespace std;

// RICORSIONE
/*
1 5 -3 4 6 9 12 7 2 -10
è possobile formare il 25 con la somma dei numeri dati dentro all'array usandoli al massimo una volta?

2^10 possibili somme
bisogna testare tutti i possibili sottoinsiemi dell'insieme 
/ bisogna testare ogni elemendo dell'insieme delle parti, la cardinalità dell'insiemde delle parti è 2^n el., 2^10
Ragionamento:
Ho l'1, l'1 ci sta o non ci sta nella somma, quindi può avere due possibili di valori nel risultato, o c'è o non c'è
il 5 o ci sta o non ci sta
quindi se lo compilo con quelli dell'uno, due erano dentro il primo elemento, due dentro al secondo, tutte le combianzioni possibili sono quattro
il -3 o ci sta o non ci sta, quattro combinazioni per altre due combinazioni da otto combinazioni...
quindi ogni volta che si aggiunge un numero, si deve raddoppiare il numero di combinazioni che si hanno.

Per generare le 2^10 possibili combinazioni:
si possono generare tutti gli elementi dell'insieme delle parti e poi sommare gli elementi di ciascuno di questi, 
    si, se fa 25
    no, se non ne trova neanche uno che fa 25


----------------------------------------------------------------------------------------------------------------------------------------
BITMASKING
Soluzione con le maschere a bit:
si prende un numero intero, l'intero so che ha 32 bit, prendo i 10 bit meno significativi e li metto tutti a zero, quando li metto tutti a zero significa
 che non prendo nessuno di questi elementi, 
 poi ci sommo 1, la codifica diventa dunque ...0000000001, ovvero prendo solo il -10, 
 poi ci aggiungo 1 e diventa ...10, la codifica del 2, quindi prendo il 2 ma non il -10
 poi ci aggiungo 1 e diventa ...11, quindo prendo il 2 e il -10
 poi ci aggiugno 1 e divneta ...100, prendo il 7 e basta
 poi ci aggiugno 1 e divneta ...101, prendo il 7 e il -10 ...
Quindi sommando 1 ad un numero binario si può dire, da 0 a 1024, quali numeri stanno dentro e quali stanno fuori e poi scorrendo la maschera
 e poi scorrendo la maschera si sommano solo i numeri che stanno dentro
Soluzione difficile da attuare con numeri grandi
----------------------------------------------------------------------------------------------------------------------------------------

SOLUZIONE RICORSIVA

Abbiamo un array di 10 elementi
IPOTESI INDUTTIVA
Supponiamo di saper risolvere sull'array di 9 elementi
Si deve formare il 25, si ha un array di 10 elementi
si isola il primo numero, 1 e rimangono gli altri 9 elementi
 l'1 o ci sta o non ci sta dentro la somma
    se l'1 non ci sta dentro la somma si guarda se gli altri 9 numeri formano la somma di 25    (supposizione)
        se si, si può fare la somma di 25 sull'array di 10
        se no, si suppone che 1 faccia parte della somma, poi si guarda se gli altri nove numeri formano la somma di 25-1= 24

CASI BASE
il caso base è il caso in cui non si riesce ad applicare il meccanismo della ricorsione
es. se l'array è vuoto, non si riesce ad isolare un elemento e chiamare la funzione sul resto dell'arry, perchè non si ha l'elemento
     con l'array vuoto l'unica somma che si può formare è lo 0
/ caso base è quando non riesco ad isolare nessun elemento, e questo accade quando si ha un vettore vuoto


Prendo l'array di n elementi, isolo un elemento per esempio il primo
A questo punto ho spezzato le mie collezioni in due collezioni, una formata da un unico elemento e una formata da n-1 elemento.
Quell'elemento che ho isolato o andrà a far parte della somma, oppure no.
 Se va a far parte della somma, vuol dire che nei rimanenti n-1 devo andare a cercare somma meno il valore di quell'elemento.
 Se invece non andrà a far parte della somma, dovrò cercare, dentro i rimanenti n-1 elementi, la somma che avevo in partenza.
Se una di queste due possibilità mi istituisce true, allora la risposta è true; se entrambe mi istituiscono false, allora la risposta è false.

Il caso base è quando non si riesce ad isolare un elemento (sono nel caso dell'insieme vuoto non si riesce ad isolare un elemento)
*/

bool cerca_somma(const vector<int>& v, int somma, int da)
{
    if(da == v.size())                                      // le posizioni dell'arry vanno da 0 a v.size()-1, quindi se la posizione corrente è uguale a v.size(), l'arry è vuoto
        return (somma == 0);                                // true se somma = 0, false altrimenti
    else{
        bool risp1, risp2;
        risp1 = cerca_somma(v, somma, da+1);                // guardo se ci sta senza l'elemento in posizione da
        risp2 = cerca_somma(v, somma - v.at(da), da+1);     // guardo se ci sta con l'elemento in posizione da

        return (risp1 || risp2);
    }
}

int main(){

    return 0;
}