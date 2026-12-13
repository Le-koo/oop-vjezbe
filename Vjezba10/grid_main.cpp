// Program za testiranje: zadatak 6
// Klasu Grid<T> i funkciju print napisite iznad funkcije main.
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
class Grid {
private:
    int rows_;
    int cols_;
    std::vector<T> data_;

    void check_bounds(int r, int c) const {
        if (!contains(r, c)) {
            throw std::out_of_range("polje izvan mreze");
        }
    }

public:
    Grid(int rows, int cols, const T& initial) : rows_(rows), cols_(cols) {
        if (rows <= 0 || cols <= 0) {
            throw std::invalid_argument("mreza mora imati barem jedno polje");
        }
        data_.assign(static_cast<std::size_t>(rows) * cols, initial);
    }

    int rows() const { return rows_; }
    int cols() const { return cols_; }

    bool contains(int r, int c) const {
        return r >= 0 && r < rows_ && c >= 0 && c < cols_;
    }

    T& at(int r, int c) {
        check_bounds(r, c);
        return data_[static_cast<std::size_t>(r) * cols_ + c];
    }

    const T& at(int r, int c) const {
        check_bounds(r, c);
        return data_[static_cast<std::size_t>(r) * cols_ + c];
    }

    int count_cells(const T& val) const {
        return static_cast<int>(std::count(data_.begin(), data_.end(), val));
    }

    void fill(const T& val) {
        std::fill(data_.begin(), data_.end(), val);
    }
};

template <typename T>
void print(const Grid<T>& g) {
    for (int r = 0; r < g.rows(); ++r) {
        for (int c = 0; c < g.cols(); ++c) {
            std::cout << g.at(r, c) << ' ';
        }
        std::cout << '\n';
    }
}


int main() {
    Grid<char> map(3, 5, '.');                          // retci, stupci, pocetna vrijednost
    std::cout << map.rows() << 'x' << map.cols() << '\n';
    for (int c = 0; c < map.cols(); ++c)
        map.at(0, c) = '#';
    map.at(2, 4) = 'D';
    print(map);
    std::cout << "zidova: " << map.count_cells('#') << '\n';

    Grid<int> visits(2, 3, 0);
    ++visits.at(1, 2);
    ++visits.at(1, 2);
    ++visits.at(0, 0);
    print(visits);
    std::cout << "neposjecenih: " << visits.count_cells(0) << '\n';
    visits.fill(7);
    print(visits);

    const Grid<int>& view = visits;                     // samo za citanje
    std::cout << view.at(1, 1) << ' ' << std::boolalpha << view.contains(2, 0) << '\n';

    try {
        map.at(3, 0) = '#';
    } catch (const std::out_of_range& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
    try {
        Grid<char> none(0, 4, '.');
    } catch (const std::invalid_argument& e) {
        std::cout << "greska: " << e.what() << '\n';
    }
}

/* Ocekivani ispis:
3x5
# # # # # 
. . . . . 
. . . . D 
zidova: 5
1 0 0 
0 0 2 
neposjecenih: 4
7 7 7 
7 7 7 
7 false
greska: polje izvan mreze
greska: mreza mora imati barem jedno polje
*/
