#include <iostream>
#include <map>
#include <vector>
#include <limits>
#include "StockData.h"
#include "FileManager.h"
#include "StockAnalyzer.h"
 
using namespace std;
 
int main() {

    string usersFile = "l.txt";

    map<string, string> users = FileManager::loadUsers(usersFile);

    string username, password;

    cout << "Enter username: ";

    cin >> username;

    cout << "Enter password: ";

    cin >> password;
 
    if (users.find(username) != users.end() && users[username] == password) {

        cout << "WELCOME TO STOCK PORTFOLIO ANALYSIS" << endl;

        vector<StockData> data;

        if (username == "Abhay") {

            data = FileManager::loadStockData("user1.txt");

        } else if (username == "Harika") {

            data = FileManager::loadStockData("user2.txt");

        } else if (username == "Suvarchala") {

            data = FileManager::loadStockData("user3.txt");

        } else if (username == "Ambareesh") {

            data = FileManager::loadStockData("user4.txt");

        }
 
        while (true) {

            StockAnalyzer::displayOptions();

            int option;

            cout << "Enter your option: ";

            cin >> option;

            if (cin.fail()) {

                cin.clear();

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Invalid input. Please enter a number between 1 and 4." << endl;

                continue;

            }
 
            switch (option) {

                case 1:

                    while (true) {

                        StockAnalyzer::displayMenu();

                        int choice;

                        cout << "Enter your choice: ";

                        cin >> choice;

                        if (cin.fail()) {

                            cin.clear();

                            cin.ignore(numeric_limits<streamsize>::max(), '\n');

                            cout << "Invalid input. Please enter a number between 1 and 8." << endl;

                            continue;

                        }
 
                        switch (choice) {

                            case 1:

                                StockAnalyzer::sortStockValues(data);

                                break;

                            case 2:

                                StockAnalyzer::displayHighestOfHigh(data);

                                break;

                            case 3:

                                StockAnalyzer::displayLowestOfLow(data);

                                break;

                            case 4:

                                StockAnalyzer::displayAverageOfHigh(data);

                                break;

                            case 5:

                                StockAnalyzer::displayAverageOfLow(data);

                                break;

                            case 6:

                                StockAnalyzer::filterStocksBasedOnName(data);

                                break;

                            case 7:

                                StockAnalyzer::filterStocksByPrice(data);

                                break;

                            case 8:

                                // Exit submenu and return to main menu

                                goto exit_submenu;

                            default:

                                cout << "Invalid choice. Please try again." << endl;

                        }

                    }

                    exit_submenu:

                    break;

                case 2: {

                    string stockName;

                    cout << "Enter the stock name (e.g., TCS, SBI, RELIANCE, ADANI, INFY): ";

                    cin >> stockName;

                    double currentPrice = FileManager::loadCurrentPrice("current.txt", stockName);

                    if (currentPrice != -1) {

                        StockAnalyzer::checkBuyability(data, stockName, currentPrice);

                    } else {

                        cout << "Stock name not found in current.txt." << endl;

                    }

                    break;

                }

                case 3:

                    StockAnalyzer::displayStatsMenu();

                    int statsChoice;

                    cout << "Enter your choice: ";

                    cin >> statsChoice;

                    if (statsChoice == 1) {

                        string stockName;

                        cout << "Enter the stock name (e.g., TCS, SBI, RELIANCE, ADANI, INFY): ";

                        cin >> stockName;

                        string stockFile = stockName + ".txt";

                        StockAnalyzer::displayStockStats(stockFile);

                    } else if (statsChoice == 2) {

                        break;

                    } else {

                        cout << "Invalid choice. Please try again." << endl;

                    }

                    break;

                case 4:

                    return 0;

                default:

                    cout << "Invalid option. Please try again." << endl;

            }

        }

    } else {

        cout << "Invalid username or password." << endl;

    }
 
    cout << "Press Enter to continue...";

    cin.ignore();

    cin.get();
 
    return 0;

}
 
