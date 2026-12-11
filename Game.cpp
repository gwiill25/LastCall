#include "Image.h"
#include "Game.h"
#include "Location.h"
#include "School.h"
#include "Park.h"
#include "Orphanage.h"
using namespace std;

Game::Game(const string& playerName)
    : player(new Player(playerName)), locations{NULL, NULL, NULL},
      characters{NPC("Дэниел"), NPC("Эмили"), NPC("Майкл"), NPC("Кэтрин")},
      monster(new Monster("Звонарь")), currentLocation(0), running(true),
      killerExposed(false), curseLifted(false), ending(0) {
    for (int i = 0; i < 3; i++) unlocked[i] = false;
    unlocked[0] = true;
    initializeLocations();
    player->getInventory().addItem(Item("Ключ", "Старый ключ от школьного архива."));
}

Game::~Game() {
    delete player;
    delete monster;
    for (int i = 0; i < 3; i++) delete locations[i];
}

void Game::initializeLocations() {
    locations[0] = new School();
    locations[1] = new Park();
    locations[2] = new Orphanage();
}

int Game::readChoice(int max) {
    int choice;
    while (running) {
        cout << "Ваш выбор: ";
        if (cin >> choice) {
            if (choice >= 1 && choice <= max) return choice;
            cout << "Введите число от 1 до " << max << ".\n";
        } else {
            cin.clear();
            char ch;
            while (cin.get(ch) && ch != '\n') {}
            if (!cin) { running = false; return 0; }
            cout << "Некорректный ввод. Пожалуйста, введите число.\n";
        }
    }
    return 0;
}

void Game::showMenu() const {
    cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\nПОСЛЕДНИЙ ЗВОНОК\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "Локация: " << locations[currentLocation]->getName() << "\n";
    cout << "Жизни: " << player->getLives() << "/3\n";
    cout << "1. Исследовать локацию.\n2. Открыть инвентарь.\n3. Использовать аптечку.\n4. Переместиться.\n5. Состояние расследования.\n6. Выйти из игры.\n";
}

void Game::start() {
    cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n          ПОСЛЕДНИЙ ЗВОНОК\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "Добро пожаловать в Рейвенвуд, " << player->getName() << ".\nОсень 1987 года. В городе происходят загадочные события.\n";
    showImage("images/crime_scene.JPG");
    cout << "\nВ последнее время в Рейвенвуде происходят страшные события.\n";
    cout << "В школе были найдены тела двух учеников — Сары и Томаса.\n";
    cout << "Обстоятельства их гибели остаются загадкой.\n";

    showImage("images/photo.JPG");
    cout << "\nРядом с Сарой обнаружили старую фотографию класса.\n";
    cout << "На ней одно из лиц было перечёркнуто красным маркером.\n";

    cout << "\nНикто не знает, кто оставил фотографию и что она означает.\n";
    cout << "Город охвачен страхом, а полиция пока не может найти виновного.\n";
    cout << "\nВы получаете письмо: \"Когда прозвенит последний звонок, наступит твоя очередь\".\n";
    while (running) {
        checkGameOver();
        if (!running) break;
        showMenu();
        int choice = readChoice(6);
        if (!running) break;
        try {
            switch (choice) {
            case 1: locations[currentLocation]->enter(*this); break;
            case 2: player->getInventory().showItems(); break;
            case 3: player->getInventory().useItem("Аптечка", *player); break;
            case 4: {
                cout << "Доступные локации:\n";
                for (int i = 0; i < 3; i++)
                    if (unlocked[i]) cout << i + 1 << ". " << locations[i]->getName() << (i == currentLocation ? " (текущая)" : "") << "\n";
                cout << "4. Отмена.\n";
                int c = readChoice(4);
                if (c >= 1 && c <= 3) move(c - 1);
                break;
            }
            case 5: showStatus(); break;
            case 6: cout << "Вы покидаете расследование.\n"; running = false; break;
            }
        } catch (string error) { cout << "Ошибка: " << error << "\n"; }
    }
    if (ending != 0) showEnding();
}

void Game::move(int index) {
    if (index < 0 || index >= 3) throw string("Неверный номер локации.");
    if (!unlocked[index]) throw string("Эта локация ещё закрыта.");
    currentLocation = index;
    cout << "Вы переместились: " << locations[index]->getName() << ".\n";
}
Player& Game::getPlayer() { return *player; }
NPC& Game::getNPC(int index) {
    if (index < 0 || index >= 4) throw string("Неверный номер персонажа.");
    return characters[index];
}
Monster& Game::getMonster() { return *monster; }
void Game::unlockLocation(int index) {
    if (index < 0 || index >= 3) throw string("Неверный номер локации.");
    unlocked[index] = true;
}
bool Game::isUnlocked(int index) const { return index >= 0 && index < 3 && unlocked[index]; }
void Game::setKillerExposed(bool value) { killerExposed = value; }
bool Game::isKillerExposed() const { return killerExposed; }
void Game::setCurseLifted(bool value) { curseLifted = value; }
bool Game::isCurseLifted() const { return curseLifted; }
void Game::finish(int value) {
    if (value < 1 || value > 6) throw string("Неверный номер концовки.");
    ending = value;
    running = false;
}
int Game::getEnding() const { return ending; }
bool Game::isRunning() const { return running; }
void Game::checkGameOver() { if (!player->isAlive()) finish(6); }

void Game::showStatus() const {
    cout << "\n~~~~~~~~~~ РАССЛЕДОВАНИЕ ~~~~~~~~~~\n";
    cout << "Игрок: " << player->getName() << "\nЖизни: " << player->getLives() << "/3\nУлики: " << player->getClueCount() << "/3\n";
    cout << "Доверие персонажей:\n";
    for (int i = 0; i < 4; i++)
        cout << characters[i].getName() << ": " << (characters[i].isAlive() ? characters[i].getTrust() : -999) << (characters[i].isAlive() ? "" : " (погиб)") << "\n";
    cout << "Открытые локации:\n";
    for (int i = 0; i < 3; i++) cout << locations[i]->getName() << ": " << (unlocked[i] ? "открыта" : "закрыта") << "\n";
}

void Game::showEnding() const {
    cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n                 ЭПИЛОГ\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    switch (ending) {
    case 1:
        cout << "КОНЦОВКА: ПОСЛЕДНИЙ РАССВЕТ\nМайкл разоблачён, три улики собраны, проклятие снято. Рейвенвуд получает шанс на новую жизнь.\n";
        if (!characters[1].isAlive()) cout << "Но Эмили не удалось спасти, и победа оказалась горькой.\n";
        break;
    case 2: cout << "КОНЦОВКА: ЦЕНА ЛЮБВИ\nДэниел пожертвовал собой, чтобы спасти вас. Вы выжили, но цена оказалась слишком высокой.\n"; break;
    case 3: cout << "КОНЦОВКА: ЛОЖНЫЙ ВИНОВНИК\nПроклятие снято, но Майкл не разоблачён. Правда осталась скрыта.\n"; break;
    case 4: cout << "КОНЦОВКА: НОВЫЙ ЗВОНАРЬ\nВы приняли предложение существа. Теперь проклятие живёт внутри вас.\n"; break;
    case 5: cout << "КОНЦОВКА: ОДИН СРЕДИ МЁРТВЫХ\nВы сбежали, оставив друзей в приюте. Рейвенвуд запомнит эту ночь.\n"; break;
    case 6: cout << "КОНЦОВКА: ПОСЛЕДНИЙ ЗВОНОК\nВаши жизни закончились. Звонарь забрал ещё одну жертву.\n"; break;
    }
    cout << "Спасибо за прохождение игры!\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
}
