#include <iomanip>
#include <iostream>
#include <string>

class Cart {
    std::string items[10];
    double prices[10]{};
    int n = 0;
    double discount = 0;
public:
    Cart& add(const std::string& item, double price) {
        if (n < 10 && price >= 0) {
            items[n] = item;
            prices[n] = price;
            ++n;
        }
        return *this;
    }
    Cart& setDiscount(double discount) {
        this->discount = discount;
        return *this;
    }
    double total() const {
        double t = 0;
        for (int i = 0; i < n; ++i) t += prices[i];
        return t * (100 - discount) / 100;
    }
    const std::string& item(int index) const { return items[index]; }
};

int main() {
    Cart c;
    c.add("Rice", 60).add("Dal", 120).setDiscount(10);
    Cart* p = &c;
    p->add("Oil", 180);
    std::cout << std::fixed << std::setprecision(2) << p->total() << '\n';

    Cart direct;
    direct.add("Milk", 40);
    Cart& reference = direct;
    reference.add("Bread", 30);
    Cart* dynamicCart = new Cart;
    dynamicCart->add("Eggs", 90);
    std::cout << "Direct/reference total: " << direct.total() << '\n';
    std::cout << "Dynamic total: " << dynamicCart->total() << '\n';
    delete dynamicCart;

    Cart first, second;
    first.add("A", 100);
    second.add("B", 250);
    Cart* carts[] = {&first, &second};
    Cart* highest = carts[0];
    for (Cart* current : carts)
        if (current->total() > highest->total()) highest = current;
    std::cout << "Highest total: " << highest->total() << '\n';
}
