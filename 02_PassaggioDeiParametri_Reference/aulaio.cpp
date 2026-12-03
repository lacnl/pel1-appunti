// lezione 2 - 5 marzo 26

#include <iostream>
// include importa l'inter del file della libreria che porta il nome iostream
// iostream è una libreria standard (lo si nota dato che è tra <> e non tra "") quindi fa parte dello standard del c++ 

using namespace std;
/* così non serve mettere il namespace / vuol dire che tutti gli identificatori che sono definiti dento il namespace std li 
 considero parte del mio namespace che sto utilizzando e quindi non devo far comparire il prefisso std in tutti i punti quando utilizzo un 
 identificaotre definito dentro il namespace standard
Se si decide di usarlo bisogna fare attenzione a non utilizzare gli identificatori che entrano in clash con quelli della libreria standard.
È dunque raccomandato di non importare il namespace std dentro al proprio programma perchè non si sa se si sta facendo hiding di uno degli 
 identificatori perchè nel propio programma si potrebbe già star utilizzando un identificatore gia definito in std.
Si possono includere namespace diversi e assumersi la responsabilità che es. namesapce1 e namespace2 non abbiano nomi / idnetificatori in 
 conflitto.
*/
 
/* passaggio di parametri per copia (come avviene in C)
a compile time si deve verificare che il tipo del parametro efettivo sia compatibile con il tipo del paramentro formale */
void foo(int z)             // passaggio di parametri per copia
{
    z = 10;
}

/* passaggio di parametri per indirizzo / passaggio per reference
il tipo del parametro efettivo deve essere uguale al tipo della reference del parametro formale 
    parametro efettivo - variabile dichiarata nella definizione di funzione (es: void stampaSomma(int x, int y))
    parametro formale - valore reale, costante o variabile che si passa alla funzione quando la si chiama (es: stampaSomma(a, 10);) */
void foov2(int& z)          // passaggio di parametri per indirizzo o by reference
{
    int w;                  // "questa w così tanto per"
    z = 10;                 // modifica il parametro efettivo (x), è come scrivere x = 10 / z è un nome alterativo di x
}
// equivale a void foov2(int* ptr){     *ptr = 10; // ptr = nullptr;}


int b;                      // (variabile globale)
int main()
{   
    /* std::cout << "hello" << std::endl;            
    std:: dice che cout è un identificatore che è definito all'interno del namespace chiamato std
    il namespace è uno spazio dove vengono definiti degli identificatori
    quando si crea una libreira (come standard library) tutti gli identificatori definiti dentro quella libreria hanno significato dentro 
     al namespace (come std)
    / quando si definisce una libreria, si definisce un namespace e tutti gli identificatoridella libreria devono essere allocati dentro 
     al namespace
    cout (identificatore) stampa a schermo
    endl (identificatore) corrisponde al \n e fa il FLUSH DEL BUFFER - significa che al momento in cui si passa alla riga sucessiva si è 
     sicuri che l'output è stato fatto alla console, mentre senza il flush del buffer l'OS decide quando fare l'output */
    
    cout << "hello" << endl;        // significa che il flusso di bytes ("hello") viene messo dento il dispositivo e si può concatenare endl


    int a;                          // (variabile locale) (definizione)
    cin >> a;                       // ingresso a standard input, l'op di flusso va verso la variabile che si vuole leggere, 
                                    //   lo string di bytes va da cin alla variabile che si vuole leggere
    cout << "hello" << a << endl;   // non si usano puntatori come in c (scanf("%d", &a); dove &a è l'indirizzo) (si usano il meno possibile)
    // c++ è fortemente tipato quindi si sa già il tipo di a 

    {
        int a{5};                       // (variabile locale)
        cout << "hello" << a << endl;   // stampa 5
    }


    /* REFERENCE
    le reference sono nomi alternativi per oggetti che esistono già
    se la reference è dentro ad un blocco annidato, la var più interna modifica al var più esterna 
    (è un meccanimo per evitare di usare i) 
    il passaggio per reference vuole che il parametro efettivo sia un left value e dello stesso tipo della reference */
    int x{3};
    int& y = a;                     // le variabili devono avere lo stesso tipo, non basta che abbaiano un tipo compatibile
    // "!! & non centra nulla con gli indirizzi !!""
    y = 8;                          // x = 8
    cout << "hello" << x << endl;   // stampa 8 pk y è un nome alternativo per x


    foo(x);                         // non fa nulla (c++ è retrocompatibile e quindi fa quello che farebbe c)
    cout << "hello" << x << endl;   // stampa il vecchio valore di x prima di foo ovvero 8

    foov2(x);
    cout << "hello" << x << endl;

    //foov2(x + 5);                 // il parametro effettivo deve essere un left value, quindi da errore

    return 0;
}
/*
COMPILATORE
 il compilatore restrituisce il file oggetto, che ha riferimenti alle chiamate di libreria lasciati non risolti 
  (da terminale -c per fare solo la compilazione).
 la standard library viene data già compilata quindi viene già data in file oggetto
 / analizza il codice sorgente e produce i codice oggetto
 la fase di compilazione è la fase più lenta
LINKER
 il linker prende il file oggetto e il file oggetto della libreria, a questo punto prende tutto quello che gli serve dalla libreria, lo 
  assembla tutto inseme e restituisce il file eseguibile.
 / prende il codice oggetto e il codice oggetto delle librerie o di altri codici oggetti che hai prodotto e produci l'eseguibile
*/

/* LA DEFINIZIONE
la definizione è una dichiarazione che riserva per il nome che viene introdotto un oggetto 
Si possono anche dichiarare dei nomi senza allocargli dello spazio (es. introdurre un nome alternativo per un oggetto che ho già)*/


/* << o >> OPERATORE DI FLUSSO */

/* 
TIPI IN C++
char ha dimensione fissa ovvero 1 Byte
int non ha dimensione fissa, la sua dimensione dipende dalla word più grande che puà essere trasferita in un unico ciclo macchina dalla 
 memoria ai registri
                    può essere  16B, 32B, 64B
long e long long sono definiti come multipli di int
long deve essere due volte int
long long può essere come long o due volte long
Tutti i tipi numerici in C sono compatibili
*/

/* 
    se a due variabili viene dato lo stesso nome nello stesso blocco -> errore
    se a due variabili viene dato lo stesso nome in blocchi nidificati l'idenficatore che fa riferimento è quello del blocco più interno 
     rispetto al punto a cui stai facendo riferimento 
    / la variabile più interna di riferimento fa hiding della variabili più esterne con lo stesso nome*/

// non è raccomandato l'uso delle variabili locali perchè ogni pezzo di codice vuole la sua indipendenza il più possibile