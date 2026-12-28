#include "BitcoinExchange.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <sstream>
#include <cstdlib>
#include <iomanip>

BitcoinExchange::BitcoinExchange(const std::string& filename)
:   _dbFilename(DB),
    _inputFilename(filename)
{}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& source)
:   _ratesDB(source._ratesDB),
    _dbFilename(source._dbFilename),
    _inputFilename(source._inputFilename)
{}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& source)
{
    if (this == &source)
        return *this;

    _inputFilename = source._inputFilename;
    _ratesDB = source._ratesDB;
    _dbFilename = source._dbFilename;
    return *this;
}

BitcoinExchange::~BitcoinExchange()
{}

void BitcoinExchange::openIFile(std::ifstream& file, const std::string& name)
{
    file.open(name.c_str());
    
    if (!file.is_open())
        throw std::runtime_error("Error: could not open file.");
}

bool validateDay(long lday, long lmonth, long lyear)
{
    bool leapYear = (lyear % 4 == 0) && (lyear % 100 != 0 || lyear % 400 == 0);

    if (leapYear && lmonth == 2 && lday > 29)
        return false;
    if (!leapYear && lmonth == 2 && lday > 28)
        return false;
    if ((lmonth == 4 || lmonth == 6 || lmonth == 9 || lmonth == 11) && lday > 30)
        return false;
    
    return true;
}

enum mode
{
    INPUT,
    DATABASE
};

void validateDate(const std::string& date, long* ldate, const std::string& buffer, bool mode = INPUT)
{
    std::string addition;
    addition = (mode == DATABASE ? "in database " : "");
    
    if (date.size() != 10)
        throw std::runtime_error("Error: bad input " + addition + "=> " + buffer);
    
    if (date[4] != '-' || date[7] != '-')
        throw std::runtime_error("Error: bad input " + addition + "=> " + buffer);
    
    std::string year = date.substr(0, 4);
    char* end;
    long lyear = std::strtol(year.c_str(), &end, 10);
    if (lyear <= 0 || *end != '\0')
        throw std::runtime_error("Error: bad input " + addition + "=> " + buffer);
    
    std::string month = date.substr(5, 2);
    long lmonth = std::strtol(month.c_str(), &end, 10);
    if (!(lmonth && !*end) || !(lmonth >= 1 && lmonth <= 12))
        throw std::runtime_error("Error: bad input " + addition + "=> " + buffer);

    std::string day = date.substr(8, 2);
    long lday = std::strtol(day.c_str(), &end, 10);
    if (!(lday && !*end) || !(lday >= 1 && lday <= 31) || !validateDay(lday, lmonth, lyear))
        throw std::runtime_error("Error: bad input " + addition + "=> " + buffer);
    
    if (ldate)
    {
        ldate[0] = lyear;
        ldate[1] = lmonth;
        ldate[2] = lday;
    }
}

float validateValue(const std::string& value, const std::string& buffer, bool mode = INPUT)
{
    std::string addition;
    addition = (mode == DATABASE ? " in database" : "");
    
    char* end;
    double dval = std::strtod(value.c_str(), &end);
    if (end == value.c_str() || *end != '\0')
        throw std::runtime_error("Error: bad input" + addition + " => " + buffer);
    
    if (dval > MAX_VALUE && mode == INPUT)
        throw std::runtime_error("Error: too large number" + addition + ".");

    if (dval < 0)
        throw std::runtime_error("Error: not a positive number" + addition + ".");
    
    return static_cast<float>(dval);
}

void BitcoinExchange::processInput(void)
{
    std::string buffer;
    size_t count = 0;
    while (std::getline(_inputFile, buffer))
    {
        try
        {
            if (!count && buffer != "date | value")
                throw std::runtime_error("Error: header line absent");
            
            else if (count)
            {
                std::string::size_type pos;
                pos = buffer.find(" | ");
                if (pos == std::string::npos)
                    throw std::runtime_error("Error: bad input => " + buffer);
                
                std::string date = buffer.substr(0, pos); //std::cout << "date: " << date << "\n";
                long ldate[3] = {0, 0, 0};
                validateDate(date, ldate, buffer);

                std::string value = buffer.substr(pos + 3); //std::cout << "value: " << value << "\n";
                float fval = validateValue(value, buffer);

                calcOutput(date, ldate, fval);
            }
        }
        catch(const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        count++;
    }
}

void parseEarliestDay(long* mindate, const std::map<std::string, float>& db)
{
    std::string dateStr = db.begin()->first;
    validateDate(dateStr, mindate, "");
}

void parseLatestDay(long* maxdate, const std::map<std::string, float>& db)
{
    std::string dateStr = db.rbegin()->first;
    validateDate(dateStr, maxdate, "");
}

bool isEarlier(long* date1, long* date2)
{
    if (date1[0] < date2[0])
        return true;
    else if (date1[0] > date2[0])
        return false;

    if (date1[1] < date2[1])
        return true;
    else if (date1[1] > date2[1])
        return false;

    if (date1[2] < date2[2])
        return true;
    else if (date1[2] > date2[2])
        return false;
    
    return false;
}

void assignPrevDay(long& year, long& month, long& day)
{
    if (day - 1 == 0)
    {
        if (month - 1 == 0)
        {
            --year;
            month = 12;
            day = 31;
        }
        else
        {
            --month;
            day = 31;
            while (!validateDay(day, month, year))
                --day;
        }
    }
    else
        --day;
}

std::string convertDateToStr(const long& year, const long& month, const long& day)
{
    std::ostringstream stream;

    std::string zeroM = (month / 10 == 0 ? "0" : "");
    std::string zeroD = (day / 10 == 0 ? "0" : "");

    stream << year << "-" << zeroM << month << "-" << zeroD << day;
    //std::cout << stream.str();
    return stream.str();
}

float findPrevDateRate(const long* ldate, const std::map<std::string, float>& db)
{
    long year = ldate[0];
    long month = ldate[1];
    long day = ldate[2];
    std::string strPrevDate;

    while (true)
    {
        assignPrevDay(year, month, day);
        strPrevDate = convertDateToStr(year, month, day);
        if (db.find(strPrevDate) != db.end())
            break;
    }
    return (db.find(strPrevDate)->second);
}

float getPrevRate(long* ldate, const std::map<std::string, float>& db)
{
    long minDate[3];
    parseEarliestDay(minDate, db);

    if (isEarlier(ldate, minDate))
        throw std::runtime_error("Error: date is out of range");
    
    long maxDate[3];
    parseLatestDay(maxDate, db);

    if (isEarlier(maxDate, ldate))
        return db.rbegin()->second;

    return findPrevDateRate(ldate, db);
}

std::string formatNumber(float number)
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << number;

    std::string text = out.str();
    while (!text.empty() && text[text.size() - 1] == '0')
        text.erase(text.size() - 1);
    if (!text.empty() && text[text.size() - 1] == '.')
        text.erase(text.size() - 1);

    return text;
}

void BitcoinExchange::calcOutput(const std::string& date, long* ldate, float value)
{
    float rate;
    float result;
    
    std::map<std::string, float>::const_iterator str_float = _ratesDB.find(date);
    if (str_float != _ratesDB.end())
        rate = str_float->second;
    else
        rate = getPrevRate(ldate, _ratesDB);
    
    if (rate && value > std::numeric_limits<float>::max() / rate)
        throw std::runtime_error("Error: too large number");
    
    result = value * rate;
    
    std::cout << date << " => " << value << " = " << formatNumber(result) << "\n";
}

void BitcoinExchange::saveDB()
{
    openIFile(_dbFile, _dbFilename);

    std::string buffer;
    size_t count = 0;
    while (std::getline(_dbFile, buffer))
    {
        if (!count && buffer != "date,exchange_rate")
            throw std::runtime_error("Error: header line absent in database");
        
        else if (count)
        {
            std::string::size_type pos;
            pos = buffer.find(',');
            if (pos == std::string::npos)
                throw std::runtime_error("Error: database corrupted");
            
            std::string date = buffer.substr(0, pos);
            long ldate[3];
            validateDate(date, ldate, buffer, DATABASE);

            std::string value = buffer.substr(pos + 1);
            float fval = validateValue(value, buffer, DATABASE);

            _ratesDB[date] = fval;
        }
        count++;
    }
    if (count < 2)
        throw std::runtime_error("Error: database is empty");
}

void BitcoinExchange::run()
{
    try
    {
        saveDB();
        openIFile(_inputFile, _inputFilename);
        processInput();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
}