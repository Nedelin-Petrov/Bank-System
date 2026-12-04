#include "Menu.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

Menu::Menu(BankSystem& bank) : bank(bank), title("Welcome to the Bank!") {}
Menu::Menu(BankSystem& bank, const std::string& title) : bank(bank) {
    setTitle(title);
}
BankSystem& Menu::getBank() const {
    return bank;
}
const std::string& Menu::getTitle() const {
    return title;
}
void Menu::setTitle(const std::string& title) {
    if (title.find_first_not_of(" \t\n\r") == std::string::npos) {
        throw std::invalid_argument("Title must not be empty.");
    }
    this->title = title;
}
void Menu::run() {
    std::cout << "----------------------\n";
    std::cout << title << "\n";
    std::cout << "----------------------\n";
    while (true) {
        choiceLogicRegisterText();
        int choice = readInt("");
        switch (choice) {
            case 1: {
                registerFlow();
                break;
            }
            case 2: {
                loginFlow();
                break;
            }
            case 0: {
                return;
            }
            default:
                std::cout << "Unknown choice.\n";
        }
    }
}
std::string Menu::readLine(const std::string &prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input closed");
    }
    return line;
}
int Menu::readInt(const std::string &prompt) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            size_t pos;
            int value = std::stoi(line,&pos);
            if (pos != line.size()) {
                throw std::invalid_argument("Extra characters");
            }
            return value;
        }
        catch (const std::logic_error &) {
            std::cout << "Please enter a whole number.\n";
        }
    }
}
long long Menu::readAmount(const std::string &prompt) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            return Utils::parseAmount(line);
        }
        catch (const std::exception& e) {
            std::cout << "Invalid amount: " << e.what() << "\n";
        }
    }
}
void Menu::choiceLogicRegisterText() {
    std::cout<<"1. Register\n";
    std::cout<<"2. Login\n";
    std::cout<<"0. Quit\n";
    std::cout<<"Choose action: ";
}
void Menu::registerFlow() {
    std::string name = readLine("Enter your name: ");
    std::string pin = readLine("Enter your pin: ");
    try {
        int id = bank.registerCustomer(name, pin);
        std::cout << "Registered! Your ID is " << id << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
void Menu::loginFlow() {
    int customerID = readInt("Enter your ID: ");
    std::string pin = readLine("Enter your pin: ");
    try {
        bank.login(customerID, pin);
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
        return;
    }
    std::cout << "Logged in!\n";
    customerMenu(customerID);
}
void Menu::customerMenu(int customerID) {
    while (true) {
        std::cout << "\n1. My accounts\n";
        std::cout << "2. New account\n";
        std::cout << "3. Select account\n";
        std::cout << "0. Logout\n";
        int choice = readInt("Choose action: ");
        switch (choice) {
            case 1: {
                listAccounts(customerID);
                break;
            }
            case 2: {
                createAccount(customerID);
                break;
            }
            case 3: {
                selectAccount(customerID);
                break;
            }
            case 0: {
                return;
            }
            default:
                std::cout << "Unknown choice.\n";
        }
    }
}
void Menu::listAccounts(int customerID) {
    std::vector<int> ids = bank.getAccountIds(customerID);
    if (ids.empty()) {
        std::cout << "You have no accounts yet.\n";
        return;
    }
    for (int accountID : ids) {
        std::cout << "Account #" << accountID << "  balance: "
                  << Utils::formatAmount(bank.getBalance(customerID, accountID)) << "\n";
    }
}
void Menu::createAccount(int customerID) {
    try {
        int accountID = bank.openAccount(customerID);
        std::cout << "New account #" << accountID << " created.\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
void Menu::selectAccount(int customerID) {
    int accountID = readInt("Enter account ID: ");
    try {
        bank.getBalance(customerID, accountID);
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
        return;
    }
    accountMenu(customerID, accountID);
}
void Menu::accountMenu(int customerID, int accountID) {
    while (true) {
        std::cout << "\nAccount #" << accountID << "\n";
        std::cout << "1. Balance\n";
        std::cout << "2. Deposit\n";
        std::cout << "3. Withdraw\n";
        std::cout << "4. Transfer\n";
        std::cout << "5. History\n";
        std::cout << "0. Back\n";
        int choice = readInt("Choose action: ");
        switch (choice) {
            case 1: {
                showBalance(customerID, accountID);
                break;
            }
            case 2: {
                depositFlow(customerID, accountID);
                break;
            }
            case 3: {
                withdrawFlow(customerID, accountID);
                break;
            }
            case 4: {
                transferFlow(customerID, accountID);
                break;
            }
            case 5: {
                historyFlow(customerID,accountID);
                break;
            }
            case 0: {
                return;
            }
            default:
                std::cout << "Unknown choice.\n";
        }
    }
}
void Menu::showBalance(int customerID, int accountID) {
    try {
        std::cout << "Balance: " << Utils::formatAmount(bank.getBalance(customerID, accountID)) << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
void Menu::depositFlow(int customerID, int accountID) {
    long long amount = readAmount("Amount to deposit: ");
    try {
        bank.deposit(customerID, accountID, amount);
        std::cout << "Deposited " << Utils::formatAmount(amount) << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
void Menu::withdrawFlow(int customerID, int accountID) {
    long long amount = readAmount("Amount to withdraw: ");
    try {
        bank.withdraw(customerID, accountID, amount);
        std::cout << "Withdrew " << Utils::formatAmount(amount) << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
void Menu::transferFlow(int customerID, int accountID) {
    int otherAccountID = readInt("Other account ID: ");
    long long amount = readAmount("Amount to transfer: ");
    try {
        bank.transfer(customerID, accountID, otherAccountID, amount);
        std::cout << "Transferred " << Utils::formatAmount(amount) << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
void Menu::historyFlow(int customerID, int accountID) {
    try {
        const std::vector<Transaction>& history = bank.getHistory(customerID, accountID);
        if (history.empty()) {
            std::cout << "We are sorry your history is empty.\n";
            return;
        }
        for (const Transaction& t : history) {
            std::cout << t << "\n";
        }
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}
