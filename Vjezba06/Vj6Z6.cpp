// Vjezba 6, zadatak 6: napisite klasu RecentlyPlayed iznad main.

#include <cassert>
#include <iostream>
#include <string>

// ovdje napisite klasu RecentlyPlayed
class RecentlyPlayed
{
    std::string *data;
    int cap;
    int br_el;
    int next;

    public:
        RecentlyPlayed(int c) : data(nullptr), cap(c), br_el(0), next(0)
        {
            assert(c > 0);
            data = new std::string[c];
        }

        RecentlyPlayed(const RecentlyPlayed& oth) : data(new std::string[oth.cap]), cap(oth.cap), br_el(oth.br_el), next(oth.next)
        {
            for(int i = 0; i < cap; i++)
                data[i] = oth.data[i];
        }

        ~RecentlyPlayed()
        {
            delete[] data;
        }

        void play(const std::string& title)
        {
            data[next] = title;
            next = (next + 1) % cap;
            if(br_el < cap)
                br_el++;
        }

        int size() const
        {
            return br_el;
        }

        int capacity() const
        {
            return cap;
        }

        const std::string& get(int i) const
        {
            assert(i >= 0 && i < br_el);
            return data[(next - 1 - i + cap) % cap];
        }

        void print() const
        {
            for(int i = 0; i < br_el; i++)
            {
                if(i > 0)
                    std::cout << ", ";
                std::cout << get(i);
            }
            std::cout << '\n';
        }
};

int main()
{
    RecentlyPlayed recent(3);
    recent.play("Heroes");
    recent.play("Literary Mind");
    std::cout << recent.size() << ' ' << recent.capacity() << '\n';
    recent.play("Sports");
    recent.print();
    recent.play("Henry Don't Got Love");     // buffer je pun: prepisuje se najstarija
    recent.print();

    RecentlyPlayed copy = recent;             // copy konstruktor
    recent.play("Guided by Angels");
    recent.print();
    copy.print();
    std::cout << copy.get(0) << '\n';
    return 0;
}

/*
Ocekivani ispis:

    2 3
    Sports, Literary Mind, Heroes
    Henry Don't Got Love, Sports, Literary Mind
    Guided by Angels, Henry Don't Got Love, Sports
    Henry Don't Got Love, Sports, Literary Mind
    Henry Don't Got Love
*/
