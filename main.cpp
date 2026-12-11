#include <iostream>
#include <string>
#include <clocale>
#include "Game.h"
using namespace std;

int main() {
    setlocale(LC_ALL, ".UTF8");
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n          ПОСЛЕДНИЙ ЗВОНОК\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    string playerName;
    cout << "Введите имя главного героя: ";
    getline(cin, playerName);
    if (playerName == "") playerName = "Алекс";

    bool replay = true;
    while (replay) {
        try {
            Game game(playerName);
            game.start();
        } catch (string error) {
            cout << "Критическая ошибка: " << error << "\n";
        }
        cout << "\nНачать новую игру?\n1. Да.\n2. Нет.\n";
        int choice;
        while (true) {
            cout << "Ваш выбор: ";
            if (cin >> choice && (choice == 1 || choice == 2)) break;
            if (cin.eof()) return 0;
            cin.clear();
            char ch;
            while (cin.get(ch) && ch != '\n') {}
            cout << "Некорректный ввод. Введите 1 или 2.\n";
        }
        if (choice == 2) replay = false;
    }
    cout << "Спасибо за игру!\n";
    return 0;
}
