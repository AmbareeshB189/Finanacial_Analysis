#include "StockAnalyzer.h"
#include <iostream>
#include <algorithm>
#include <cmath>
#include <limits>
#include "FileManager.h"
void StockAnalyzer::displayMenu() {
    std::cout << "Menu:" << std::endl;
    std::cout << "1: Sort stocks" << std::endl;
    std::cout << "2: Display highest of high" << std::endl;
    std::cout << "3: Display lowest of low" << std::endl;
    std::cout << "4: Display average of high" << std::endl;
    std::cout << "5: Display average of low" << std::endl;
    std::cout << "6: Filter stocks based on name" << std::endl;
    std::cout << "7: Filter stocks based on price range" << std::endl;
    std::cout << "8: Exit" << std::endl;
}
void StockAnalyzer::displayOptions() {
    std::cout << "Options:" << std::endl;
    std::cout << "1: Summary" << std::endl;
    std::cout << "2: Buyability" << std::endl;
    std::cout << "3: Stats" << std::endl;
    std::cout << "4: Exit" << std::endl;
}
void StockAnalyzer::displayStatsMenu() {
    std::cout << "Stats Menu:" << std::endl;
    std::cout << "1: Display Stock Stats" << std::endl;
    std::cout << "2: Exit" << std::endl;
}
void StockAnalyzer::sortStockValues(std::vector<StockData>& data) {
    std::sort(data.begin(), data.end(), compareStockData);
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        std::cout<<"Date,Price,Open,High,Low,Vol,Change%,Stock"<<std::endl;
        std::cout << it->getDate() << " " << it->getPrice() << " " << it->getOpen() << " " << it->getHigh() << " " << it->getLow() << " " << it->getVol() << " " << it->getChange() << " " << it->getStock() << std::endl;
    }
}
bool StockAnalyzer::compareStockData(const StockData& a, const StockData& b) {
    return a.getPrice() < b.getPrice();
}
void StockAnalyzer::displayHighestOfHigh(const std::vector<StockData>& data) {
    double highestHigh = 0.0;
    std::string stockName = "";
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        if (it->getHigh() > highestHigh) {
            highestHigh = it->getHigh();
            stockName = it->getStock();
        }
    }
    std::cout << "Stock Name: " << stockName << std::endl;
    std::cout << "Highest of High: " << highestHigh << std::endl;
}
void StockAnalyzer::displayLowestOfLow(const std::vector<StockData>& data) {
    if (data.empty()) {
        std::cout << "No stock data available." << std::endl;
        return;
    }
    double lowestLow = data[0].getLow();
    std::string stockName = data[0].getStock();
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        if (it->getLow() < lowestLow) {
            lowestLow = it->getLow();
            stockName = it->getStock();
        }
    }
    std::cout << "Stock Name: " << stockName << std::endl;
    std::cout << "Lowest of Low: " << lowestLow << std::endl;
}
void StockAnalyzer::displayAverageOfHigh(const std::vector<StockData>& data) {
    double totalHigh = 0.0;
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        totalHigh += it->getHigh();
    }
    double averageHigh = totalHigh / data.size();
    std::cout << "Average of High: " << averageHigh << std::endl;
}
void StockAnalyzer::displayAverageOfLow(const std::vector<StockData>& data) {
    double totalLow = 0.0;
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        totalLow += it->getLow();
    }
    double averageLow = totalLow / data.size();
    std::cout << "Average of Low: " << averageLow << std::endl;
}
void StockAnalyzer::filterStocksByPrice(const std::vector<StockData>& data) {
    while (true) {
        double minPrice, maxPrice;
        std::cout << "Enter minimum price: ";
        std::cin >> minPrice;
        std::cout << "Enter maximum price: ";
        std::cin >> maxPrice;
        bool found = false;
        std::cout << "Stocks in the price range " << minPrice << " to " << maxPrice << ":" << std::endl;
        for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
            if (it->getPrice() >= minPrice && it->getPrice() <= maxPrice) {
                std::cout<<"Date,Price,Open,High,Low,Vol,Change%,Stock"<<std::endl;
                std::cout << it->getDate() << " " << it->getPrice() << " " << it->getOpen() << " " << it->getHigh() << " " << it->getLow() << " " << it->getVol() << " " << it->getChange() << " " << it->getStock() << std::endl;
                found = true;
            }
        }
        if (!found) {
            std::cout << "No stocks found in this price range." << std::endl;
        }
        char choice;
        std::cout << "Do you want to filter stocks by another price range? (y/n): ";
        std::cin >> choice;
        if (choice == 'n' || choice == 'N') {
            break;
        }
    }
}
void StockAnalyzer::filterStocksBasedOnName(const std::vector<StockData>& data) {
    while (true) {
        std::string stockName;
        std::cout << "Enter the stock name to filter: (e.g., TCS, SBI, RELIANCE, ADANI, INFY): ";
        std::cin >> stockName;
        bool found = false;
        for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
            if (it->getStock() == stockName) {
                std::cout<<"Date,Price,Open,High,Low,Vol,Change%,Stock"<<std::endl;
                std::cout << it->getDate() << " " << it->getPrice() << " " << it->getOpen() << " " << it->getHigh() << " " << it->getLow() << " " << it->getVol() << " " << it->getChange() << " " << it->getStock() << std::endl;
                found = true;
            }
        }
        if (!found) {
            std::cout << "Invalid stock" << std::endl;
        }
        char choice;
        std::cout << "Do you want to filter stocks by another name? (y/n): ";
        std::cin >> choice;
        if (choice == 'n' || choice == 'N') {
            break;
        }
    }
}
double StockAnalyzer::calculateAveragePrice(const std::vector<StockData>& data) {
    double total = 0.0;
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        total += it->getPrice();
    }
    return total / data.size();
}
void StockAnalyzer::checkBuyability(const std::vector<StockData>& data, const std::string& stockName, double currentPrice) {
    bool stockFound = false;
    for (std::vector<StockData>::const_iterator it = data.begin(); it != data.end(); ++it) {
        if (it->getStock() == stockName) {
            stockFound = true;
            break;
        }
    }
    if (!stockFound) {
        std::cout << "Invalid stock: " << stockName << std::endl;
        return;
    }
    double averagePrice = calculateAveragePrice(data);
    double difference = currentPrice - averagePrice;
    std::cout << "Average Price: " << averagePrice << std::endl;
    std::cout << "Current Price: " << currentPrice << std::endl;
    std::cout << "Difference: " << difference << std::endl;
    if (difference > 0) {
        std::cout << "It is risky to buy " << stockName << " at the current price." << std::endl;
    } else {
        std::cout << "It is not risky to buy " << stockName << " at the current price." << std::endl;
    }
}
void StockAnalyzer::displayStockStats(const std::string& stockFile) {
    std::vector<double> prices = FileManager::loadPrices(stockFile);
    if (prices.empty()) {
        std::cout << "No data available for the specified stock." << std::endl;
        return;
    }
    double mean = calculateMean(prices);
    double median = calculateMedian(prices);
    double mode = calculateMode(prices);
    double stdDev = calculateStandardDeviation(prices);
    double highest = *std::max_element(prices.begin(), prices.end());
    double lowest = *std::min_element(prices.begin(), prices.end());
    std::cout << "Stock Statistics:" << std::endl;
    std::cout << "Mean: " << mean << std::endl;
    std::cout << "Median: " << median << std::endl;
    std::cout << "Mode: " << mode << std::endl;
    std::cout << "Standard Deviation: " << stdDev << std::endl;
    std::cout << "Highest Price: " << highest << std::endl;
    std::cout << "Lowest Price: " << lowest << std::endl;
}
double StockAnalyzer::calculateMean(const std::vector<double>& prices) {
    double sum = 0.0;
    for (std::vector<double>::const_iterator it = prices.begin(); it != prices.end(); ++it) {
        sum += *it;
    }
    return sum / prices.size();
}
double StockAnalyzer::calculateMedian(std::vector<double> prices) {
    std::sort(prices.begin(), prices.end());
    size_t size = prices.size();
    if (size % 2 == 0) {
        return (prices[size / 2 - 1] + prices[size / 2]) / 2;
    } else {
        return prices[size / 2];
    }
}
double StockAnalyzer::calculateMode(const std::vector<double>& prices) {
    std::map<double, int> frequency;
    for (std::vector<double>::const_iterator it = prices.begin(); it != prices.end(); ++it) {
        frequency[*it]++;
    }
    int maxCount = 0;
    double mode = prices[0];
    for (std::map<double, int>::const_iterator it = frequency.begin(); it != frequency.end(); ++it) {
        if (it->second > maxCount) {
            maxCount = it->second;
            mode = it->first;
        }
    }
    return mode;
}
double StockAnalyzer::calculateStandardDeviation(const std::vector<double>& prices) {
    double mean = calculateMean(prices);
    double sum = 0.0;
    for (std::vector<double>::const_iterator it = prices.begin(); it != prices.end(); ++it) {
        sum += std::pow(*it - mean, 2);
    }
    return std::sqrt(sum / prices.size());
}
