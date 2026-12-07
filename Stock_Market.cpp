//Josh Crum
//Period 3
//final
//5 hours
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <random>
#include <iomanip>
#include <atomic>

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

// Function to handle buying shares with limits 
void buyStock(Stock& stock, float& cash, int& sharesOwned, int quantityToBuy, bool& hasTradedThisCycle) {
    if (hasTradedThisCycle) {
        std::cout << "You dementia, you already made a transaction this cycle!\n";
        return;
    }

    if (quantityToBuy <= 0) {
        std::cout << "Invalid quantity to buy.\n";
        return;
    }

    float totalCost = stock.price * quantityToBuy;
    if (cash >= totalCost) {
        cash -= totalCost;
        sharesOwned += quantityToBuy;
        std::cout << "Successfully bought " << quantityToBuy << " share(s) for $" << totalCost << "!\n";
        hasTradedThisCycle = true; // Lock out further trades until next cycle
    } else {
        // Calculate maximum shares affordable 
        int maxAffordable = static_cast<int>(cash / stock.price);
        std::cout << "Broke boy! You can afford a maximum of " << maxAffordable << " share(s)\n";
    }
}

// Function to handle selling shares with limits 
void sellStock(Stock& stock, float& cash, int& sharesOwned, int quantityToSell, bool& hasTradedThisCycle) {
    if (hasTradedThisCycle) {
        std::cout << "You dementia, you already made a transaction this cycle!\n";
        return;
    }

    if (quantityToSell <= 0) {
        std::cout << "Invalid quantity to sell\n";
        return;
    }

    if (sharesOwned >= quantityToSell) {
        float totalRevenue = stock.price * quantityToSell;
        cash += totalRevenue;
        sharesOwned -= quantityToSell;
        std::cout << "Successfully sold " << quantityToSell << " share(s) for $" << totalRevenue << "!\n";
        hasTradedThisCycle = true; // Lock out further trades until next cycle
    } else {
        std::cout << "Learn to count! You only own " << sharesOwned << " share(s)\n";
    }
}

int main() {
    // Base price of 1
    Stock myStock("Mr. A Soul", 1.0f);

    float cash = 1000.0f; // Starting balance
    int sharesOwned = 0; // Owned stocks

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Starting Cash: $" << cash << "\n";

    // RNG setup for percentage shift
    std::random_device rd;  
    std::mt19937 gen(rd()); 
    std::uniform_int_distribution<int> dist(-1000, 1000);

    char choice;
    int quantity;

    // Interactive trading loop with 60-second time limit per round
    while (true) {
        bool hasTradedThisCycle = false;
        std::atomic<bool> timeUp(false);

        // Display portfolio status
        float totalNetWorth = cash + (sharesOwned * myStock.price);
        std::cout << "\n========================================\n";
        std::cout << "Stock: " << myStock.name << " | Current Price: $" << myStock.price << "\n";
        std::cout << "Your Shares: " << sharesOwned << " | Cash Left: $" << cash << " | Total Net Worth: $" << totalNetWorth << "\n";
        std::cout << "========================================\n";

        std::cout << "You have 60 seconds to make ONE buy/sell decision\n";

        // Launch background timer thread for 60 seconds
        std::thread timerThread([&timeUp]() {
            int seconds = 60;
            while (seconds > 0 && !timeUp) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
                --seconds;
            }
            if (!timeUp) {
                timeUp = true;
                std::cout << "\nTime's Up! Press ENTER to update market\n";
            }
        });

        // Trading phase within the 60-second window
        while (!timeUp) {
            std::cout << "Options: (b)uy, (s)ell, (q)uit: ";
            std::cin >> choice;

            if (timeUp) break;

            if (choice == 'b' || choice == 'B') {
                std::cout << "Enter quantity to buy: ";
                std::cin >> quantity;
                if (!timeUp) buyStock(myStock, cash, sharesOwned, quantity, hasTradedThisCycle);
            } 
            else if (choice == 's' || choice == 'S') {
                std::cout << "Enter quantity to sell: ";
                std::cin >> quantity;
                if (!timeUp) sellStock(myStock, cash, sharesOwned, quantity, hasTradedThisCycle);
            } 
            else if (choice == 'q' || choice == 'Q') {
                timeUp = true;
                if (timerThread.joinable()) timerThread.join();
                std::cout << "Exiting simulation. Final Net Worth: $" << totalNetWorth << "\n";
                return 0;
            } 
            else {
                std::cout << "Invalid choice. Please try again\n";
            }

            if (hasTradedThisCycle) {
                std::cout << "Trade completed. Waiting for timer to finish...\n";
                break;
            }
        }

        // Clean up timer thread
        timeUp = true;
        if (timerThread.joinable()) {
            timerThread.join();
        }

        // Update the stock price after the 60-second cycle ends
        int percentage = dist(gen);
        std::cout << "\nMarket updating... Random Percentage Change: " << percentage << "%\n";
        myStock.updateprice(static_cast<float>(percentage));
    }

    return 0;
}
