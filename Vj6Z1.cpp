// Vjezba 6, zadatak 1: napisite klasu IntStack iznad main.

#include <iostream>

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
            int *d = new int[2*cap];
            cap *= 2;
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
        for(int i = 0; i < br_el; i++)
            data[i] = oth.data[i];
    }
};

int main()
{
    IntStack s;
    for (int i = 1; i <= 5; ++i)
        s.push(i * 10);
    std::cout << s.size() << ' ' << s.capacity() << ' ' << s.top() << '\n';
    IntStack c = s;      // copy konstruktor; isto kao IntStack c(s);
    c.pop();
    c.push(99);
    std::cout << s.top() << ' ' << c.top() << '\n';
    while (!s.empty())
    {
        std::cout << s.top() << ' ';
        s.pop();
    }
    std::cout << '\n';
    return 0;
}

/*
Ocekivani ispis:

    5 8 50
    50 99
    50 40 30 20 10
*/
