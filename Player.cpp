#include "Player.h"
using namespace std;

Player::Player(const string& name) : Character(name), lives(MAX_LIVES) {
    for (int i = 0; i < 3; i++) clues[i] = false;
}
Player::~Player() {}
int Player::getLives() const { return lives; }
void Player::takeDamage(int amount) {
    if (amount <= 0) throw string("Урон должен быть положительным числом.");
    lives -= amount;
    if (lives < 0) lives = 0;
    cout << "Вы получили урон. Осталось жизней: " << lives << "/3.\n";
}
void Player::heal() {
    if (lives >= MAX_LIVES) throw string("Нельзя восстановить больше трёх жизней.");
    ++lives;
    cout << "Аптечка использована. Жизни: " << lives << "/3.\n";
}
bool Player::isAlive() const { return lives > 0; }
Inventory& Player::getInventory() { return inventory; }
void Player::addClue(int index) {
    if (index < 0 || index >= 3) throw string("Неверный номер улики.");
    if (clues[index]) throw string("Эта улика уже найдена.");
    clues[index] = true;
    cout << "Найдена улика №" << index + 1 << " из 3.\n";
}
bool Player::hasClue(int index) const {
    if (index < 0 || index >= 3) throw string("Неверный номер улики.");
    return clues[index];
}
int Player::getClueCount() const {
    int total = 0;
    for (int i = 0; i < 3; i++) if (clues[i]) ++total;
    return total;
}
void Player::interact(Player&) { cout << name << " готов продолжить расследование.\n"; }
