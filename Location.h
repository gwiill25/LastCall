#pragma once
#include <iostream>
#include <string>
using namespace std;

class Game;

class Location {
private:
    string name;
    string description;
protected:
    bool completed[6];
    void markCompleted(int index);
public:
    Location(const string& name, const string& description);
    virtual ~Location();
    string getName() const;
    void showDescription() const;
    bool isCompleted(int index) const;
    virtual void enter(Game& game) = 0;
};
