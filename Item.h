#pragma once
#include <iostream>
#include <string>
using namespace std;

class Item {
private:
    string name;
    string description;
public:
    Item();
    Item(const string& name);
    Item(const string& name, const string& description);
    string getName() const;
    string getDescription() const;
};
