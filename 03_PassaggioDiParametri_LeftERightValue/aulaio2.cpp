#include <iostream>

/* STRUTTURE DI CONTROLLO 
utilizzo preferenzaiale dei cicli */
/* IF
*/
/* FOR
con il ciclo for devo riuscire a prevedere quante volte fa l'iterazione (non è sempre possibile e in quei casi si usa il ciclo while)
 / quando so quante iterazioni ho ?se io conosco il contenuto delle variabili all'inizio del ciclo?
ogni for può essere scritto come un while e viceversa
programmazione strutturata, non si fanno salti incondizionati con break (interrompe il ciclo), continue (prolunga il ciclo/salta il resto del corpo
 del ciclo) o report*/
for(int i = 0; i < 5; i++)
{
    // all'interno del corpo del ciclo non devo mai modificare la variabile i che va ad iterare il ciclo (iteratore) e qualsiasi altra variabile 
    // che compare nella guardia del ciclo
}

/* WHILE 
il ciclo while si utilizza quando il suo corpo può essere eseguito zero o più volte
 / quando non mi basta conoscere il contenuto della variabili per decidere il numero delle iterazioni
quando non so quante iterazioni devo fare
ogni while può essere scritto come un for e viceversa
*/

/* DO WHILE 
il ciclo do while si utilizza quando il corpo del ciclo verrà eseguito una o più volte
 / quando so che almeno una volta l'iterazione devo farla ?ma devo farla più volte?
*/