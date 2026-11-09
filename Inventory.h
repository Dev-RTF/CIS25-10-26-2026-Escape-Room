// TODO: An Inventory class keeps Items in an array it allocates with new[], starting with room for 2. 
// When it's full, it allocates an array twice as big, copies the items over, and releases the old one with delete[].
// The Inventory can add an item, remove an item by its id, and say whether it holds one. It releases its array in its destructor, and it's never copied: pass it by reference.
#pragma once

#include "Item.h"

class Inventory {
    private:
        Item** items; // C++ needs to know what the Items are before putting them into an array. Instead you want an array of pointers so you can defer telling what the items are like. Explanation at ~18:30 mark and 34:00 mark of video.

        int count; // the number of items
        int arraySize;
    public:
        Inventory(); // allocate space for 2 items initially
        ~Inventory(); // deallocate the items array

        bool addItem(Item* item);
        bool removeItem(char id);
        bool hasItem(char id); // returns true if an item is in the inventory

        std::string printInventory();
};