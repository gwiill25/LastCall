#pragma once
#include <iostream>
#include <string>
#include "Location.h"
using namespace std;

class Orphanage : public Location {
public:
    Orphanage();
    ~Orphanage();
    void enter(Game& game);
};
