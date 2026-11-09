// TODO: An Item class holds an id and a name, as std::strings. 
#pragma once

#include <iostream>

using namespace std;

class Item {
    private:
        char id;
        string name;
    public:
        Item(char id, string name); // you can set defaults: Item(char id = '*', string name = "empty space");
        char getId();
        string getName();
        void setId(char id);
        void setName(string name);

        static string getNameFromId(char id);
};