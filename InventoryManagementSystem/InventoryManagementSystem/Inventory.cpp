#include "Inventory.hpp"
#include <iostream>

// file io
#include <fstream>

// core features
void Inventory::addItem(const Item& newItem) {
	// push_back inserts element at the end of a vector, manages memory reqs
	database.push_back(newItem);
	std::cout << "Item added succesfully!\n";
}

void Inventory::displayAllItems() const {
	// if database is empty
	if (database.empty()) {
		std::cout << "The inventory database is currently empty.\n";
		return;
	}

	// if database is not empty
	std::cout << "\nCURRENT INVENTORY\n";
	std::cout << "-----------------\n";
	// const for read only
	for (const auto& item : database) {
		item.display();
	}
	std::cout << "-----------------\n";
}

// search and modify
Item* Inventory::findItemById(int itemId) {
	for (auto& item : database) {
		if (item.getId() == itemId) {
			return &item;
		}
	}
	// if item is not in database return nullprt
	return nullptr;
}

bool Inventory::updateStock(int itemId, int newQty) {
	Item* itemPtr = findItemById(itemId);
	// the item requested is in the database
	if (itemPtr != nullptr) {
		itemPtr->setQuantity(newQty);
		return true;
	}
	// the item requested is not in the database
	return false;
}

// file io operations
// read only inventory database
bool Inventory::saveToFile(const std::string& filename) const {
	std::ofstream outFile(filename);
	// file error
	if (!outFile) {
		std::cerr << "Error: could not open file for writing data\n";
		return false;
	}
	// file is ok
	for (const auto& item : database) {
		outFile << item.getId() << "\t"
			<< item.getName() << "\t"
			<< item.getPrice() << "\t"
			<< item.getQuantity() << "\n";
	}
	outFile.close();
	return true;
}

// erases and sets the current inventory database
bool Inventory::loadFromFile(const std::string& filename) {
	std::ifstream inFile(filename);
	// problems with the file
	if (!inFile) {
		return false; // no need to close the stream because it did not claim or bound
	}
	// file is ok
	database.clear();
	int id;
	std::string name;
	double price;
	int qty;

	while (inFile >> id >> name >> price >> qty) {
		Item loadedItem(id, name, price, qty);
		database.push_back(loadedItem);
	}
	inFile.close();
	return true;


}