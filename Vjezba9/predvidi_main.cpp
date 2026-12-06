// Zadatak 3: prije pokretanja napisite sto ce program ispisati.

/*
Predvideni ispis (out_of_range):
+a +b +c -c -b -a | main logic_error: nema neprijatelja | kraj
Hvata catch (const std::logic_error&) u main() jer je std::out_of_range podklasa od std::logic_error (dok load_level hvata samo std::invalid_argument).

Ako se baci std::invalid_argument:
+a +b +c -c -b | load_level: nema neprijatelja load_level kraj -a | kraj

Ako se baci std::runtime_error:
+a +b +c -c -b -a | main exception: nema neprijatelja | kraj
*/
#include <iostream>
#include <stdexcept>
#include <string>

class Trace {
    std::string name;
public:
    Trace(const std::string& n) : name(n) { std::cout << "+" << name << ' '; }
    ~Trace() { std::cout << "-" << name << ' '; }
};

void load_enemies() {
    Trace c("c");
    throw std::out_of_range("nema neprijatelja");
    std::cout << "load_enemies kraj ";
}

void load_map() {
    Trace b("b");
    load_enemies();
    std::cout << "load_map kraj ";
}

void load_level() {
    Trace a("a");
    try {
        load_map();
    }
    catch (const std::invalid_argument& e) {
        std::cout << "| load_level: " << e.what() << ' ';
    }
    std::cout << "load_level kraj ";
}

int main() {
    try {
        load_level();
    }
    catch (const std::logic_error& e) {
        std::cout << "| main logic_error: " << e.what() << ' ';
    }
    catch (const std::exception& e) {
        std::cout << "| main exception: " << e.what() << ' ';
    }
    std::cout << "| kraj\n";
}
