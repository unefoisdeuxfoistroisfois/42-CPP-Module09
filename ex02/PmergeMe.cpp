#include "PmergeMe.hpp"

#include <algorithm>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

PmergeMe::PmergeMe() {

}

PmergeMe::PmergeMe(const PmergeMe &) {

}

PmergeMe &PmergeMe::operator=(const PmergeMe &) {
	return (*this);

}

PmergeMe::~PmergeMe() {

}

PmergeMe::Entry::Entry(int number, std::size_t identity) : value(number), id(identity) {

}

bool PmergeMe::Entry::operator<(const Entry &other) const {
	return (value < other.value);
}

int PmergeMe::ftParsePositiveInt(const char *text) {
	if (*text == '+') {
		text++;
	}

	int value = 0;
	for (; *text; text++) {
		if (*text < '0' || *text > '9') {
			throw (std::invalid_argument("Expected a positive integer"));
		}
		const int digit = *text - '0';
		// Contrôler la borne avant de multiplier par 10.
		if (value > (std::numeric_limits<int>::max() - digit) / 10) {
			throw (std::out_of_range("Integer out of range"));
		}
		value = value * 10 + digit;
	}
	if (value == 0) {
		throw (std::invalid_argument("Expected a positive integer"));
	}
	return (value);
}

void PmergeMe::ftSortVector(Vector &sequence) {
	if (sequence.size() < 2) {
		return;
	}

	typedef std::pair<Entry, Entry> Pair;
	std::vector<Pair> pairs;
	Vector winners;
	pairs.reserve(sequence.size() / 2);
	winners.reserve(sequence.size() / 2);
	for (std::size_t i = 0; i + 1 < sequence.size(); i += 2) {
		Entry small = sequence[i];
		Entry large = sequence[i + 1];
		if (large < small) {
			std::swap(small, large);
		}
		pairs.push_back(Pair(small, large));
		winners.push_back(large);
	}
	ftSortVector(winners);

	// Les petites valeurs b1, b2, ... suivent l'ordre de leurs partenaires triés.
	Vector pending;
	pending.reserve((sequence.size() + 1) / 2);
	for (std::size_t i = 0; i < winners.size(); i++) {
		std::size_t pairIndex = 0;
		while (pairs[pairIndex].second.id != winners[i].id) {
			pairIndex++;
		}
		pending.push_back(pairs[pairIndex].first);
	}
	if (sequence.size() % 2 != 0) {
		pending.push_back(sequence.back());
	}

	Vector chain;
	chain.reserve(sequence.size());
	chain.push_back(pending.front());
	chain.insert(chain.end(), winners.begin(), winners.end());

	// Insérer par blocs Jacobsthal décroissants : b3, b2, b5, b4, etc.
	std::size_t inserted = 1;
	std::size_t boundary = 3;
	while (inserted < pending.size()) {
		const std::size_t last = std::min(boundary, pending.size());
		for (std::size_t index = last; index > inserted; index--) {
			Vector::iterator limit = chain.end();
			if (index <= winners.size()) {
				limit = chain.begin();
				while (limit->id != winners[index - 1].id) {
					limit++;
				}
			}
			chain.insert(std::lower_bound(chain.begin(), limit, pending[index - 1]),
				pending[index - 1]);
		}
		const std::size_t nextBoundary = boundary + 2 * inserted;
		inserted = last;
		boundary = nextBoundary;
	}
	sequence.swap(chain);
}

void PmergeMe::ftSortList(List &sequence) {
	if (sequence.size() < 2) {
		return;
	}

	typedef std::pair<Entry, Entry> Pair;
	std::list<Pair> pairs;
	List winners;
	List::const_iterator current = sequence.begin();
	const std::size_t pairCount = sequence.size() / 2;
	for (std::size_t i = 0; i < pairCount; i++) {
		Entry small = *current++;
		Entry large = *current++;
		if (large < small) {
			std::swap(small, large);
		}
		pairs.push_back(Pair(small, large));
		winners.push_back(large);
	}
	ftSortList(winners);

	List chain;
	// Un itérateur de list reste valide quand on insère un autre élément.
	typedef std::pair<Entry, List::iterator> Pending;
	std::list<Pending> pending;
	for (List::const_iterator winner = winners.begin(); winner != winners.end(); winner++) {
		std::list<Pair>::const_iterator pair = pairs.begin();
		while (pair->second.id != winner->id) {
			pair++;
		}
		List::iterator limit = chain.insert(chain.end(), *winner);
		pending.push_back(Pending(pair->first, limit));
	}
	if (current != sequence.end()) {
		pending.push_back(Pending(*current, chain.end()));
	}
	chain.push_front(pending.front().first);

	std::size_t inserted = 1;
	std::size_t boundary = 3;
	std::list<Pending>::const_iterator blockEnd = pending.begin();
	blockEnd++;
	while (inserted < pending.size()) {
		const std::size_t last = std::min(boundary, pending.size());
		for (std::size_t i = inserted; i < last; i++) {
			blockEnd++;
		}
		std::list<Pending>::const_iterator item = blockEnd;
		for (std::size_t i = last; i > inserted; i--) {
			item--;
			// Le partenaire est déjà dans la chaîne et fixe la fin de la recherche.
			chain.insert(std::lower_bound(chain.begin(), item->second, item->first),
				item->first);
		}
		const std::size_t nextBoundary = boundary + 2 * inserted;
		inserted = last;
		boundary = nextBoundary;
	}
	sequence.swap(chain);
}

void PmergeMe::ftRun(int count, char **arguments) const {
	const std::clock_t vectorStart = std::clock();
	Vector original;
	original.reserve(count);
	for (int i = 0; i < count; i++) {
		original.push_back(Entry(ftParsePositiveInt(arguments[i]), i));
	}
	Vector vectorSequence(original);
	ftSortVector(vectorSequence);
	const std::clock_t vectorEnd = std::clock();

	const std::clock_t listStart = std::clock();
	List listSequence;
	for (int i = 0; i < count; i++) {
		listSequence.push_back(Entry(ftParsePositiveInt(arguments[i]), i));
	}
	ftSortList(listSequence);
	const std::clock_t listEnd = std::clock();

	if (vectorStart == static_cast<std::clock_t>(-1) || vectorEnd == static_cast<std::clock_t>(-1) || listStart == static_cast<std::clock_t>(-1) || listEnd == static_cast<std::clock_t>(-1)) {
		throw (std::runtime_error("Clock unavailable"));
	}

	std::cout << "Before:";
	for (Vector::const_iterator it = original.begin(); it != original.end(); it++) {
		std::cout << ' ' << it->value;
	}
	std::cout << '\n' << "After:";
	for (Vector::const_iterator it = vectorSequence.begin(); it != vectorSequence.end(); it++) {
		std::cout << ' ' << it->value;
	}
	std::cout << '\n';

	const double microseconds = 1000000.0 / CLOCKS_PER_SEC;
	std::cout << std::fixed << std::setprecision(3);
	std::cout << "Time to process a range of " << count << " elements with std::vector : " << (vectorEnd - vectorStart) * microseconds << " us\n";
	std::cout << "Time to process a range of " << count << " elements with std::list : " << (listEnd - listStart) * microseconds << " us\n";
}
