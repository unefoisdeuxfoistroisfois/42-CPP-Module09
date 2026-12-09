#include "PmergeMe.hpp"
#include <exception>
#include <iostream>

int main(int argc, char **argv) {
	if (argc < 2) {
		std::cerr << "Error" << std::endl;
		return (-1);
	}

	try {
		PmergeMe sorter;
		sorter.ftRun(argc - 1, argv + 1);
	} catch (const std::exception &e) {
		std::cerr << "Error" << std::endl;
		return (-1);
	}

	return (0);
}
