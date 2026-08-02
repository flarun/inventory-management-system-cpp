#pragma once
#include <string>

class Item {
private:
    int id;
    std::string name;
    double price;
    int quantity;

public:
    // Constructors
    Item();
    Item(int itemId, std::string itemName, double itemPrice, int itemQty);

    // Getters (Accessors)
    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;

    // Setters (Mutators)
    void setQuantity(int newQty);
    void setPrice(double newPrice);

    // Display action
    void display() const;
};
