#ifndef STOCKDATA_H
#define STOCKDATA_H

#include <string>

class StockData {
public:
    StockData(const std::string& date, double price, double open, double high, double low, const std::string& vol, const std::string& change, const std::string& stock, double quantity, double totalcost, double balance);
    std::string getDate() const;
    double getPrice() const;
    double getOpen() const;
    double getHigh() const;
    double getLow() const;
    std::string getVol() const;
    std::string getChange() const;
    std::string getStock() const;
    double getQuantity() const;
    double getTotalCost() const;
    double getBalance() const;
private:
    std::string date;
    double price;
    double open;
    double high;
    double low;
    std::string vol;
    std::string change;
    std::string stock;
    double quantity;
    double totalcost;
    double balance;
};

#endif // STOCKDATA_H
