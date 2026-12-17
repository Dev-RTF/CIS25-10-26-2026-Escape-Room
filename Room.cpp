#include "Room.h"
#include "Player.h"
#include "Item.h"
#include "Door.h"

#include <iostream>

// for randomness
#include <cstdlib>

using namespace std;

Room::Room(int x, int y, Player* player) {
    
    this->door = nullptr;
    this->player = player;
    this->height = y;
    this->width = x; // Whether there is a this-> or not doesn't really matter. It works either way. Using this-> is clearer, showing that it refers to a class instance variable.
    this->map = new char*[y];
    for (int outerCounter = 0; outerCounter < y; outerCounter++) {
        this->map[outerCounter] = new char[x];
        
        for (int innerCounter = 0; innerCounter < x; innerCounter++) {
            if (outerCounter == 0 || outerCounter == (y - 1) || innerCounter == 0 || innerCounter == (x - 1)) {
                this->map[outerCounter][innerCounter] = '#';    
            }
            // 1/8 will be a wall
            else if(rand() % 8 == 0 && outerCounter > 1 && outerCounter < (y - 2) && innerCounter > 1 && innerCounter < (x - 2)) {
                // about one inside space in eight is a wall, but never right next to the outer wall,
                // so the player can always walk around the edge (and starts on an open space)
                this->map[outerCounter][innerCounter] = '#';
            }
            else {
                this->map[outerCounter][innerCounter] = ' ';
            }
        }
    }
}

Room::~Room() {
    // release each row, then the array of rows
    for(int outerCounter = 0; outerCounter < height; outerCounter++) {
        delete[] this->map[outerCounter];
    }
    delete[] this->map;
}

bool Room::canMove(int x, int y) {
    if (map[y][x] == '#' || map[y][x] == '+') {
        return false;
    }
    
    return true;
}

void Room::draw() {
    for (int outerCounter = 0; outerCounter < height; outerCounter++) {
        for (int innerCounter = 0; innerCounter < width; innerCounter++) {
            if (this->player->getX() == innerCounter && this->player->getY() == outerCounter) {// check if player is on this spot 
                cout << '@';
            }
            else {
                cout << this->map[outerCounter][innerCounter];
            }
        }
        cout << endl;
    }
}

void Room::placeItem(Item* item, int x, int y) {
    this->map[y][x] = item->getId();
}

Item Room::takeItem(int x, int y) {
    Item newItem = Item(this->map[y][x], Item::getNameFromId(this->map[y][x])); // Item newItem(this->map[y][x], Item::getNameFromId(this->map[y][x])); // in class repo
    this->map[y][x] = ' ';
    return newItem;
}

char Room::tileAt(int x, int y) {
    return this->map[y][x];
}

void Room::setDoor(Door* door) {
    this->door = door;
    this->map[door->getY(this)][door->getX(this)] = '+';
}

Door* Room::getDoor() const {
    if (door != nullptr) {
        return door;
    }
    return nullptr;
}