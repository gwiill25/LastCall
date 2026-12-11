#pragma once
#include <iostream>
#include <string>
#include "Character.h"
using namespace std;

class NPC : public Character {
private:
    int trust;
    bool alive;
public:
    NPC(const string& name);
    ~NPC();
    void changeTrust(int amount);
    int getTrust() const;
    void setAlive(bool value);
    bool isAlive() const;
    void interact(Player& player);
};
