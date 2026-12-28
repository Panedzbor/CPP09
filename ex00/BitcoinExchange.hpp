#pragma once

#include <map>
#include <string>
#include <fstream>

#define DB "data.csv"
#define MAX_VALUE 1000

class BitcoinExchange {
    public:
        BitcoinExchange(const std::string& filename);
        BitcoinExchange(const BitcoinExchange& source);
        BitcoinExchange& operator=(const BitcoinExchange& source);
        ~BitcoinExchange();

        void run();

    private:
        void openIFile(std::ifstream& file, const std::string& name);
        void saveDB(void);
        void processInput(void);
        void calcOutput(const std::string& date, long* ldate, float value);
    
        std::map<std::string, float> _ratesDB;
        std::string _dbFilename;
        std::ifstream _dbFile;
        std::string _inputFilename;
        std::ifstream _inputFile;
};