// lezione 7 - 24 marzo 26
#include <iostream>

using namespace std;

/*    
TORRE DI HANOI

Soluzione gready (ingorda)
siccome io devo andare da sinistra a destra,
 privilegio sempre le mosse che vi consentono di spostare dischi
 da sinistra a destra.
 Quando proprio non posso farlo,
 allora scelgo una mossa che mi fa tornare indietro,
 però se io privilegio le mosse che ho da sinistra a destra,
 mi aspetto che alla fine ho la soluzione.

 Cioè, in ogni momento,
 quando l'algoritmo può prendere più decisioni,
 sceglie quella che lo vicina di più
 a risultato che vuole ottenere.
 Ma una delle proprietà degli algoritmi gridi
 è che non è vero che ogni problema
 viene risolto da un algoritmo gridi.
 Cioè, non è vero che non avete nessuna garanzia
 che questa strategia vi porti ad avere
 la soluzione di questo problema.
 Cioè, che l'algoritmo andrà a convergere
 verso la soluzione del problema.
Anzi, potrebbe ciclare l'algoritmo, sposta a destra deterministicamente, più a destra, possibile,
 e se non ce la fai, torna indietro. e chi mi dice poi quando torni indietro mi dica di portarlo a desta quello che trovo
 E se scegliamo a caso,
 sostanzialmente stiamo dicendo,
 muovi i dischi a caso
 e ad un certo punto la soluzione la troverai.
 ---------------------------------------------------------------

 


"
Se inizialmente si hanno tre dischi in posizione 1 e si vogliono spostare in posizione 3:
    - disco piccolo in pos. 3
    - disco medio in pos. 2
    - disco piccolo sopra disco medio in pos.2
    - disco grande in pos. 3
    - disco piccolo in pos. 1
    - disco medio sopra disco grande in pos. 3
    - disco piccolo sopra disco medio sopra disco grande in pos. 3


Se inizialmente si hanno quattro dischi in posizione 1 e si volgiono spostrare in posizione 3:
    - con la ricorsione si riescono a spostare i tre dischi più piccoli in pos. 2
    - disco gigante in pos. 3
    - con la ricorsione si riescono a spostare i tre dischi più piccoli in pos. 3


Si assume che ci sia un oracolo che sa spostare n - 1 dischi
    es: se si hanno 4 dischi ne posso spostare 3
        se si hanno 100 dischi ne posso spostare 99
"
*/

void hanoi(int dischi, int da, int a, int supp)
{
    if(dischi > 0)
    {
        hanoi(dischi-1, da, supp, a);
        cout << da << "->" << a << endl;

        hanoi(dischi-1, supp, a, da);
    }
}

int main()
{
    hanoi(4, 1, 3, 2);

    return 0;
}


// la funzione ritorna il numero di mosse che ha fatto
// ?????????????????????????????????????????????????????????????????????????????????????
int hanoiv2(int dischi, int da, int a, int supp)
{
    if(dischi > 0)
    {
        int n = 0;
        n = hanoiv2(dischi-1, da, supp, a);
        cout << da << "->" << a << endl;

        n = hanoiv2(dischi-1, supp, a, da);         // n = n+hanoiv2(dischi-1, supp, a, da);
        n = n+1;

        return n;                                   // ritorna il numero di mosse necessarie
    }

    return 0;
}

/* ?????????????? 
int main()
{
    int k = hanoiv2(4, 1, 3, 2);

    cout << "mosse: " << k << endl;

    return 0;
} */