#pragma once

class Animal;

class Counter {
private:
    int total = 0;

public:
    void add(const Animal& animal);
    int total_legs() const { return total; }
};
