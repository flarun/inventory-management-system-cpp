#include "Item.hpp"
#include <iostream>

// must use :: (scope resolution operator)
// blueprint is Item

// default constructor: sets baseline safe values
Item::Item() {
	id = 0;
	name = "Unknown";
	price = 0.0;
	quantity = 0;
}

// overloaded constructor: input to variables
Item::Item(int itemId, std::string itemName, double itemPrice, int itemQty) {
	id = itemId;
	name = itemName;
	price = itemPrice;
	quantity = itemQty;
}

// getters (read only)
// id
int Item::getId() const { return id; }
// name
std::string Item::getName() const { return name; }
// price
double Item::getPrice() const { return price; }
// quantity
int Item::getQuantity() const { return quantity; }

// setters (don't need const because mutators)
// quantity
void Item::setQuantity(int newQty) { quantity = newQty; }
// price
void Item::setPrice(double newPrice) { price = newPrice; }

// display function
// arbitrary display style
void Item::display() const {
	std::cout << "ID: " << id
		<< " | Name : " << name
		<< " | Price: $" << price
		<< " | Quantity: " << quantity << std::endl;
}