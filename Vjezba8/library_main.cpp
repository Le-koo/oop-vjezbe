// Vjezba 8, zadatak 4: napisite klase Item, Book, Film, Member i Library iznad main.

#include <iostream>
#include <string>
#include <vector>

class Item {
protected:
    std::string title;

public:
    explicit Item(const std::string& title) : title(title) {}
    virtual ~Item() = default;
    virtual void print() const = 0;
};

class Book : public Item {
private:
    std::string author;

public:
    Book(const std::string& title, const std::string& author)
        : Item(title), author(author) {}

    void print() const override {
        std::cout << title << " (" << author << ")";
    }
};

class Film : public Item {
private:
    int minutes;

public:
    Film(const std::string& title, int minutes)
        : Item(title), minutes(minutes) {}

    void print() const override {
        std::cout << title << " [" << minutes << " min]";
    }
};

class Member {
private:
    std::string name;
    std::vector<Item*> items;

public:
    explicit Member(const std::string& name) : name(name) {}

    void add_item(Item* item) {
        items.push_back(item);
    }

    Item* remove_at(size_t index) {
        if (index >= items.size()) return nullptr;
        Item* item = items[index];
        items.erase(items.begin() + static_cast<std::ptrdiff_t>(index));
        return item;
    }

    void print() const {
        std::cout << name << ":";
        for (const Item* item : items) {
            std::cout << ' ';
            item->print();
        }
        std::cout << '\n';
    }
};

class Library {
private:
    std::vector<Item*> items;

public:
    void add(Item* item) {
        if (item != nullptr) {
            items.push_back(item);
        }
    }

    bool lend(size_t index, Member& member) {
        if (index >= items.size()) {
            return false;
        }
        Item* item = items[index];
        items.erase(items.begin() + static_cast<std::ptrdiff_t>(index));
        member.add_item(item);
        return true;
    }

    void take_back(Member& member, size_t index) {
        Item* item = member.remove_at(index);
        if (item != nullptr) {
            items.push_back(item);
        }
    }

    void print() const {
        std::cout << "knjiznica:";
        for (const Item* item : items) {
            std::cout << ' ';
            item->print();
        }
        std::cout << '\n';
    }
};

int main()
{
    Book dune("Dina", "Frank Herbert");
    Film dune_film("Dina", 155);
    Book odyssey("2001: Odiseja u svemiru", "Arthur C. Clarke");

    Library lib;
    lib.add(&dune);
    lib.add(&dune_film);
    lib.add(&odyssey);
    lib.print();

    Member ana("Ana");
    lib.lend(1, ana);
    std::cout << lib.lend(5, ana) << '\n';
    lib.print();
    ana.print();

    lib.take_back(ana, 0);
    lib.print();
    ana.print();
    return 0;
}

/*
Ocekivani ispis:

    knjiznica: Dina (Frank Herbert) Dina [155 min] 2001: Odiseja u svemiru (Arthur C. Clarke)
    0
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke)
    Ana: Dina [155 min]
    knjiznica: Dina (Frank Herbert) 2001: Odiseja u svemiru (Arthur C. Clarke) Dina [155 min]
    Ana:
*/
