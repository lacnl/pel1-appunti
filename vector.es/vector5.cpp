#include <iostream>
#include <vector>

using namespace std;

/* Matrix Transpose 
Write a function that, given a square matrix (represented as a vector of 
vectors of integers), returns its transpose. 
The transpose swaps rows and columns: element at row i, column j 
becomes the element at row j, column i. 
 
Example: 
  Input:            Output: 
  1 2 3             1 4 7 
  4 5 6    --->     2 5 8 
  7 8 9             3 6 9 */

vector<vector<int>> matrix_transpose(const vector<vector<int>>& og)
{
  vector<vector<int>> nuovo = og;

  for(int row = 0; row < og.size(); row++)
  {
    for(int clm = 0; clm < og.at(row).size(); clm++)
    {
      nuovo.at(row).at(clm) = og.at(clm).at(row);
    }
  }
  
  return nuovo;
}

int main()
{
  vector<vector<int>> matrice_old = {{1, 2, 3}, 
                                     {4, 5, 6}, 
                                     {7, 8, 9}};

  vector<vector<int>> matrice_new = matrix_transpose(matrice_old); 
  for(int r = 0; r < matrice_new.size(); r++)
  {
    for(int c = 0; c < matrice_new.at(r).size(); c++)
    {
      cout << matrice_new.at(r).at(c) << " ";
    }
    cout << endl;
  }

  return 0;
}