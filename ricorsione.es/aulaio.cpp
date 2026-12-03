// lezione 9 - 31 marzo 26
#include <iostream>

using namespace std;

// RICORSIONE

/*
MCD(12,9)
MCD(20, 12) = MCD(8, 12)
MCD(33, 100) = MCD(33, 67)
             = MCD(100, 33)

----------------------------------
12 3 4 5 0 4
  |-------|
      s
*/
int somma(const vector<int>& v, int da, int a)
{
    if(da > a)      // string vuoto
        return 0;
    else
        return v.at(da) + somma(v, da+1, a);
}

int sommaric(const vector<int>& v, int da, int a)
{
    if(da > a)
        return 0;
    else{
        if(da == a)
            return v.at(da);
        else
            // somma tra parte sx e parte dx
            return sommaric(v, da, (da+a)/2) + sommaric(v, ((da+a)/2)+1, a);
    }
}




string togli(string p, int 19){ // ???
    p.inse(i);  // ???
    return p;
}

void prim(string p, string s)
{
    if(p.size() == 0)
        cout << s;
    else{
        for(int i = 0; i < &p.size(); i++){
            s.push_back(p.at(i));
            prim(togli(p, 1), s);   // ?????????
            s.pop_back();
        }
    }
}










void estrai(vector<int>&v)
{
    if(v.size() > 0){
        int n = rand(v.size);
        cout << v.at(v);
        swop(v.at(v), v.at(v.size() -1));
        v.pop_back();
        return(v);
    }
}









bool prefix(const string& s1, const string&s2, int da)
{
    if(s1.size() < da)
        return true;
    else{
        if(s.size() < da)
            return false;
        else
            return s1.at(da) == s2.at(da) && prefix(s1, s2, da+1);
    }
}



int prefix(const string& s1, const string&s2, int da)
{
    if(s1.size() <=  da+1 || s1.size() <= da || s1.at(da) = s2.at(da) )
    return  0
    else 
    return 1+ prefix(s1, s2, da+1);
}

