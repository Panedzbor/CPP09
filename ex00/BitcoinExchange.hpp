#pragma once

#include <map>
#include <string>
#include <fstream>

#define DB data.csv

class BitcoinExchange {
    public:
        BitcoinExchange(const std::string& filename);
        BitcoinExchange(const BitcoinExchange& source);
        BitcoinExchange& operator=(const BitcoinExchange& source);
        ~BitcoinExchange();

        void openIFile(void);
        bool processInput(void);
        bool saveDB(void);
        void calcOutput(const std::string& date, long* ldate, float value);

    private:
        std::map<std::string, float> _ratesDB;
        std::map<std::string, float> _input;
        std::string _inputFilename;
        std::ifstream _inputFile;
};