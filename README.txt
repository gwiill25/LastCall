ПОСЛЕДНИЙ ЗВОНОК — C++ консольный квест

Состав проекта:
- 23 исходных файла C++ (.h и .cpp)
- Арина: NPC.h, NPC.cpp, Monster.h, Monster.cpp — персонажи и диалоги.
- Алёна: Location.h/.cpp, School.h/.cpp, Park.h/.cpp, Orphanage.h/.cpp — локации и сюжет.
- Даниил: Game.h, Game.cpp, main.cpp — управление игрой.
- Анастасия: Character.h/.cpp, Player.h/.cpp.
- Ева: Item.h/.cpp, Inventory.h/.cpp.

Используемые стандартные заголовки: <iostream> и <string>.
Заголовочные файлы защищены через #pragma once.

Сборка через g++:
g++ -std=c++11 -Wall -Wextra -pedantic *.cpp -o LastCall

Запуск:
./LastCall

В Visual Studio:
1. Создайте пустой проект «Консольное приложение C++».
2. Добавьте в проект все .cpp и .h из этой папки через «Добавить существующий элемент».
3. Соберите проект сочетанием Ctrl+Shift+B.
4. Запустите без отладки сочетанием Ctrl+F5.
