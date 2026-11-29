// Vjezba 8, zadatak 3: napisite klase Vehicle, Car i Truck iznad main.

#include <iostream>
#include <string>
#include <vector>

// ovdje napisite klase
class Vehicle {
    std::string name;
    double km;
    double base;   // osnovna potrosnja, l/100 km

public:
    Vehicle(const std::string& n, double k, double b) : name(n), km(k), base(b) {}
    virtual ~Vehicle() = default;

    virtual double consumption() const { return base; }

    // nije virtualna, ali poziva virtualnu consumption()
    double fuel() const { return km * consumption() / 100; }

    virtual void print() const { std::cout << name << ": " << fuel() << " l"; }
};

class Car : public Vehicle {
    bool eco;

public:
    Car(const std::string& n, double k, double b, bool e) : Vehicle(n, k, b), eco(e) {}

    double consumption() const override {
        double c = Vehicle::consumption();   // bazna verzija
        return eco ? 0.8 * c : c;
    }
};

class Truck : public Vehicle {
    double cargo;   // teret u tonama

public:
    Truck(const std::string& n, double k, double b, double c) : Vehicle(n, k, b), cargo(c) {}

    double consumption() const override {
        return Vehicle::consumption() + 2 * cargo;   // 2 l vise po toni tereta
    }

    void print() const override {
        Vehicle::print();
        std::cout << " (teret " << cargo << " t)";
    }
};

int main()
{
    // Car: ime, kilometri, osnovna potrosnja (l/100 km), eco nacin
    Car clio("Clio", 200, 6.0, false);
    Car yaris("Yaris", 200, 6.0, true);
    // Truck: ime, kilometri, osnovna potrosnja (l/100 km), teret u tonama
    Truck iveco("Iveco", 300, 20.0, 5);

    std::vector<Vehicle*> fleet = {&clio, &yaris, &iveco};

    double total = 0;
    for (Vehicle* v : fleet) {
        v->print();
        std::cout << '\n';
        total += v->fuel();
    }
    std::cout << "ukupno: " << total << " l\n";
    return 0;
}

/*
Ocekivani ispis:

    Clio: 12 l
    Yaris: 9.6 l
    Iveco: 90 l (teret 5 t)
    ukupno: 111.6 l
*/
