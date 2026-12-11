#include "Image.h"
#include "Orphanage.h"
#include "Game.h"

using namespace std;

Orphanage::Orphanage() : Location(
    "Заброшенный приют",
    "В 1967 году здесь погибли дети. Документы исчезли, но в коридорах до сих пор слышится детский смех.")
{
}

Orphanage::~Orphanage()
{
}

void Orphanage::enter(Game& game)
{
    Player& player = game.getPlayer();
    showDescription();
    showImage("images/orphanage.JPG");

    if (!isCompleted(0))
    {
        cout << "\nВы подходите к старому зданию приюта. Стены покрыты трещинами, окна разбиты.\n";
        cout << "На входной двери висит ржавая табличка: \"Детский приют\".\n";
        cout << "Изнутри доносится звук, похожий на детский смех.\n";
        cout << "\n1. Войти через главный вход.\n";
        cout << "2. Найти обходной путь.\n";
        cout << "3. Вернуться позже.\n";

        int choice = game.readChoice(3);
        if (choice == 3)
            return;

        if (choice == 1)
        {
            cout << "\nВы открываете скрипучую дверь. В коридоре гаснет свет, и раздаётся металлический звон.\n";
            showImage("images/boy.JPG");
            game.getMonster().interact(player);
            cout << "Звонарь бросается на вас.\n";
            game.getMonster().attack(player);
        }
        else
        {
            cout << "\nВы обходите здание и находите узкий проход сбоку. Вам удаётся попасть внутрь безопасно.\n";
        }

        if (!player.isAlive())
        {
            game.finish(6);
            return;
        }
        markCompleted(0);
    }

    if (!isCompleted(1))
    {
        cout << "\nВы проходите по длинному коридору. Под ногами хрустят осколки старого стекла.\n";
        cout << "В конце коридора находится полуоткрытая дверь с табличкой \"Кабинет директора\".\n";
        cout << "Внутри всё покрыто пылью. На столе лежат старые документы и фотографии.\n";
        cout << "\n1. Изучить документы.\n";
        cout << "2. Попросить Кэтрин помочь.\n";
        cout << "3. Отложить исследование.\n";

        int choice = game.readChoice(3);
        if (choice == 1 || (choice == 2 && game.getNPC(3).getTrust() > 0))
        {
            cout << "\nСреди документов вы находите письмо Майкла, раскрывающее связь его семьи с трагедией.\n";
            try
            {
                player.getInventory().addItem(Item(
                    "Письмо Майкла",
                    "Письмо раскрывает связь семьи Майкла с трагедией."));
            }
            catch (string error)
            {
                cout << error << "\n";
            }
            if (!player.hasClue(2))
                player.addClue(2);
            markCompleted(1);
        }
        else if (choice == 2)
        {
            cout << "Кэтрин пока не доверяет вам достаточно. Вы сможете попросить её снова позже.\n";
            return;
        }
        else
        {
            cout << "Вы решаете отложить исследование кабинета. К нему можно вернуться позже.\n";
            return;
        }
    }

    if (!isCompleted(2))
    {
        cout << "\nВы собираете найденные доказательства. Найдено улик: "
             << player.getClueCount() << "/3.\n";
        cout << "Друзья собираются рядом и ждут, когда вы расскажете, что удалось выяснить.\n";
        cout << "\n1. Обвинить Майкла.\n";
        cout << "2. Обвинить Дэниела.\n";
        cout << "3. Поверить Майклу.\n";
        cout << "4. Не обвинять никого.\n";

        int choice = game.readChoice(4);
        if (choice == 1 && player.getClueCount() == 3)
        {
            cout << "\nВы предъявляете Майклу все три улики. Он больше не может отрицать правду.\n";
            game.setKillerExposed(true);
            markCompleted(2);
        }
        else if (choice == 1)
        {
            cout << "\nДоказательств недостаточно. Вы не можете подтвердить обвинение.\n";
            game.setKillerExposed(false);
            cout << "Соберите недостающие улики и вернитесь к этому разговору.\n";
            return;
        }
        else if (choice == 2)
        {
            cout << "\nВы обвиняете Дэниела, но доказательства указывают на другое.\n";
            game.setKillerExposed(false);
            markCompleted(2);
        }
        else if (choice == 3)
        {
            cout << "\nВы решаете поверить Майклу. Он благодарит вас, но его поведение кажется странным.\n";
            game.setKillerExposed(false);
            markCompleted(2);
        }
        else
        {
            cout << "\nВы пока не готовы назвать виновного.\n";
            game.setKillerExposed(false);
            markCompleted(2);
        }
    }

    if (!isCompleted(3))
    {
        cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "       ПОСЛЕДНЕЕ ПРОТИВОСТОЯНИЕ\n";
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "Вы собираетесь покинуть приют, но за спиной раздаётся знакомый звон.\n";
        cout << "Друзья оборачиваются к тёмному коридору. Из темноты появляется Звонарь.\n";
        game.getMonster().interact(player);

        bool finished = false;
        while (!finished && player.isAlive() && game.isRunning())
        {
            cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "             ПОСЛЕДНИЙ ЗВОНОК\n";
            cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
            cout << "1. Использовать колокольчик и снять проклятие.\n";
            cout << "2. Попросить Кэтрин провести ритуал.\n";
            cout << "3. Принять защиту Дэниела.\n";
            cout << "4. Принять предложение Звонаря.\n";
            cout << "5. Убежать, оставив друзей.\n";
            cout << "6. Напасть на Звонаря.\n";

            int choice = game.readChoice(6);
            if (!game.isRunning())
                return;

            if (choice == 1)
            {
                if (player.getInventory().hasItem("Колокольчик") &&
                    player.getClueCount() == 3 &&
                    game.getNPC(3).getTrust() >= 2)
                {
                    cout << "\nВы достаёте старый колокольчик. Его звук разносится по всему зданию.\n";
                    cout << "Звонарь отступает, а тьма постепенно исчезает. Проклятие снято!\n";
                    game.setCurseLifted(true);
                    game.finish(game.isKillerExposed() ? 1 : 3);
                    finished = true;
                }
                else
                {
                    cout << "\nДля ритуала нужны колокольчик, три улики и доверие Кэтрин не ниже 2.\n";
                    cout << "Звонарь атакует! Вы теряете одну жизнь и можете попробовать снова.\n";
                    game.getMonster().attack(player);
                }
            }
            else if (choice == 2)
            {
                if (player.getClueCount() == 3 && game.getNPC(3).getTrust() >= 2)
                {
                    cout << "\nКэтрин выходит вперёд и начинает ритуал.\n";
                    cout << "Кэтрин: \"Я надеялась, что этот день никогда не наступит. Пора положить этому конец.\"\n";
                    cout << "Проклятие снято!\n";
                    game.setCurseLifted(true);
                    game.finish(game.isKillerExposed() ? 1 : 3);
                    finished = true;
                }
                else
                {
                    cout << "\nКэтрин не может провести ритуал без трёх улик и доверия не ниже 2.\n";
                    cout << "Звонарь атакует! Вы теряете одну жизнь и можете попробовать снова.\n";
                    game.getMonster().attack(player);
                }
            }
            else if (choice == 3)
            {
                if (game.getNPC(0).getTrust() >= 3 && game.getNPC(0).isAlive())
                {
                    game.getNPC(0).interact(player);
                    cout << "\nДэниел делает шаг вперёд.\n";
                    cout << "Дэниел: \"Я обещал, что не брошу тебя. Теперь моя очередь сдержать обещание.\"\n";
                    cout << "Дэниел жертвует собой, чтобы спасти вас.\n";
                    game.getNPC(0).setAlive(false);
                    game.finish(2);
                    finished = true;
                }
                else
                {
                    cout << "\nДэниел не готов пожертвовать собой: между вами недостаточно доверия.\n";
                    cout << "Звонарь атакует! Вы теряете одну жизнь и можете попробовать снова.\n";
                    game.getMonster().attack(player);
                }
            }
            else if (choice == 4)
            {
                cout << "\nЗвонарь протягивает вам руку.\n";
                cout << "Звонарь: \"Ты можешь прекратить страдания. Просто прими моё предложение.\"\n";
                cout << "Вы принимаете предложение. Проклятие переходит к вам.\n";
                game.finish(4);
                finished = true;
            }
            else if (choice == 5)
            {
                cout << "\nВы смотрите на друзей, но страх оказывается сильнее. Вы убегаете, оставляя их в приюте.\n";
                game.finish(5);
                finished = true;
            }
            else
            {
                cout << "\nВы бросаетесь на Звонаря, но он оказывается сильнее.\n";
                game.getMonster().attack(player, 3);
                game.finish(6);
                finished = true;
            }

            if (!player.isAlive() && !finished)
            {
                game.finish(6);
                finished = true;
            }
        }

        if (finished)
            markCompleted(3);
    }
}
