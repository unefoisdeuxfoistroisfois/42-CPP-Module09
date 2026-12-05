#include "BitcoinExchange.hpp"
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <cerrno>

BitcoinExchange::BitcoinExchange(){
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &src)
	: _exchangeRates(src._exchangeRates){
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &rhs){
	if (this != &rhs){
		this->_exchangeRates = rhs._exchangeRates;
	}

	return (*this);
}

BitcoinExchange::~BitcoinExchange(){
}

void BitcoinExchange::ftParseInputLine(const std::string &line){
	std::string::size_type sep = line.find('|'); // stock pos du charactere

  if (sep == std::string::npos){ //no position
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

  std::string date = line.substr(0, sep);
	while (!date.empty() && date[date.size() - 1] == ' ') {
		date.erase(date.size() - 1);
	}

	// si taille de 10 et que il yá des -
	if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
		std::cerr << "Error: bad input => " << line << std::endl;
		return;
	}

	// année mois jour
	for (std::string::size_type i = 0; i < date.size(); i++) {
		if (i == 4 || i == 7) {
			continue;
		}
		if (date[i] < '0' || date[i] > '9') {
			std::cerr << "Error: bad input => " << line << std::endl;
			return;
		}
	}

	// mois
	int month = (date[5] - 48) * 10 + (date[6] - 48);
	if (month < 1 || month > 12) {
		std::cerr << "Error: bad input => " << line << std::endl;
		return;
	}

	// jour
	int day = (date[8] - 48) * 10 + (date[9] - 48);
	const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	int year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 + (date[2] - '0') * 10 + (date[3] - '0');
	int maxDay = daysInMonth[month - 1];
	bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	if (month == 2 && isLeapYear) {
		maxDay = 29;
	}

	if (day < 1 || day > maxDay) {
		std::cerr << "Error: bad input => " << line << std::endl;
		return;
	}

  std::string valueText = line.substr(sep + 1);

	const char *start = valueText.c_str();
	char *end = NULL;

	errno = 0;
	double quantity = std::strtod(start, &end);
	// NaN est la seule valeur qui est différente d'elle-même.
	if (end == start || *end != '\0' || errno == ERANGE || quantity != quantity) {
		std::cerr << "Error: bad input => " << line << std::endl;
		return ;
	}

	if (quantity < 0){
		std::cerr << "Error: not a positive number." << std::endl;
		return ;
	}

	if (quantity > 1000){
		std::cerr << "Error: too large a number." << std::endl;
		return ;
	}

	// Le format AAAA-MM-JJ permet à la map de trier les dates par ordre chronologique.
	// lower_bound donne la première date égale ou postérieure à la date demandée.
	std::map<std::string, double>::const_iterator rate = this->_exchangeRates.lower_bound(date);
	if (rate == this->_exchangeRates.end() || rate->first != date) {
		if (rate == this->_exchangeRates.begin()) {
			std::cerr << "Error: no exchange rate available for " << date << std::endl;
			return;
		}
		// L'entrée précédente est la date disponible la plus proche avant la demande.
		--rate;
	}

	std::cout << date << " => " << quantity << " = " << quantity * rate->second << std::endl;
}

void BitcoinExchange::ftReadInputFile(const std::string &filename){
	std::ifstream file(filename.c_str());

	if (file.is_open() == false){
		throw (std::runtime_error("Error: could not open file."));
	}

	std::string line;

	if (!std::getline(file, line) || line != "date | value") {
	  throw std::runtime_error("Invalid input header");
	}

	while (std::getline(file, line)) {
		ftParseInputLine(line);
	}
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
	double rate = std::strtod(start, &end);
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

}
