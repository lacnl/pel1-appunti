#include <iostream>
#include <vector>

using namespace std;

/* Remove Duplicates 
Write a function that, given a vector of integers, returns a NEW vector 
with all duplicate elements removed. The first occurrence of each element 
must be preserved, and the relative order of elements must not change. 
 
Example: 
  Input:  {3, 1, 4, 1, 5, 3, 2, 4} 
  Output: {3, 1, 4, 5, 2} 
 
Hint: for each element, check whether it already appeared earlier in the vector. */

vector<int> remove_duplicates(vector<int> og)
{
  vector<int> nuovo;

  for(int i = 0; i < og.size(); i++){
    // bandiera "già visto"
    bool flag = false;

    // si va avanti finche j è minore di i e finche non si ha ancora visto il numero
    for(int j = 0; j < i && flag == false; j++)
    {
      if(og.at(i) == og.at(j))
      {
        flag = true;
      }
    }

    // se non l'ho già visto lo stampo
    if(flag == false)
    {
      nuovo.push_back(og.at(i));
    }
  }

  return nuovo;
}

int main()
{
  vector<int> v = {3, 1, 4, 1, 5, 3, 2, 4};

  cout << "{";
  for(int& n : remove_duplicates(v))
  {
    cout << n << " ";
  }
  cout << "}" << endl;

  return 0;
}

/* funznione che rimuove i duplicate che sonno un dopo l'altro e basta
vector<int> remove_duplicates(vector<int> og)
{
  vector<int> nuovo;

  // per fare il controllo all'elemento singolo del vettore
  if(og.size() == 1)
  {
    nuovo.push_back(og.at(og.size() - 1));
  }
  
  for(int i = 0; i < (og.size() - 1); i++)
  {
    if(og.at(i) != og.at(i+1))
    {
      nuovo.push_back(og.at(i));
    }
  }

  // controllo ultimo elemento
  if(og.at(og.size() - 1) != og.at((og.size() - 1) - 1))
  {
    nuovo.push_back(og.at(og.size() - 1));
  }

  return nuovo;
} */