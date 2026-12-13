#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ifstream in("bodovi.txt");
    if (!in) {
        std::cerr << "Greska pri otvaranju datoteke bodovi.txt\n";
        return 1;
    }

    std::vector<int> bodovi;
    int x;
    while (in >> x) {
        bodovi.push_back(x);
    }

    if (bodovi.empty()) {
        return 0;
    }

    int ukupno = static_cast<int>(bodovi.size());
    double suma = std::accumulate(bodovi.begin(), bodovi.end(), 0.0);
    double prosjek = suma / ukupno;
    int prolaz = static_cast<int>(std::count_if(bodovi.begin(), bodovi.end(), [](int b) {
        return b >= 50;
    }));
    int najbolji = *std::max_element(bodovi.begin(), bodovi.end());

    std::cout << "studenata: " << ukupno << '\n'
              << "prosjek: " << std::fixed << std::setprecision(2) << prosjek << '\n'
              << "prolaz: " << prolaz << '\n'
              << "najbolji: " << najbolji << '\n';
}