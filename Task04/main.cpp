#include <iostream>
#include <memory>
#include <vector>

class Account {
public:
    virtual double rate() const { return 3.5; }
    virtual ~Account() { std::cout << "Account destroyed\n"; }
};

class SeniorAccount : public Account {
    double* history;
public:
    SeniorAccount() : history(new double[100]{}) {}
    ~SeniorAccount() override {
        delete[] history;
        std::cout << "SeniorAccount destroyed\n";
    }
    double rate() const override { return 4.0; }
};

int main() {
    std::vector<std::unique_ptr<Account>> accounts;
    accounts.push_back(std::make_unique<Account>());
    accounts.push_back(std::make_unique<SeniorAccount>());

    for (const auto& account : accounts)
        std::cout << account->rate() << '\n';

    Account* base = accounts[1].get();
    Account slicedCopy = *base; // Demonstration only: slicing copies only Account portion.
    std::cout << "Sliced copy rate: " << slicedCopy.rate() << '\n';
}
