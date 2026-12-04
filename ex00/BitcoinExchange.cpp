#include "BitcoinExchange.hpp"
#include <fstream>
#include <string>
#include <stdexcept>

BitcoinExchange::BitcoinExchange(){
	std::cout << "BitcoinExchange default constructor called" << std::endl;

}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &src){
	std::cout << "BitcoinExchange copy constructor called" << std::endl;

	this->_exchangeRates = src._exchangeRates;

}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &rhs){
	std::cout << "BitcoinExchange assignment operator called" << std::endl;

	if (this != &rhs){
		this->_exchangeRates = rhs._exchangeRates;
	}

	return (*this);

}

BitcoinExchange::~BitcoinExchange(){
	std::cout << "BitcoinExchange destructor called" << std::endl;

}

void BitcoinExchange::ftReadCsvFile(const std::string &filename){

	std::ifstream file(filename.c_str());

	if (file.is_open() == false){
    throw std::runtime_error("Could not open database");
	} else {
		std::cout << "fichier ouvert" << std::endl;
	}

	std::string line;

	// si premier ligne vide
	if (!(std::getline(file,line))){
    throw std::runtime_error("Database is empty");
	}

	// si premeir ligne == date,exchange_rate
	if (line != "date,exchange_rate"){
    throw std::runtime_error("Invalide database header");
	}

	while (std::getline(file, line)){
		std::cout << line << std::endl;
	}
}