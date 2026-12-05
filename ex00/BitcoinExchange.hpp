#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>
#include <iostream>

class BitcoinExchange {
	private : 
		std::map<std::string, double> _exchangeRates;
		void ftParseCsvLine(const std::string &line);
		void ftParseInputLine(const std::string &line);

	public : 
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange &src);
		BitcoinExchange &operator=(const BitcoinExchange &rhs);
		~BitcoinExchange();

		void ftReadCsvFile(const std::string &filename);
		void ftReadInputFile(const std::string &filename);

};

#endif