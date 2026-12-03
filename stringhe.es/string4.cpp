#include <iostream>

using namespace std;

/*
Palindrome Check 
Write a function that, given a string, returns true if the string is a 
palindrome and false otherwise. The check must be case-insensitive, so 
"Racecar" and "racecar" are both palindromes. 
 
A palindrome is a word that reads the same forwards and backwards. 
 
Examples: 
  "racecar"  ->  true 
  "Racecar"  ->  true 
  "hello"    ->  false
  */


bool palindrome_check(string& str)
{
  bool check = true;

  // trasformo tutta la stringa in minuscolo
  for(char& c : str)
  {
    c = tolower(c);
  }

  int size = str.size();
  for(int i = 0; i < (size - i); i++){
    if(str.at(i) != str.at(size-1 -i))
      return false;
      // check = false;
  }

  /* alternativa, ma meglio di no
    for(int i = 0; i < size; i++){
    if(str.at(i) != str.at(size-1))
      check = false;
    size-=1;
  }    */

  return check;
}

int main()
{
  string s1 = "racecar";
  string s2 = "Racecar";
  string s3 = "hello";

  //palindrome_check(s1);

  cout << palindrome_check(s2);

  return 0;
}