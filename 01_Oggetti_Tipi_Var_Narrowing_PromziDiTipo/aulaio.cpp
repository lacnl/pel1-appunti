// lezione 1 - 3 marzo 26

/* 
Una variabile locale in C viene stanziata nello Stack, mentre una variabile globale viene stanziata nell’area dati, non è lo standard 
 a prevederlo ma è l’implementazione del linguaggio C. 
*/
 

/*
TIPO DI OGGETTO
Un tipo di dato è un insieme di valori su cui definiamo delle operazioni.

OGGETTO
Un oggetto è un area di memoria a cui è associato un tipo.

VARIABILE
Una variabile è un oggetto a cui è associato un identificatore.


int a           int è il tipo	
	            a è una variabile ed è un area di memoria
Quindi int a è un oggetto


int* a = (int*) malloc (sizeof(int))            int* è il tipo
	                                            a è l’oggetto / la variabile


LINGUAGGIO FORTEMENTE TIPATO
In un linguaggio fortemente tipato tutte le variabili e tutte le espressioni hanno un tipo.

LINGUAGGIO TIPATO STATICAMENTE
Un linguaggio tirato staticamente è un linguaggio che sa decidere i tipi delle espressione e delle variabili al momento della compilazione. 
 (Come il C++ e diversamente da Python)
*/


/*
int a;
double b = 3.14;
a = b;			// a = 3, si tronca la parte decimale
Tutti i tipi numerici sono fra di loro compatibili
Il tipo char è un tipo numerico, che quando si fa l’output viene visualizzato con il carattere corrispondente della tabella ASCII.
*/


/*
PROMOZIONE DI TIPO
La promozione di tipo è il cambiamento implicito del tipo che non perde informazioni.
int a = 7;
int b = 3;
double c;
c = a / b;		// c = 2.0
	a/b (7/3) fa 2 (int) che viene scritto dentro a c (double) ovvero si fa una promozione di tipo

NARROWING DI TIPO
Il narrowing di tipo è un cambiamento implicito del tipo di un valore che perde informazioni.

c = a * 1.0 / b;
	il valore di a viene promosso a double (a rimane una variabile intera)
	si fa il prodotto di due double (a * 1.0)
	il risultato è un double
	il valore di b viene promosso a double (b rimane una variabile intera)
	si fa la divisione dei due double ((a*1.0) / b)
(Non viene cambiato il tipo di a e di b, viene cambiato il tipo della valutazione del valore di a e di b)
*/


/*
UNIFORM INIZIALIZATION
int a {3};		// int a = 3;
int a {3.14};		// int a = 3.14;	da errore per narrowing
(Si usano le parentesi graffe per impedire il narrowing)
*/


/*
RIGHT VALUE
a = a + 5;
Quando di una variabile mi interessa in right value vuol dire che di quella variabile mi interessa il valore che contiene in un certo momento 
 nell’esecuzione del programma.

LEFT VALUE
a = a + 5;
Quando di una variabile mi interessa in left value vuol dire che di quella variabile mi interessa la sua locazione (ovvero l’oggetto 
 individuato dalla variabile).
*/


/*
OGGETTI GLOBALI
Oggetti che vengono stanziati al momento dell’inizio dell’esecuzione del programma e che terminano con la chiusura del programma.
int foo(…){			dentro alla funzione foo non posso accedere alla variabile 			
    .			myglobal
	.
}
int myglobal = 7; 
int main(…){			dentro al main si può leggere e scrivere 
	.
	.
}
———————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
int foo(…){			quando viene eseguito il codice della funzione foo chiamata 			
    .			dentro al main myglobal esiste in memoria ma non è visibile da 	
    .			foo (foo non può ne leggerla ne scriverla)
}
int myglobal = 7; 
int main(…){			
	.
	foo(…);		
}

 hjyuyuyuyuyuyyuyuyuy

OGGETTI LOCALI (AUTOMATICI)
Oggetti che sono dichiarati dentro ad un blocco e vivono fino a quando si chiude la parentesi graffa associata al blocco in cui è stata creata.
int main(){
	int x = 3;
	{
		int x = 12;
		stampa x;
	}
	stampa x;
}

OGGETTI DINAMICI
Oggetti allocati non tramite una  dichiarazione o definizione ma con un istruzione (con la new).
*/