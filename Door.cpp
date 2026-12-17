#include "Door.h"

#include "Room.h"
#include "Player.h"
#include "KeyLock.h"

Door::Door(Room* first, int fX, int fY, Room* second, int sX, int sY) {
    firstRoom = first;
    firstX = fX;
    firstY = fY;

    secondRoom = second;
    secondX = sX;
    secondY = sY;

    keyLock = nullptr;
}

int Door::getX(const Room* room) const {
    if (room == firstRoom) {
        return firstX;
    }
    if (room == secondRoom) {
        return secondX;
    }
    return 0;
}

int Door::getY(const Room* room) const {
    if (room == firstRoom) {
        return firstY;
    }
    if (room == secondRoom) {
        return secondY;
    }
    return 0;
}

Room* Door::goThrough(Player* player, Room* room, char direction) {
    int stepX = 0;
    int stepY = 0;
    int playerPositionX = player->getX();
    int playerPositionY = player->getY();

    if (room->getDoor() == nullptr) {
        cout << "Door doesn't exist\n";
        return room;
    }

    if (direction == 'w') {
        stepX = 0;
        stepY = -1;
    }
    else if (direction == 'a') {
        stepX = -1;
        stepY = 0;
    }
    else if (direction == 's') {
        stepX = 0;
        stepY = 1;
    }
    else if (direction == 'd') {
        stepX = 1;
        stepY = 0;
    }
    else {
        cout << "Direction not found\n";
        return room;
    }

    playerPositionX += stepX;
    playerPositionY += stepY;
    cout << "X: " << playerPositionX << ", Y: " << playerPositionY << endl;
    cout << room->getDoor()->getX(room) << room->getDoor()->getY(room) << endl;
    if (playerPositionX != room->getDoor()->getX(room) || playerPositionY != room->getDoor()->getY(room)) {
        return room;
    }

    if (keyLock == nullptr || keyLock->isUnlocked()) { // if there is no lock
        Room* thisRoom;
        Room* otherRoom;
    
        if (room == firstRoom) {
            // cout << "This is the first room\n";
            thisRoom = firstRoom;
            otherRoom = secondRoom;    
        } else if (room == secondRoom) {
            // cout << "This is the second room\n";
            thisRoom = secondRoom;
            otherRoom = firstRoom;
        }
        else { return room; }
        
        player->placeAt(otherRoom->getDoor()->getX(otherRoom) + stepX, otherRoom->getDoor()->getY(otherRoom) + stepY);
        return otherRoom;   
    }
    else if (player->hasItem(keyLock->getKeyId())) {
        bool keyWorks = keyLock->tryKey(keyLock->getKeyId());
        if (!keyWorks) {
            return room;
        }
    }
    cout << "Nothing\n";
    return room;
}

void Door::setLock(KeyLock* lock) {
    keyLock = lock;
}

KeyLock* Door::getLock() const {
    return keyLock;
}