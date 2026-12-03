#include <iostream>
#include <vector>

using namespace std;

/*Reverse a Vector 
Write a function that reverses the elements of a vector of integers 
IN PLACE (i.e., without creating a new vector). 
 
Example: 
  Input:  {1, 2, 3, 4, 5} 
  Output: {5, 4, 3, 2, 1} 
 
Hint: swap elements from the two ends moving towards the centre. */

void swap(int& va, int& vb)
{
  int tmp = va;
  va = vb;
  vb = tmp;
}

void reverse(vector<int>& a)              // vector<int>& a passa un vettore, int& a passa un elemento
{
  for(int i = 0; i < a.size() / 2; i++)   // ci si ferma a metta vettore (ottimizzazione), sennò doppio controllo
  {
    swap(a.at(i), a.at(a.size() - i));
  }
}

int main()
{
  vector<int> v = {1, 2, 3, 4, 5};

  reverse(v);

  for(int& n : v)
    cout << n << " ";
  cout << endl;

  return 0;
}