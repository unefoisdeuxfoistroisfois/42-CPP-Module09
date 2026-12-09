#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <cstddef>
#include <list>
#include <vector>

class PmergeMe {
public:
	PmergeMe();
	PmergeMe(const PmergeMe &src);
	PmergeMe &operator=(const PmergeMe &rhs);
	~PmergeMe();

	void ftRun(int count, char **arguments) const;

private:
	struct Entry {
		int value;
		std::size_t id;

		Entry(int number, std::size_t identity);
		bool operator<(const Entry &other) const;
	};

	typedef std::vector<Entry> Vector;
	typedef std::list<Entry> List;

	static int ftParsePositiveInt(const char *text);
	static void ftSortVector(Vector &sequence);
	static void ftSortList(List &sequence);
};

#endif
