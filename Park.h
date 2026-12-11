#pragma once
#include <iostream>
#include <string>
#include "Location.h"
using namespace std;

class Park : public Location {
public:
    Park();
    ~Park();
    void enter(Game& game);
};
