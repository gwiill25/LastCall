#include "Character.h"
using namespace std;

Character::Character(const string& name) : name(name) {}
Character::~Character() {}
string Character::getName() const { return name; }
