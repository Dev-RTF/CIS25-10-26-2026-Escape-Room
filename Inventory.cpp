#include "Inventory.h"
#include "Item.h"
#include <iostream>

Inventory::Inventory() {
    this->arraySize = 2;
    this->items = new Item*[this->arraySize];
    this->count = 0;
}


bool Inventory::addItem(Item* item) {
    // check if the array is big enough
    if (this->count >= this->arraySize) {
        // 1. Create new array that is bigger.
        Item** bigger = new Item*[this->arraySize * 2];
        // 2. Copy over the existing array.
        for (int i = 0; i < this->arraySize; i++) {
            bigger[i] = this->items[i];
        }
        // 3. Delete the old array. Replace it with the new array
        delete[] items;
        this->items = bigger;
        //4. set the new capacity
        this->arraySize *= 2;
    }
    
    // actually add the item
    this->items[this->count] = item;
    this->count += 1;
    return true;
}

bool Inventory::removeItem(char id) {
    bool deleted = false;
    // search for item with the id
    for (int i = 0; i < count; i++) {
        if (this->items[i]->getId() == id) {
            delete this->items[i];
            this->items[i] = nullptr;
            deleted = true;
            
        }
        if (deleted == true) {
            this->items[i - 1] = this->items[i]; // move everything after the deleted one to the left by 1
            this->items[i] = nullptr;
        }
    }
    
    if (deleted == true) {
        this->count -= 1;
    }
    return true;
}

bool Inventory::hasItem(char id) {
    for (int i = 0; i < count; i++) {
        if (this->items[i]->getId() == id) {
            return true;        
        }
        return false;
    }
    return false; // get rid of the warning
}

Inventory::~Inventory() {
    for (int i = 0; i < count; i++) {
        delete this->items[i]; // If there were no brackets, only the first item would be deleted.
    }
    this->items = nullptr;
}

void Inventory::printInventory() {
    std::cout << std::endl << "Player's inventory: ";
    for (int i = 0; i < count; i++) {
        std::cout << this->items[i]->getName();
        if (i != (count - 1)) {
            std::cout << ", ";
        }
    }
    std::cout << "\n\n";
}