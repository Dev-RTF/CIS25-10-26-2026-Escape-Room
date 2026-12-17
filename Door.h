#pragma once

class Room;
class Player;
class KeyLock;

class Door {
    private:
        Room* firstRoom;
        Room* secondRoom;
        int firstX;
        int firstY;
        int secondX;
        int secondY;
        KeyLock* keyLock;
    public:
        Door(Room* first, int fX, int fY, Room* second, int sX, int sY);
        int getX(const Room* room) const;
        int getY(const Room* room) const;
        Room* goThrough(Player* player, Room* room, char direction);

        void setLock(KeyLock* lock);
        KeyLock* getLock() const;
};
