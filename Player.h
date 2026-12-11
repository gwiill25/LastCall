#pragma once
#include <iostream>
#include <string>
#include "Character.h"
#include "Inventory.h"
using namespace std;

class Player : public Character {
private:
    int lives;
    Inventory inventory;
    bool clues[3];
public:
    static const int MAX_LIVES = 3;
    Player(const string& name);
    ~Player();
    int getLives() const;
    void takeDamage(int amount);
    void heal();
    bool isAlive() const;
    Inventory& getInventory();
    void addClue(int index);
    bool hasClue(int index) const;
    int getClueCount() const;
    void interact(Player& player);
};
