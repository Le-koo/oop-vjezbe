#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class Enemy {
protected:
    std::string name;
public:
    Enemy(const std::string& n) : name(n) {}
    // Greska 1: destruktor mora biti virtualan da se pozovu destruktori izvedenih klasa
    virtual ~Enemy() = default;
    virtual void update() = 0;
    const std::string& get_name() const { return name; }
};

class Goblin : public Enemy {
public:
    Goblin() : Enemy("Goblin") {}
    ~Goblin() { std::cout << "~Goblin\n"; }
    void update() override { std::cout << "Goblin trci\n"; }
};

class Bat : public Enemy {
public:
    Bat() : Enemy("Bat") {}
    ~Bat() { std::cout << "~Bat\n"; }
    // Greska 2: Bat mora implementirati update() override umjesto samo fly()
    void update() override { std::cout << "Bat leti\n"; }
};

std::unique_ptr<Enemy> spawn(const std::string& type) {
    if (type == "goblin") return std::make_unique<Goblin>();
    if (type == "bat") return std::make_unique<Bat>();
    throw std::invalid_argument("nepoznat neprijatelj: " + type);
}

int main() {
    std::vector<std::unique_ptr<Enemy>> enemies;
    enemies.push_back(spawn("goblin"));
    enemies.push_back(spawn("bat"));

    auto boss = spawn("goblin");
    // Greske 4, 5 i 6: unique_ptr se ne kopira nego premjesta s std::move,
    // a nakon std::move se premjesteni unique_ptr ne dereferencira
    std::cout << "boss: " << boss->get_name() << '\n';
    Enemy* target_ptr = boss.get();
    enemies.push_back(std::move(boss));

    for (const auto& e : enemies)
        e->update();
    std::cout << "meta: " << target_ptr->get_name() << '\n';

    try {
        enemies.push_back(spawn("dragon"));
    }
    // Greska 3: specificniji catch (std::invalid_argument) mora doci prije std::exception
    catch (const std::invalid_argument& e) {
        std::cout << "nepoznat tip: " << e.what() << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "nesto nije u redu\n";
    }
}