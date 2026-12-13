// Program za testiranje: zadatak 5
// Funkcije hit_all, heal_all, survivors i armor_damage napisite izmedju funkcije print i funkcije main.
#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

void print(const std::string& label, const std::vector<int>& v) {
    std::cout << label << ":";
    for (int x : v)
        std::cout << ' ' << x;
    std::cout << '\n';
}

void hit_all(std::vector<int>& health, int dmg) {
    for (int& h : health) {
        h -= dmg;
    }
}

std::vector<int> heal_all(const std::vector<int>& health, int amount) {
    std::vector<int> res = health;
    for (int& h : res) {
        h = std::min(100, h + amount);
    }
    return res;
}

std::vector<int> survivors(const std::vector<int>& health) {
    std::vector<int> res;
    std::copy_if(health.begin(), health.end(), std::back_inserter(res), [](int h) {
        return h > 0;
    });
    return res;
}

std::vector<int> armor_damage(const std::vector<int>& attack, const std::vector<int>& armor) {
    std::vector<int> dmg;
    dmg.reserve(attack.size());
    for (std::size_t i = 0; i < attack.size(); ++i) {
        dmg.push_back(std::max(0, attack[i] - armor[i]));
    }
    return dmg;
}

int main() {
    std::vector<int> health{40, 15, 100, 5, 70};          // zdravlje neprijatelja
    print("pocetak", health);

    hit_all(health, 20);                                  // mijenja health
    print("nakon udarca", health);

    std::vector<int> healed = heal_all(health, 50);       // health ostaje isti
    print("izlijeceni", healed);
    print("health", health);

    std::vector<int> alive = survivors(health);
    print("zivi", alive);
    hit_all(alive, 30);
    print("zivi nakon drugog udarca", survivors(alive));

    std::vector<int> attack{10, 25, 40, 5};
    std::vector<int> armor{5, 30, 15, 5};
    print("steta", armor_damage(attack, armor));
}

/* Ocekivani ispis:
pocetak: 40 15 100 5 70
nakon udarca: 20 -5 80 -15 50
izlijeceni: 70 45 100 35 100
health: 20 -5 80 -15 50
zivi: 20 80 50
zivi nakon drugog udarca: 50 20
steta: 5 0 25 0
*/
