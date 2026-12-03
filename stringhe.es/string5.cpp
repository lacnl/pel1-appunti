#include <iostream>

using namespace std;

/* Caesar Cipher 
Write a function that, given a string and an integer shift, returns a NEW 
string where every letter has been shifted forward by that many positions 
in the alphabet. Non-letter characters must be left unchanged. 
The shift wraps around: shifting 'z' by 1 gives 'a'. 
The case of each letter must be preserved. 
 
Examples (shift = 3): 
  "Hello, World!"  ->  "Khoor, Zruog!" 
  "xyz"            ->  "abc"*/

string caesar_cipher(string& str, int shift)
{
  string nuova = str;                                     // string nuova; crea una stringa vuota di 0 elementi
  for(int i = 0; i < str.size(); i++)
  { 
    if((str.at(i) >= 'a' && str.at(i) <= 'z'))
    {
      nuova.at(i) = (((str.at(i) - 'a') + shift) % 26) + 'a';
    }
    else if((str.at(i) >= 'A' && str.at(i) <= 'Z'))
    {
      nuova.at(i) = (((str.at(i) - 'A') + shift) % 26) + 'A';
    }
  }

  return nuova;
}

int main()
{
  string s =  "Hello, World!";
  int num_shift = 3;

  cout << "originale: " << s << endl;
  cout << "cifrata" << caesar_cipher(s, num_shift) << endl;

  return 0;
}