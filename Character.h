#pragma once
#include <iostream>
#include <string>
using namespace std;

class Player;

class Character {
protected:
    string name;
public:
    Character(const string& name);
    virtual ~Character();
    string getName() const;
    virtual void interact(Player& player) = 0;
};
