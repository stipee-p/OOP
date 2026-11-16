// Vjezba 7, zadatak 2: napisite klasu Money i operatore iznad main.
// Datoteka racun.txt mora biti u mapi iz koje se program pokrece.

#include <fstream>
#include <iostream>
#include <string>

// ovdje napisite klasu Money i operatore
class Money{
    int cents_total = 0;

public:

    Money(int euros = 0, int cents = 0) : cents_total(euros * 100 + cents) {}

    int euros() const { return cents_total / 100; }
    int cents() const { return cents_total % 100; }

Money& operator+=(const Money& other) {
cents_total += other.cents_total;
return *this;
}

friend bool operator<(const Money& a, const Money& b);
};

Money operator+(Money a, const Money& b) {
a += b;
return a;
}

bool operator<(const Money& a, const Money& b) {
return a.cents_total < b.cents_total;
}

std::ostream& operator<<(std::ostream& os, const Money& m) {
os << m.euros() << '.';
if (m.cents() < 10)
os << '0';
os << m.cents() << " EUR";
return os;
}

std::istream& operator>>(std::istream& is, Money& m) {
int e, c;
char dot;
if (is >> e >> dot >> c && dot == '.')
m = Money(e, c);
else
is.setstate(std::ios::failbit);
return is;

};

int main()
{
    Money a(1, 5);
    Money b(0, 95);
    std::cout << a << " + " << b << " = " << a + b << '\n';

    std::ifstream in("racun.txt");
    if (!in) {
        std::cout << "Datoteka racun.txt ne postoji\n";
        return 1;
    }

    std::string item;
    Money price;
    Money total;
    Money max_price;
    std::string max_item;
    int count = 0;
    while (in >> item >> price) {
        total += price;
        if (max_price < price) {
            max_price = price;
            max_item = item;
        }
        ++count;
    }
    if (!in.eof())
        std::cout << "Neispravan zapis: " << item << '\n';

    std::cout << "Stavki: " << count << '\n';
    std::cout << "Ukupno: " << total << '\n';
    std::cout << "Najskuplje: " << max_item << ' ' << max_price << '\n';
    return 0;
}

/*
Ocekivani ispis:

    1.05 EUR + 0.95 EUR = 2.00 EUR
    Neispravan zapis: Sok
    Stavki: 5
    Ukupno: 17.23 EUR
    Najskuplje: Kava 7.99 EUR
*/

