#include "StockData.h"

StockData::StockData(const std::string& date, double price, double open, double high, double low, const std::string& vol, const std::string& change, const std::string& stock, double quantity, double totalcost, double balance)
    : date(date), price(price), open(open), high(high), low(low), vol(vol), change(change), stock(stock), quantity(quantity), totalcost(totalcost), balance(balance) {}

std::string StockData::getDate() const {
    return date;
}

double StockData::getPrice() const {
    return price;
}

double StockData::getOpen() const {
    return open;
}

double StockData::getHigh() const {
    return high;
}

double StockData::getLow() const {
    return low;
}

std::string StockData::getVol() const {
    return vol;
}

std::string StockData::getChange() const {
    return change;
}

std::string StockData::getStock() const {
    return stock;
}

double StockData::getQuantity() const {
    return quantity;
}

double StockData::getTotalCost() const {
    return totalcost;
}

double StockData::getBalance() const {
    return balance;
}
