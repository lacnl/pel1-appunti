#include <iostream>
#include <vector>

using namespace std;

/*Filter Even Numbers 
Write a function that, given a vector of integers, returns a NEW vector 
containing only the even elements, preserving their order. 
 
Example: 
  Input:  {1, 2, 3, 4, 5, 6, 7, 8} 
  Output: {2, 4, 6, 8} */

vector<int> only_even(vector<int>& v)
{
  vector<int> nuovo;

  for(int& n : v)
  {
    if(n % 2 == 0)
      // metto dietro l'elemento pari
      nuovo.push_back(n);
  }

  return nuovo;
} 

int main()
{
  vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8};

  cout << "numeri pasi trovati: ";

  for(int& j : only_even(v))
  {
    cout << j << " ";
  }
  cout << endl;

  return 0;
}