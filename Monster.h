#pragma once
#include <iostream>
#include <string>
#include "Character.h"
using namespace std;

class Monster : public Character {
public:
    Monster(const string& name);
    ~Monster();
    void attack(Player& player);
    void attack(Player& player, int damage);
    void interact(Player& player);
};
