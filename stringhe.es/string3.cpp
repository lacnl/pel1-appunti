#include <iostream>

using namespace std;

/* Word Count 
Write a function that, given a string, returns the number of words it 
contains. Words are separated by spaces. You can assume there are no 
leading, trailing, or consecutive spaces. 
 
Example: 
  Input:  "the quick brown fox" 
  Output: 4*/

int word_count(string& str)
{
  if(str.size() == 0)
    return 0;

  int counter = 1;
  for(char& c : str)
  {
    if(c == ' ')
      counter++;
  }
  
  return counter;
}


int count_word_v2(string& str)
{
  int counter = 0;

  // bandiera abbassata, non si è dentro la parola
  bool dentrolaparola = false;

  for(char c : str)
  {
    // se è uno spazio
    if(c == ' ')
    {
      // se si trova uno spazio si abbassa la bandiera
      dentrolaparola = false; 
    }
    // se non è uno spazio
    else
    {
      // se la bandiera è ababssata significa che il carattere precedente era uno spazio e quindi questa è la prima letera della parola
      if(dentrolaparola == false)
      {
        // si conta la nuova parola
        counter++;
        
        // si alza la bandiera per non ricontare la parola
        dentrolaparola = true;
      }
    }
  }
  return counter;
}


int main()
{
  string S = "the quick brown fox";

  int parole = word_count(S);

  cout << "Ci sono: " << parole << " parole" << endl;

  return 0;
}