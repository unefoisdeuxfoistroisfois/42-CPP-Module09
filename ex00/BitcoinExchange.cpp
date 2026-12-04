#include "BitcoinExchange.hpp"
#include <fstream>
#include <string>
#include <stdexcept>
#include <stdlib.h>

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

void BitcoinExchange::ftParseCsvLine(const std::string &line){
	std::string::size_type comma = line.find(','); // stock pos de la virgule

  if (comma == std::string::npos){ //no position
		throw (std::runtime_error("Missing the comma in database"));
	}

  std::string date = line.substr(0, comma);
  std::string rateText = line.substr(comma + 1);

	const char *start = rateText.c_str();
	char *end = NULL;

	errno = 0;
	double rate = strtod(start, &end); // "12.5abc" -> strtod lit "12.5"  et le NULL c'est la valeur au quel strtod ne peux plus lire
	if (end == start || *end != '\0' || errno == ERANGE) {
    throw (std::runtime_error("Exchange rate out of range for " + date));
	} else {
    this->_exchangeRates[date] = rate;
	}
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
    throw (std::runtime_error("Database is empty"));
	}

	// si premeir ligne == date,exchange_rate
	if (line != "date,exchange_rate"){
    throw (std::runtime_error("Invalide database header"));
	}

	while (std::getline(file, line)){
    ftParseCsvLine(line);
	}

	std::cout << "Dates chargees : " << this->_exchangeRates.size() << std::endl;

}