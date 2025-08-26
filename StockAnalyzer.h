#ifndef STOCKANALYZER_H
#define STOCKANALYZER_H

#include <vector>
#include "StockData.h"

class StockAnalyzer {
public:
    static void displayMenu();
    static void displayOptions();
    static void displayStatsMenu();
    static void sortStockValues(std::vector<StockData>& data);
    static void displayHighestOfHigh(const std::vector<StockData>& data);
    static void displayLowestOfLow(const std::vector<StockData>& data);
    static void displayAverageOfHigh(const std::vector<StockData>& data);
    static void displayAverageOfLow(const std::vector<StockData>& data);
    static void filterStocksByPrice(const std::vector<StockData>& data);
    static void filterStocksBasedOnName(const std::vector<StockData>& data);
    static double calculateAveragePrice(const std::vector<StockData>& data);
    static void checkBuyability(const std::vector<StockData>& data, const std::string& stockName, double currentPrice);
    static void displayStockStats(const std::string& stockFile);
    static double calculateMean(const std::vector<double>& prices);
    static double calculateMedian(std::vector<double> prices);
    static double calculateMode(const std::vector<double>& prices);
    static double calculateStandardDeviation(const std::vector<double>& prices);
private:
    static bool compareStockData(const StockData& a, const StockData& b);
};

#endif // STOCKANALYZER_H
