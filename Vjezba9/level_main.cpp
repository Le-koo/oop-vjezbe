// Program za testiranje: zadatak 1
// Klase Enemy, Goblin, Bat, Ghost i Level te funkciju spawn napisite iznad funkcije main.
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>

class Enemy {
protected:
	std::string name;
	int hp;

public:
	Enemy(const std::string& name, int hp) : name(name), hp(hp) {}

	virtual ~Enemy() {
		std::cout << name << " nestaje" << std::endl;
	}

	virtual void take_damage(int d) {
		hp -= d;
		if (hp < 0) hp = 0;
	}

	void print() const {
	std::cout << name << " (" << hp << ")" << std::endl;
}

	bool is_dead() const {
		return hp <= 0;
	}


};

class Goblin : public Enemy {
public:
	Goblin() : Enemy("Goblin", 20) {}
};

class Bat : public Enemy {
private:
	int udarac = 0;

public:
	Bat() : Enemy("Bat", 15) {}

	void take_damage(int d) override {
		if (udarac % 2 == 0) {
			std::cout << "Bat izbjegne udarac" << std::endl;
		}
		else {
			Enemy::take_damage(d);
		}
		udarac++;
	}
};

class Ghost : public Enemy {
public:
	Ghost() : Enemy("Ghost", 30) {}

	void take_damage(int d) override {
		Enemy::take_damage(d / 2);
	}
};

class Level {
private:
	std::vector<std::unique_ptr<Enemy>> enemies;

public:
	Level() = default;

	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	void add(std::unique_ptr<Enemy> e) {
		enemies.push_back(std::move(e));
	}

	void print() const {
		for (const auto& e : enemies) {
			e->print();
		}
	}

	void explode(int d) {
		for (auto& e : enemies) {
			e->take_damage(d);
		}

		enemies.erase(
			std::remove_if(enemies.begin(), enemies.end(), [](const auto& e) {
			return e->is_dead();
		}),
			enemies.end()
			);
	}

};

std::unique_ptr<Enemy> spawn(const std::string& type) {
	if (type == "goblin") return std::make_unique<Goblin>();
	if (type == "bat") return std::make_unique<Bat>();
	if (type == "ghost") return std::make_unique<Ghost>();
	throw std::invalid_argument("nepoznat neprijatelj: " + type);
}


int main() {
	Level level;
	level.add(spawn("goblin"));
	level.add(spawn("bat"));

	auto ghost = spawn("ghost");
	level.add(std::move(ghost));
	level.print();

	std::cout << "--- bomba 12\n";
	level.explode(12);
	level.print();

	std::cout << "--- bomba 12\n";
	level.explode(12);
	level.print();

	try {
		level.add(spawn("dragon"));
	}
	catch (const std::invalid_argument& e) {
		std::cout << e.what() << '\n';
	}

	// Level copy = level;     // ne smije se prevesti

	std::cout << "--- kraj\n";
}

/* Ocekivani ispis:
Goblin (20)
Bat (15)
Ghost (30)
--- bomba 12
Goblin (8)
Bat (15)
Ghost (24)
--- bomba 12
Goblin nestaje
Bat (3)
Ghost (18)
nepoznat neprijatelj: dragon
--- kraj
Bat nestaje
Ghost nestaje
*/
