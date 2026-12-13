// Program za testiranje: zadatak 3
// Strukturu Patient i klasu Clinic napisite iznad funkcije print.
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>

struct Patient {
    std::string name;
    int urgency{0};
    int order{0};

    bool operator<(const Patient& other) const {
        if (urgency != other.urgency) {
            return urgency < other.urgency;
        }
        return order > other.order;
    }
};

class Clinic {
private:
    std::priority_queue<Patient> pq_;
    int arrival_counter_{0};

public:
    void arrive(const std::string& name) {
        pq_.push(Patient{name, 0, arrival_counter_++});
    }

    void arrive_urgent(const std::string& name, int urgency) {
        pq_.push(Patient{name, urgency, arrival_counter_++});
    }

    int waiting() const {
        return static_cast<int>(pq_.size());
    }

    Patient next() {
        if (pq_.empty()) {
            throw std::logic_error("nitko ne ceka");
        }
        Patient p = pq_.top();
        pq_.pop();
        return p;
    }
};

void print(const Patient& p) {
    std::cout << "pregled: " << p.name << " (" << p.urgency << ")\n";
}


int main() {
    Clinic clinic;
    clinic.arrive("Ana");
    clinic.arrive("Marko");
    clinic.arrive_urgent("Ivo", 3);                     // ime, hitnost
    clinic.arrive("Petra");
    clinic.arrive_urgent("Lucija", 5);
    std::cout << "ceka: " << clinic.waiting() << '\n';

    print(clinic.next());
    print(clinic.next());
    clinic.arrive_urgent("Tomislav", 4);
    while (clinic.waiting() > 0)
        print(clinic.next());

    try {
        clinic.next();
    } catch (const std::logic_error& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
ceka: 5
pregled: Lucija (5)
pregled: Ivo (3)
pregled: Tomislav (4)
pregled: Ana (0)
pregled: Marko (0)
pregled: Petra (0)
greska: nitko ne ceka
*/
