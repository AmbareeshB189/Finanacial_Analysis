#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

std::map<std::string, std::string> FileManager::loadUsers(const std::string& filename) {
    std::map<std::string, std::string> users;
    std::ifstream file(filename.c_str());
    if (file.is_open()) {
        std::string username, password;
        while (file >> username >> password) {
            users[username] = password;
        }
        file.close();
    }
    return users;
}

std::vector<StockData> FileManager::loadStockData(const std::string& filename) {
    std::vector<StockData> data;
    std::ifstream file(filename.c_str());
    if (file.is_open()) {
        std::string line;
        bool isFirstLine = true;
        while (std::getline(file, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }
            std::stringstream ss(line);
            std::string date, vol, change, stock, price, open, high, low, quantity, totalcost, balance;
            std::getline(ss, date, ',');
            std::getline(ss, price, ',');
            std::getline(ss, open, ',');
            std::getline(ss, high, ',');
            std::getline(ss, low, ',');
            std::getline(ss, vol, ',');
            std::getline(ss, change, ',');
            std::getline(ss, stock, ',');
            std::getline(ss, quantity, ',');
            std::getline(ss, totalcost, ',');
            std::getline(ss, balance, ',');
            data.push_back(StockData(date, std::atof(price.c_str()), std::atof(open.c_str()), std::atof(high.c_str()), std::atof(low.c_str()), vol, change, stock, std::atof(quantity.c_str()), std::atof(totalcost.c_str()), std::atof(balance.c_str())));
        }
        file.close();
    }
    return data;
}

double FileManager::loadCurrentPrice(const std::string& filename, const std::string& stockName) {
    std::ifstream file(filename.c_str());
    if (file.is_open()) {
        std::string line;
        bool isFirstLine = true;
        while (std::getline(file, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }
            std::stringstream ss(line);
            std::string date, vol, change, stock;
            double price, open, high, low;
            std::getline(ss, date, ',');
            ss >> price;
            ss.ignore(1, ',');
            ss >> open;
            ss.ignore(1, ',');
            ss >> high;
            ss.ignore(1, ',');
            ss >> low;
            ss.ignore(1, ',');
            std::getline(ss, vol, ',');
            std::getline(ss, change, ',');
            std::getline(ss, stock, ',');
            if (stock == stockName) {
                file.close();
                return price;
            }
        }
        file.close();
    }
    return -1; // Return -1 if stock name not found
}

std::vector<double> FileManager::loadPrices(const std::string& filename) {
    std::vector<double> prices;
    std::ifstream file(filename.c_str());
    if (file.is_open()) {
        std::string line;
        bool isFirstLine = true;
        while (std::getline(file, line)) {
            if (isFirstLine) {
                isFirstLine = false;
                continue;
            }
            std::stringstream ss(line);
            std::string date, vol, change, stock;
            double price, open, high, low;
            std::getline(ss, date, ',');
            ss >> price;
            ss.ignore(1, ',');
            ss >> open;
            ss.ignore(1, ',');
            ss >> high;
            ss.ignore(1, ',');
            ss >> low;
            ss.ignore(1, ',');
            std::getline(ss, vol, ',');
            std::getline(ss, change, ',');
            std::getline(ss, stock, ',');
            prices.push_back(price);
        }
        file.close();
    }
    return prices;
}
