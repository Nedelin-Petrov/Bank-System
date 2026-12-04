#pragma once
#include "BankSystem.h"
#include <string>

class Menu {
    private:
        BankSystem& bank;
        std::string title;
        std::string readLine(const std::string& prompt);
        int readInt(const std::string& prompt);
        long long readAmount(const std::string& prompt);
        void choiceLogicRegisterText();
        void registerFlow();
        void loginFlow();
        void customerMenu(int customerID);
        void listAccounts(int customerID);
        void createAccount(int customerID);
        void selectAccount(int customerID);
        void accountMenu(int customerID, int accountID);
        void showBalance(int customerID, int accountID);
        void depositFlow(int customerID, int accountID);
        void withdrawFlow(int customerID, int accountID);
        void transferFlow(int customerID, int accountID);
        void historyFlow(int customerID, int accountID);
    public:
        Menu(BankSystem& bank);
        Menu(BankSystem& bank, const std::string& title);
        BankSystem& getBank() const;
        const std::string& getTitle() const;
        void setTitle(const std::string& title);
        void run();
};
