#include <iostream>
#include "Player.h"
#include "Room.h"
#include "Item.h"

// for random walls
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    
    srand(time(0)); // different inside walls each time the game runs

    // When the program starts, it asks the user how big the map should be: a number of rows and a number of columns.
    int rows = 0;
    int columns = 0;
    while(rows < 3 || columns < 3) {
        cout << "How many rows? ";
        cin >> rows;
        cout << "How many columns? ";
        cin >> columns;
        if(rows < 3 || columns < 3) {
            cout << "The map needs at least 3 rows and 3 columns." << endl;
        }
    }
    
    
    
    Player player;
    Room room(columns, rows, &player);
    
    Item key('k', "key");
    room.placeItem(&key, 2, 2);

    Item potion('p', "potion");
    room.placeItem(&potion, 4, 4);
    
    // char** mapRows; // Pointer to an address that contains characters. "a 2D array". A pointer that holds an array, that array holds pointers too.
    // Player* player; // This is put on the heap, can be argued to be put on the stack.
    // Room* room;
    
    bool isRunning = true;
    while (isRunning) {
        // take user input
        // w moves up, a left, s down, and d right. 
        // draw
        room.draw();
        player.printInventory();

        char input;
        cout << "Please use the wasd keys to move or press q to quit: ";
        cin >> input;

        if (input == 'q') {
            isRunning = false;
        }
        else {
            player.move(input, &room); // Player takes the memory address of the Room
        }


    }

    return 0;
}