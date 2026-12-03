#include<vector>

class stack{
    public:
        stack();
        stack(const stack& s);
        
        void push(int x);
        void pop();
        int top() const;

        bool isempty() const;
        
    private:
        std::vector<int> v;                         // unico stato della classe
};