#include <iostream>

using namespace std; 

/* in C
// (in C il passaggio è solo per copia)
void foo(int v[])                   // in C il vettore è passato come puntatore
{
    v[2] = 0;
}

int main()
{
    int v[] = {1, 2, 3, 4, 5};
    foo(v);                         // in C è come se si passasse &v[0] 

    cout<<v[2];                     // stampa 0
}
*/

// in C++
// PASSSAGGIO PER COPIA
void foocp(vector<int> v)           // se si passa un oggetto senza & si passa il valore (passaggio per valore)  
{                                   //  tutti gli elementi di v vengono copiati uno ad uno / vengono presi i 5 valori del vector, viene allocato un nuovo blocco di memoria e i 5 valori vengono fotocopiati dentro il vector temporaneo esclusivo di foocp
    v.at(2) = 0;                    // viene modificata la copia di v
}

// PASSAGGIO PER REFERENCE
void fooref(vector<int> &v)         // & crea un nome alternativo per un area di memoria già esistente (v)  
{
    v.at(2) = 0;                    // modifica direttamente v
}

int main()
{
    vector<int> v{1, 2, 3, 4, 5};
    
    foocp(v);
    cout<<v.at(2);                  // stampa 3

    fooref(v);
    cout<<v.at(2);                  // stampa 0



    vector<double> v(100);
    for(int i = 0; i < v.size; i++)
    {
        cin>>v.at(0);               // cin scrive dentro
    }

    // CICLO FOR EACH
    // invece di scorrere il vector per posizione lo scorro per elemento quindi a assumerà come valore una copia 
    //  di ciascuno degli elementi contenuti dentro il vettore v
        /* per copia
        for(double a:v)
        {
            // a è una copia dell'elemento del vettore 
            cin>>a;                     // sta andando a scrivere dentro ad una copia
        }*/
    for(double &a:v)            
    {
        // a è un alias dell'elemento del vettore
        cin>>a;
    }


    // leggere una stringa
    string S;
    cin>>S;
    // codice safe in C++
    cout<<S;

    /* in C
    char s[100];
    scanf("%s", s);
    codice unsafe in C*/

    // confrontare delle stringhe
    string s1, s2;
    cin>>s1;
    cin>>s2;
    if(s1 == s2){
        cout<<"uguali";
    }
    string s;
    s = s1;                             // s è una copia di s1
    s.at(0) = 'p';                      // modifica s ma non s1
    string s1 = "hi";
    string s2;
    cin>>s2;
    s1 = s2;                            // cancella quello che c'è dentro s1, viene allocato tanto spazio quanto serve per accogliere i valori di s2 e poi vengono copiati uno ad uno gli elmentei di s2 in s1
    s1 = s2+s2;                         // concatena le stringhe

    /* in C
    char s1[100];
    char s2[100];
    scanf("%s", s1);
    scanf("%s", s2);
    if(s1==s2)
        printf("uguali");
    // strcmp per fare il confronto
    codice unsafe in C*/
}