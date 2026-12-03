#include <iostream>

using namespace std;

/* Convert to Lowercase 
Write a function that converts all uppercase letters of a string to 
lowercase, modifying the string in place. 
 
Example: 
  Input:  "Hello World" 
  Output: "hello world" 
 
Hint: look at how the uppercase function is implemented in the lecture examples. */

// TOLOWER da maiuscolo a minuscolo
// TOUPPER da minuscolo a maiuscolo


void ConvToLower(string& str)
{
  for(char& a : str)            // tipo di cose contenute nel vettore / stringa pk char& a è un singolo elemento
  {
    a = tolower(a);
  }

}

int main()
{
  string S = "Hello World";
  cout << S << endl;

  ConvToLower(S);

  // stampa
  cout << S << endl;

  return 0;
}