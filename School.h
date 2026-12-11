#pragma once
#include <iostream>
#include <string>
#include "Location.h"
using namespace std;

class School : public Location {
public:
    School();
    ~School();
    void enter(Game& game);
};
