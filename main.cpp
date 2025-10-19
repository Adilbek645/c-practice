#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Order {
private:
    string status;

public:
    Order() : status("Pending") {}

    void updateStatus(const string& newStatus) {
        static const vector<string> validStatuses = {"Pending", "Paid", "Shipped", "Delivered"};
        if (find(validStatuses.begin(), validStatuses.end(), newStatus) != validStatuses.end()) {
            status = newStatus;
        } else {
            cout << "Error: invalid order status.\n";
        }
    }

    void printStatus() const {
        cout << "Order status: " << status << endl;
    }
};

class Product {
public:
    string name;
    Product(const string& name) : name(name) {}
};

class Customer {
private:
    vector<Product*> favorites;

public:
    void addToFavorites(Product* product) {
        for (Product* p : favorites) {
            if (p == product) {
                cout << "Product \"" << product->name << "\" is already in favorites.\n";
                return;
            }
        }
        favorites.push_back(product);
        cout << "Product \"" << product->name << "\" added to favorites.\n";
    }

    void printFavorites() const {
        cout << "Favorite products:\n";
        if (favorites.empty()) {
            cout << "Favorites list is empty.\n";
        } else {
            for (const Product* p : favorites) {
                cout << "- " << p->name << endl;
            }
        }
    }
};

int main() {
    Order order;

    order.printStatus();
    order.updateStatus("Paid");

    order.printStatus();
    order.updateStatus("Invalid");


    Product p1("Peach");
    Product p2("Apple");

    Product p3("Chips");

    Customer customer;
    customer.addToFavorites(&p1);

    customer.addToFavorites(&p2);
    customer.addToFavorites(&p1);
    customer.printFavorites();

    return 0;
}

