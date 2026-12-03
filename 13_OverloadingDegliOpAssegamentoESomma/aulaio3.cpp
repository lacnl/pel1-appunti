#include <iostream>
#include <vector>
#include <string>

using namespace std;

List List::operator*(int n) const{
    List res;
    while(n > 0){
        res = res + (*this);
        n--;
    }
    return res;
}