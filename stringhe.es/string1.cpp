#include <iostream>

using namespace std;

/*Count Vowels 
Write a function that, given a string, returns the number of vowels 
(a, e, i, o, u — both lowercase and uppercase) it contains. 
 
Example: 
  Input:  "Hello World" 
  Output: 3   (e, o, o*/


int count_vowels(string &str)
{
  int count = 0;
  for(int i = 0; i < str.size(); i++)
  {
    if(str.at(i) == 'a' || str.at(i) == 'e' || str.at(i) == 'i' || str.at(i) == 'o' || str.at(i) == 'u' ||
       str.at(i) == 'A' || str.at(i) == 'E' || str.at(i) == 'I' || str.at(i) == 'O' || str.at(i) == 'U')
    {
      count++;
    }
  }
  return count;
}

// count vowel con tolower
/* TOLOWER
trasforma il carattere in minuscolo*/
int count_vowels_v2(string &str)
{
  int count = 0;
  for(int i = 0; i < str.size(); i++)
  {
    char c = tolower(str.at(i));

    if(str.at(i) == 'a' || str.at(i) == 'e' || str.at(i) == 'i' || str.at(i) == 'o' || str.at(i) == 'u')
    {
      count++;
    }
  }
  return count;
}

// count vowels con find
/* FIND
in una frase data cerca la parola richiesta e resetituisce la posizione dove inizia quella parola 
se .find() non trova nulla testituisce string::nops */
int count_vowels_v3(string &str)
{
  int count = 0;

  string vocali = "aeiouAEIOU";             // qui cerco

  for(int i = 0; i < str.size(); i++)
  {
    // se si cerca str.at(i) dentro alla stringa vocali e il risultato è diverso da "non trovati", significa che ho trovato una vocale
    if(vocali.find(str.at(i) != string::npos))
    {
      count++;
    }
  }
  return count;
}


int main()
{
  string v;

  // scrivo dentro la stringa v
  // cin >> v;                    così prede i char fino allo spazio
  getline(cin, v);

  // stampo tutta la stringa v, SI PUò STAMPARE UNA STRINGA MA NON SI PUò FARE COUT DI UN VETTORE
  //cout << v;

  // messaggio più scritta
  //cout << "hai scritto: " << v << endl;         // endl serve per andare a capo 

  // chiamata a funzione
  cout << "ci sono: " << count_vowels(v) << " vocali" << endl;

  return 0;
}