#include "RPN.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <stack>
#include <cctype>
#include <limits>
#include <stdexcept>

RPN::RPN(){

}

RPN::RPN(const RPN &){

}

RPN &RPN::operator=(const RPN &){

	return (*this);
}

void RPN::ftCalculator(const char *expression){
	std::istringstream input(expression);
	std::string token;
	std::stack<int> stackNumbers;

	while (std::getline(input, token, ' ')) {
		if (token.empty()){
			continue;
		}

		if (token.size() != 1){
			throw (std::runtime_error("Error"));
		}
		char c = token[0];
		if (std::isdigit(static_cast<unsigned char>(c))){
			stackNumbers.push(c - 48);
		} else if (c == '+' || c == '-' || c == '*' || c == '/'){
			if (stackNumbers.size() < 2){
				throw (std::runtime_error("Error"));
			}
			int right = stackNumbers.top();
			stackNumbers.pop();
			int left = stackNumbers.top();
			stackNumbers.pop();

			// Convertir avant le calcul pour obtenir le résultat intermédiaire en long
			const long wideLeft = static_cast<long>(left);
			long res;
			if (c == '+'){
				res = wideLeft + right;
			} else if (c == '-'){
				res = wideLeft - right;
			} else if (c == '*'){
				res = wideLeft * right;
			} else {
				if (right == 0){
					throw (std::runtime_error("Error"));
				}
				res = wideLeft / right;
			}
			// La pile stocke des int, donc vérifier les bornes avant la conversion
			if (res < std::numeric_limits<int>::min() || res > std::numeric_limits<int>::max()){
				throw (std::runtime_error("Error"));
			}
			stackNumbers.push(static_cast<int>(res));
		} else {
				throw (std::runtime_error("Error"));
		}
	}
	if (stackNumbers.size() != 1){
		throw (std::runtime_error("Error"));
	}
	std::cout << stackNumbers.top() << std::endl;
}

RPN::~RPN(){

}
