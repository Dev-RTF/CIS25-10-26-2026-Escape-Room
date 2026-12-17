#include "Player.h"
#include "Room.h"
#include "Item.h"
#include "Inventory.h"

Player::Player() {
    this->x = 3;
    this->y = 3;
}

Player::~Player() {
    // Player doesn't allocate any memory, so keep this empty.
}

// Return true if player moved, false if not.
bool Player::move(char direction, Room* room) {


    // Take in a direction, check which direction it is, check if player can move there in the room, 
    // then if they can, change the player's x and y.

    // Great candidate for refractoring
    if (direction == 'w') {
        // Check if there's anything blocking us at the position we'd move to
        if (room->canMove(this->x, this->y - 1)) {
            this->y -= 1;

            // handles getting item into inventory once item is "stepped on"
            if (room->tileAt(this->x, this->y) != ' ') { //&& room->tileAt(this->x, this->y) != '+'
                this->getItem(room, this->x, this->y);
            }

            return true;
        }
    }
    else if (direction == 'a') {
        if (room->canMove(this->x - 1, this->y)) {
            this->x -= 1;
            
            if (room->tileAt(this->x, this->y) != ' ') { //&& room->tileAt(this->x, this->y) != '+'
                this->getItem(room, this->x, this->y);
            }

            return true;
        }
    }
    else if (direction == 's') {
        if (room->canMove(this->x, this->y + 1)) {
            this->y += 1;
            
            if (room->tileAt(this->x, this->y) != ' ') { //&& room->tileAt(this->x, this->y) != '+'
                this->getItem(room, this->x, this->y);
            }
            
            return true;
        }
    }
    else if (direction == 'd') {
        if (room->canMove(this->x + 1, this->y)) {
            this->x += 1;
            
            if (room->tileAt(this->x, this->y) != ' ') { //&& room->tileAt(this->x, this->y) != '+'
                this->getItem(room, this->x, this->y);
            }

            return true;
        }
    }

    return false;
}

void Player::getItem(Room* r, int x, int y) {
    Item itemFromMap = r->takeItem(x, y);
    Item* item = new Item(itemFromMap.getId(), itemFromMap.getName()); // outlives this function
    this->inventory.addItem(item);
}

int Player::getX() { return this->x; }
int Player::getY() { return this->y; }

void Player::printInventory() {
    return inventory.printInventory();
}

void Player::placeAt(int x, int y) {
    this->x = x;
    this->y = y;
}

bool Player::hasItem(char id) {
    return inventory.hasItem(id);
}