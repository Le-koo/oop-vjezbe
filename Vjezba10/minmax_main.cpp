// Program za testiranje: zadatak 2
// Klasu MinMax<T> napisite iznad strukture Song.
#include <iostream>
#include <stdexcept>
#include <string>
#include <iomanip>

template <typename T>
class MinMax{
private:
	T min_val{};
	T max_val{};
	bool imanema = false;

public:

	void add(const T& x);
	const T &min() const;
	const T &max() const;
};

template <typename T>
void MinMax<T>::add(const T& x) {
	if (!imanema) {
		min_val = x;
		max_val = x;
		imanema = true;
	}
	else {
		if (x < min_val) {
			min_val = x;
		}
		if (max_val<x) {
			max_val = x;
		}
	}

}

template <typename T>
const T& MinMax<T>::min() const {
	if (!imanema) {
		throw std::logic_error("nema vrijednosti");
	}
	return min_val;
}
template <typename T>
const T& MinMax<T>::max() const {
	if (!imanema) {
		throw std::logic_error("nema vrijednosti");
	}
	return max_val;
}

struct Song {
	std::string title;
	std::string artist;
	int seconds;
};

/* Ovdje napisite operatore < i <<.
   operator< usporedjuje pjesme po trajanju, a operator<< ispisuje naslov i trajanje. */

bool operator<(const Song& a, const Song& b) {
	return a.seconds < b.seconds;
}
std::ostream& operator<<(std::ostream& out, const Song& s) {
	int mins = s.seconds / 60;
	int secs = s.seconds % 60;
	out << s.title << " (" << mins << ":" << std::setw(2) << std::setfill('0') << secs << ")";
	return out;
}

int main() {
	// objekt predstavlja raspon temperatura
	MinMax<int> temp_range;
	for (int t : {4, -2, 7, 0, 3})
		temp_range.add(t);
	std::cout << temp_range.min() << ' ' << temp_range.max() << '\n';

	// objekt predstavlja raspon cijena
	MinMax<double> price_range;
	price_range.add(2.5);
	std::cout << price_range.min() << ' ' << price_range.max() << '\n';
	price_range.add(1.99);
	price_range.add(3.2);
	std::cout << price_range.min() << ' ' << price_range.max() << '\n';

	// objekt predstavlja najkracu i najduzu pjesmu
	MinMax<Song> song_range;
	song_range.add({ "Darkness", "RATM", 221 });          // naslov, izvodjac, sekunde
	song_range.add({ "B.Y.O.B.", "SOAD", 255 });
	song_range.add({ "Kalopsia", "QOTSA", 278 });
	song_range.add({ "Fight Like a Brave", "RHCP", 233 });
	std::cout << "najkraca: " << song_range.min() << '\n';
	std::cout << "najduza: " << song_range.max() << '\n';

	// objekt u koji nije dodana nijedna vrijednost
	MinMax<char> empty;
	try {
		std::cout << empty.min() << '\n';
	}
	catch (const std::logic_error& e) {
		std::cout << "greska: " << e.what() << '\n';
	}
}

/* Ocekivani ispis:
-2 7
2.5 2.5
1.99 3.2
najkraca: Darkness (3:41)
najduza: Kalopsia (4:38)
greska: nema vrijednosti
*/
