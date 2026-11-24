// Vjezba 7, zadatak 3: kopirajte klasu IntStack iz vjezbe 6 iznad main i dopunite je.

#include <iostream>
#include <utility>

// ovdje napisite klasu IntStack
class IntStack
{
    int *data;
    int br_el;
    int cap;

public:
    IntStack(int c = 2) : data(new int[c]), br_el(0), cap(c) {};
    ~IntStack()
    {
        delete[] data;
    }

    void push(int x)
    {
        if(br_el < cap)
        {
            data[br_el] = x;
            br_el++;
        }
        else
        {
            int novi_cap = cap == 0 ? 2 : 2 * cap;
            int *d = new int[novi_cap];
            cap = novi_cap;
            for(int i = 0; i < br_el; i++)
            {
                d[i] = data[i];
            }
            delete[] data;
            data = d;
            data[br_el] = x;
            br_el++;
        }
    }

    int size() const
    {
        return br_el;
    }

    int capacity() const
    {
        return cap;
    }

    bool empty()
    {
        return br_el == 0;
    }

    int top() const
    {
        return data[br_el-1];
    }

    void pop()
    {
        if(empty())
            return;
        br_el--;
    }

    IntStack(const IntStack& oth) : data(new int[oth.cap]), br_el(oth.br_el), cap(oth.cap)
    {
        std::cout << "copy konstruktor\n";
        for(int i = 0; i < br_el; i++)
            data[i] = oth.data[i];
    }

    IntStack& operator=(const IntStack& oth)
    {
        std::cout << "copy assignment\n";
        if(this == &oth)
            return *this;
        int *novi = new int[oth.cap];
        for(int i = 0; i < oth.br_el; i++)
            novi[i] = oth.data[i];
        delete[] data;
        data = novi;
        br_el = oth.br_el;
        cap = oth.cap;
        return *this;
    }

    IntStack(IntStack&& oth) : data(oth.data), br_el(oth.br_el), cap(oth.cap)
    {
        std::cout << "move konstruktor\n";
        oth.data = nullptr;
        oth.br_el = 0;
        oth.cap = 0;
    }

    IntStack& operator=(IntStack&& oth)
    {
        std::cout << "move assignment\n";
        if(this == &oth)
            return *this;
        delete[] data;
        data = oth.data;
        br_el = oth.br_el;
        cap = oth.cap;
        oth.data = nullptr;
        oth.br_el = 0;
        oth.cap = 0;
        return *this;
    }
};

int main()
{
    IntStack a;
    a.push(10);
    a.push(20);
    a.push(30);

    IntStack b = a;              // ispis: copy konstruktor
    b = a;                       // ispis: copy assignment
    IntStack c = std::move(a);   // ispis: move konstruktor
    b = std::move(c);            // ispis: move assignment

    std::cout << a.size() << ' ' << c.size() << ' ' << b.size() << ' ' << b.top() << '\n';
    return 0;
}

/*
Ocekivani ispis:

    copy konstruktor
    copy assignment
    move konstruktor
    move assignment
    0 0 3 30
*/
