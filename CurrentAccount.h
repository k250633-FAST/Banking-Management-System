#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"
#include <string>

// Concrete class - Current Account
class CurrentAccount : public Account
{
private:
    double overdraftLimit;          // Maximum overdraft allowed
    double overdraftCharge;         // Charge per overdraft transaction

public:
    // Constructor
    CurrentAccount(int accID, int owner, const std::string& date,
                   double initialBalance, double ovLimit, double ovCharge);
    
    // Destructor
    ~CurrentAccount();
    
    // Override pure virtual methods
    bool deposit(double amount) override;
    bool withdraw(double amount) override;
    void applyMonthlyRules() override;
    
    // Getters for Current Account specific fields
    double getOverdraftLimit() const;
    double getOverdraftCharge() const;
    
    // Display account details
    void displayAccountDetails() const;
};

#endif
