//Josh Crum
//Period 3
//final
//3 hours
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <random>
#include <iomanip>

class Stock {
public:
    std::string name;
    float price;

    Stock(std::string stockname, float initialprice)
        : name(stockname), price(initialprice) {}

    // How price is updated
    void updateprice(float percentagechange) {
        price += price * (percentagechange / 100.0f); 
        if (price < 0.01f) price = 0.01f; // Helps prevent negative and zero price
    }
};

int main() {
    // Base price of 250
    Stock myStock("TECH", 250.0f);

    float cash = 1000.0f; // Starting balance
    int sharesOwned = 0; // Owned stocks

    std::cout << "Starting Cash: $" << std::fixed << std::setprecision(2) << cash << "\n";

    int seconds = 5; // Countdown duration
    while (seconds > 0) {
        std::cout << "Time Remaining: " << seconds << " seconds\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
        --seconds;
    }
    std::cout << "Time's Up!\n";

    // Buy 1 share before the price changes 
    if (cash >= myStock.price) {
        cash -= myStock.price;
        sharesOwned++;
        std::cout << "Bought 1 share of " << myStock.name << " for $" << myStock.price << "!\n";
    } else {
        std::cout << "Not enough cash to buy a share!\n";
    }

    // RNG for percentage shift
    std::random_device rd;  
    std::mt19937 gen(rd()); 
    std::uniform_int_distribution<int> dist(-100, 100);

    int percentage = dist(gen);
    std::cout << "Random Percentage Change: " << percentage << "%\n";

    // Update the stock price 
    myStock.updateprice(static_cast<float>(percentage));

    // Display final price and portfolio status
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "New Price for " << myStock.name << ": $" << myStock.price << "\n";
    
    float totalNetWorth = cash + (sharesOwned * myStock.price);
    std::cout << "Your Shares: " << sharesOwned << " | Cash Left: $" << cash << " | Total Net Worth: $" << totalNetWorth << "\n";

    return 0;
}
