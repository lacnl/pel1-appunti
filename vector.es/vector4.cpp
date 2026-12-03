#include <iostream>
#include <vector>

using namespace std;

/* Merge Two Sorted Vectors 
Write a function that, given two vectors of integers that are each already 
sorted in ascending order, returns a NEW vector containing all elements 
of both vectors, also sorted in ascending order.

Example:
  Input:  {1, 3, 5, 7}  and  {2, 4, 6, 8} 
  Output: {1, 2, 3, 4, 5, 6, 7, 8} 

Hint: use two indices, one for each vector, and at each step pick the 
smaller of the two current elements. */

vector<int> merge_vectors(vector<int> v1, vector<int> v2)
{
  vector<int> nuovo;

  int i = 0;
  int j = 0;

  // confronto e scrittura nel nuovo vettore 
  while(i < v1.size() && j < v2.size())
  {
    if(v1.at(i) < v2.at(j))
    {
      nuovo.push_back(v1.at(i));
      i++;
    }
    else
    { 
      nuovo.push_back(v2.at(j));
      j++;
    }
  }

  // scrittura del secondo vettroe se il primo è finito
  while(i < v1.size())
  {
    nuovo.push_back(v1.at(i));
    i++;
  }
  while (j < v2.size())
  {
    nuovo.push_back(v2.at(j));
  }

  return nuovo;
}

int main()
{
  vector<int> og1 = {1, 3, 5, 7};
  vector<int> og2 = {2, 4, 6, 8};

  for(int& n : merge_vectors(og1, og2))
  {
    cout << n;
  }

  return 0;
}