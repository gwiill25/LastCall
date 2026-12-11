#pragma once
#include <iostream>
#include <string>
#include "Player.h"
#include "NPC.h"
#include "Monster.h"
using namespace std;

class Location;

class Game {
private:
    Player* player;
    Location* locations[3];
    NPC characters[4];
    Monster* monster;
    int currentLocation;
    bool unlocked[3];
    bool running;
    bool killerExposed;
    bool curseLifted;
    int ending;
    void initializeLocations();
    void showMenu() const;
    void showStatus() const;
    void checkGameOver();
public:
    Game(const string& playerName);
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    void start();
    void move(int index);
    int readChoice(int max);
    Player& getPlayer();
    NPC& getNPC(int index);
    Monster& getMonster();
    void unlockLocation(int index);
    bool isUnlocked(int index) const;
    void setKillerExposed(bool value);
    bool isKillerExposed() const;
    void setCurseLifted(bool value);
    bool isCurseLifted() const;
    void finish(int value);
    int getEnding() const;
    bool isRunning() const;
    void showEnding() const;
};
