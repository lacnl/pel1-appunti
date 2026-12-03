#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* Esercizio 9 
Massimo comun divisore di un vettore. Sia dato un vettore v, vogliamo calcolare 
ricorsivamente il MCD di tutti gli elementi di v ricordando che MCD(a,b,c)=MCD(a,MCD(b,c)). 
Tutti gli elementi del vettore sono positivi. Puoi usare la funzione MCD precedentemente 
implementata */

int MCD(int n1, int n2)
{
    // caso base: numeri uguali quindi sono il loro MCD
    if(n1 == n2)
        return n1;

    // passo ricorsivo: MCd si può trovare sottraendo al più grande il più piccolo finchè non sono uguali
    else{
        if(n1 > n2)
            return MCD(n1-n2, n2);
        else    
            return MCD(n1, n2-n1);
    }
}

int MCD_vettore(vector<int> v){
    // caso base: il vettore ha solo un elemento, l'MCD di quel elemento è se stesso
    if(v.size() == 1)                                                    // v.size() = 1
        return v.front();                                                // return 12

    // passo induttivo
    else{
        int primo = v.front();          // primo = 3      // primo = 6
        v.erase(v.begin());             // v = {6, 12}    // v = {12}

        int res = MCD_vettore(v);       // res=MCDv{6,12} // res=MCDv{12}                  // res = 12        // res = 6

        return MCD(primo, res);                                                            // MCD(6, 12) = 6  // MCD(6, 3) = 3
    }
}

int main()
{
    vector<int> n = {3, 6, 12};

    cout << MCD_vettore(n) << endl;

    return 0;
}