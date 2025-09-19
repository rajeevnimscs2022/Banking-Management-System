#include <iostream>
#include <string>
#include <vector>
#include <iomanip> 

class BankAccount {
private:
    std::string accountNumber;
    std::string accountHolderName;
    double balance;

public:
    BankAccount(std::string accNum, std::string name, double initialBalance) {
        accountNumber = accNum;
        accountHolderName = name;
        balance = initialBalance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "Deposit successful. New balance: " << balance << std::endl;
        } else {
            std::cout << "Invalid deposit amount." << std::endl;
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            std::cout << "Withdrawal successful. New balance: " << balance << std::endl;
        } else if (amount <= 0) {
            std::cout << "Invalid withdrawal amount." << std::endl;
        } else {
            std::cout << "Insufficient balance." << std::endl;
        }
    }

    void displayAccountDetails() const {
        std::cout << std::setw(15) << "Account Number: " << accountNumber << std::endl;
        std::cout << std::setw(15) << "Account Holder: " << accountHolderName << std::endl;
        std::cout << std::setw(15) << "Balance: " << balance << std::endl;
    }

    std::string getAccountNumber() const {
        return accountNumber;
    }
};

void createAccount(std::vector<BankAccount>& accounts) {
    std::string accNum, name;
    double initialBalance;

    std::cout << "\nEnter Account Number: ";
    std::cin >> accNum;
    std::cin.ignore(); // Consume newline character
    std::cout << "Enter Account Holder Name: ";
    std::getline(std::cin, name);
    std::cout << "Enter Initial Balance: ";
    std::cin >> initialBalance;

    BankAccount newAccount(accNum, name, initialBalance);
    accounts.push_back(newAccount);
    std::cout << "\nAccount created successfully!" << std::endl;
}

BankAccount* findAccount(std::vector<BankAccount>& accounts, const std::string& accNum) {
    for (int i = 0; i < accounts.size(); ++i) {
        if (accounts[i].getAccountNumber() == accNum) {
            return &accounts[i];
        }
    }
    return nullptr; // Account not found
}

int main() {
    std::vector<BankAccount> bankAccounts;
    int choice;
    std::string accNum;
    double amount;
    BankAccount* currentAccount = nullptr;

    do {
        std::cout << "\n--- Bank Management System ---" << std::endl;
        std::cout << "1. Create New Account" << std::endl;
        std::cout << "2. Deposit Funds" << std::endl;
        std::cout << "3. Withdraw Funds" << std::endl;
        std::cout << "4. Display Account Details" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                createAccount(bankAccounts);
                break;
            case 2:
                std::cout << "\nEnter Account Number: ";
                std::cin >> accNum;
                currentAccount = findAccount(bankAccounts, accNum);
                if (currentAccount) {
                    std::cout << "Enter amount to deposit: ";
                    std::cin >> amount;
                    currentAccount->deposit(amount);
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            case 3:
                std::cout << "\nEnter Account Number: ";
                std::cin >> accNum;
                currentAccount = findAccount(bankAccounts, accNum);
                if (currentAccount) {
                    std::cout << "Enter amount to withdraw: ";
                    std::cin >> amount;
                    currentAccount->withdraw(amount);
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            case 4:
                std::cout << "\nEnter Account Number: ";
                std::cin >> accNum;
                currentAccount = findAccount(bankAccounts, accNum);
                if (currentAccount) {
                    currentAccount->displayAccountDetails();
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            case 5:
                std::cout << "Exiting Bank Management System. Thank You!" << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    } while (choice != 5);

    return 0;
}