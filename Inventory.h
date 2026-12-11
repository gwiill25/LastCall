#pragma once
#include <iostream>
#include <string>
#include "Item.h"
using namespace std;

class Player;

class Inventory {
private:
    static const int MAX_ITEMS = 6;
    Item items[MAX_ITEMS];
    int count;
public:
    Inventory();
    void addItem(const Item& item);
    void removeItem(const string& name);
    bool hasItem(const string& name) const;
    void showItems() const;
    void useItem(const string& name, Player& player);
    int getCount() const;
};
