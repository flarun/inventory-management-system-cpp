#pragma once
#include <vector>
#include <string>
#include "Item.hpp"

class Inventory {
private:
	std::vector<Item> database;

public:
	// core features
	void addItem(const Item& newItem);
	void displayAllItems() const;

	// search and modify
	Item* findItemById(int itemId);
	bool updateStock(int itemId, int newQty);

	// file io operations
	// &: reference, gives the function a direct path instead of copying
	// const in front: function can only read the string
	// const trailing: function cannot modify the object
	bool saveToFile(const std::string& filename) const;
	bool loadFromFile(const std::string& filename);
};