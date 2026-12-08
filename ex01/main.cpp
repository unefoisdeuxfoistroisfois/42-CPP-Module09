#include "RPN.hpp"
#include <iostream>
#include <exception>

int	main(int argc, char **argv){
	if (argc != 2){
		std::cerr << "Usage : ./RPN \"expression\" " << std::endl;
		return (-1);
	}
	RPN objRpn;

	try{
		objRpn.ftCalculator(argv[1]);

	} catch (const std::exception &e){
		std::cerr << e.what() << std::endl;
		return (-1);
	}

	return (0);
}