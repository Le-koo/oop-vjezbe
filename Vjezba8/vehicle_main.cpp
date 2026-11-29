// Vjezba 8, zadatak 3: napisite klase Vehicle, Car i Truck iznad main.

#include <iostream>
#include <string>
#include <vector>

class Vehicle {
protected:
    std::string name;
    double km;
    double base_l_per_100km;

public:
    Vehicle(const std::string& name, double km, double base_l_per_100km)
        : name(name), km(km), base_l_per_100km(base_l_per_100km) {}

    virtual ~Vehicle() = default;

    virtual double consumption() const {
        return base_l_per_100km;
    }

    double fuel() const {
        return km * consumption() / 100.0;
    }

    virtual void print() const {
        std::cout << name << ": " << fuel() << " l";
    }
};

class Car : public Vehicle {
private:
    bool eco;

public:
    Car(const std::string& name, double km, double base_l_per_100km, bool eco)
        : Vehicle(name, km, base_l_per_100km), eco(eco) {}

    double consumption() const override {
        double c = Vehicle::consumption();
        return eco ? c * 0.8 : c;
    }
};

class Truck : public Vehicle {
private:
    double cargo_tons;

public:
    Truck(const std::string& name, double km, double base_l_per_100km, double cargo_tons)
        : Vehicle(name, km, base_l_per_100km), cargo_tons(cargo_tons) {}

    double consumption() const override {
        return Vehicle::consumption() + 2.0 * cargo_tons;
    }

    void print() const override {
        Vehicle::print();
        std::cout << " (teret " << cargo_tons << " t)";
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
