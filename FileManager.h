#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <map>
#include <vector>
#include <string>
#include "StockData.h"

class FileManager {
public:
    static std::map<std::string, std::string> loadUsers(const std::string& filename);
    static std::vector<StockData> loadStockData(const std::string& filename);
    static double loadCurrentPrice(const std::string& filename, const std::string& stockName);
    static std::vector<double> loadPrices(const std::string& filename);
};

#endif // FILEMANAGER_H
