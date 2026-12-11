#include "Item.h"
using namespace std;

Item::Item() : name(""), description("") {}
Item::Item(const string& name) : name(name), description("") {}
Item::Item(const string& name, const string& description)
    : name(name), description(description) {}
string Item::getName() const { return name; }
string Item::getDescription() const { return description; }
