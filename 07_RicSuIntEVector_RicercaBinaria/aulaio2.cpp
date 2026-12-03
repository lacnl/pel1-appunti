#include <iostream>

using namespace std;

/*
STRADE DI MANHATTAM (a reticolato romano)
STRADE DI ROMA

  Si vuole trovare un cammino che va da posizione 0, 0 a posizione m, n

        -----------------------------
        |   |   |   |   |   |   |   |
        -----------------------------
      m |   |   |   |   |   | x |   |
        -----------------------------
        |   |   |   |   |   |   |   |
        -----------------------------
      0 |   |   |   |   |   |   |   |
        -----------------------------
          0                   n

  Dato m, n conta i cammini di lunghezza minima diversi

  Ci sono delle permutazioni con ripetizione, sono le permutazioni di m + n elementi con ripetizione m ed n
    (n + m)  =  (n + m)
    (  n  )     (  m  )
    
    NYP: Posso contare il numero dei percorsi minimi quando la distanza della destinazione è < m+n ??????????????????????????????????
*/

int rome(int m, int n)
{
    if(m == 0 || n == 0)
        return 1;
    else
    {
        return rome(m-1, n) + rome(m, n-1);
    }
}