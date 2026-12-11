#include "Inventory.h"
#include "Player.h"
using namespace std;

Inventory::Inventory() : count(0) {}

void Inventory::addItem(const Item& item) {
    if (item.getName() == "") throw string("Нельзя добавить пустой предмет.");
    if (hasItem(item.getName())) throw string("Этот предмет уже есть в инвентаре.");
    if (count >= MAX_ITEMS) throw string("Инвентарь заполнен (6 из 6).");
    items[count++] = item;
    cout << "Получен предмет: " << item.getName() << ".\n";
}

void Inventory::removeItem(const string& name) {
    int index = -1;
    for (int i = 0; i < count; i++) {
        if (items[i].getName() == name) { index = i; break; }
    }
    if (index == -1) throw string("Предмет не найден: ") + name;
    for (int i = index; i < count - 1; i++) items[i] = items[i + 1];
    items[--count] = Item();
}

bool Inventory::hasItem(const string& name) const {
    for (int i = 0; i < count; i++) if (items[i].getName() == name) return true;
    return false;
}

void Inventory::showItems() const {
    cout << "\n~~~~~~~~~~ ИНВЕНТАРЬ ~~~~~~~~~~" << endl;
    if (count == 0) cout << "Инвентарь пуст." << endl;
    for (int i = 0; i < count; i++)
        cout << i + 1 << ". " << items[i].getName() << " — " << items[i].getDescription() << endl;
    cout << "Занято мест: " << count << "/" << MAX_ITEMS << endl;
}

void Inventory::useItem(const string& name, Player& player) {
    if (!hasItem(name)) throw string("У вас нет предмета: ") + name;
    if (name == "Аптечка") {
        if (player.getLives() == Player::MAX_LIVES) throw string("Жизни уже полностью восстановлены.");
        player.heal();
        removeItem(name);
    } else if (name == "Фонарик") {
        cout << "Фонарик освещает тёмный коридор. Его можно использовать при встрече с Звонарём.\n";
    } else {
        cout << "Предмет важен для расследования и сейчас не используется отдельно.\n";
    }
}
int Inventory::getCount() const { return count; }
