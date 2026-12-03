// file header
// contiene solo le dichiarazioni dei nomi

// ("per eseguire il file da terminale si specificano solo i file cpp pk l'hpp è già importato dentro al cpp")

class stack{
    public:
        stack();                                    // costruttore di default (si riconosce pk ha lo stesso nome della classee e non ha tipo e parametri)
        stack(const stack& s);                      // copy constructor con passaggio di parametri per deep copy
        ~stack();

        void push(int x);
        void pop();
        int top() const;

        bool isempty() const;
        // (i metodi e costruttori dentro la classe hanno libero accesso a tutti i membri privati)
    private:
        struct Cell{
            int info;
            Cell* next;
        };
        Cell* head;                                 // (la dichiarazione serve a riservare spazio in memoria)
};