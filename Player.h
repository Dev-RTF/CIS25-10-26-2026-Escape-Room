#pragma once // this replaces all that #ifndef PLAYER_H #define PLAYER_H #endif stuff
#include "Room.h"
#include "Inventory.h"

// A Player class holds the player's position. Its move member function takes a key and the room, and moves the player only if the space in that direction isn't a wall.

class Room;

// TODO: The Player owns an Inventory. After a move, it takes anything lying on its new space and adds it to the inventory.
class Player {
    private:
        int x;
        int y;
        Room* room;
        Inventory inventory;

        void getItem(Room* r, int x, int y); // private helper function

    public:
        Player(); 
        ~Player(); // A class that allocates memory should have a destructor to deallocate it all.    
        bool move(char direction, Room* room); // TODO: remove room from here
        // TODO: The Player owns an Inventory. After a move, it takes anything lying on its new space and adds it to the inventory.

        int getX();
        int getY();

        void printInventory();

        void placeAt(int x, int y);

        bool hasItem(char id);
        // TODO: a way to associate a room with a player

};