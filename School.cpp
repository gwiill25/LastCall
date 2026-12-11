#include "Image.h"
#include "School.h"
#include "Game.h"

using namespace std;

School::School() : Location(
    "Школа Рейвенвуда",
    "Осень 1987 года. Школа опустела после занятий. В коридорах мерцает свет, а из закрытого кабинета доносятся странные звуки.")
{
}

School::~School()
{
}

void School::enter(Game& game)
{
    Player& player = game.getPlayer();
    showDescription();
    // Событие 1. Встреча с Дэниелом.
    if (!isCompleted(0))
    {
        cout << "\nВы идёте по школьному коридору. Большинство учеников уже разошлись по домам.\n";
        showImage("images/daniil.JPG");
        cout << "Возле шкафчиков стоит Дэниел. Он выглядит обеспокоенным и держит старую фотографию.\n";
        cout << "На снимке несколько детей возле здания старого приюта. На обратной стороне стоит дата: 1967 год.\n";

        game.getNPC(0).interact(player);

        cout << "\n1. Поверить ему.\n";
        cout << "2. Обвинить его.\n";
        cout << "3. Спросить о его брате.\n";

        int choice = game.readChoice(3);
        if (choice == 1 || choice == 3)
            game.getNPC(0).changeTrust(1);
        else
            game.getNPC(0).changeTrust(-1);

        markCompleted(0);
    }

    // Событие 2. Встреча с Майклом.
    if (!isCompleted(1))
    {
        cout << "\nПродолжая осматривать школу, вы замечаете открытый кабинет.\n";
        showImage("images/bob.JPG");
        cout << "Внутри за партой сидит Майкл и изучает старые бумаги. Увидев вас, он закрывает тетрадь.\n";

        game.getNPC(2).interact(player);

        cout << "\n1. Принять помощь.\n";
        cout << "2. Отказаться.\n";
        cout << "3. Спросить о погибших.\n";

        int choice = game.readChoice(3);
        if (choice == 1)
            game.getNPC(2).changeTrust(1);
        else if (choice == 2)
            game.getNPC(2).changeTrust(-1);
        else
            cout << "\nМайкл утверждает, что почти не знал погибших.\n";

        markCompleted(1);
    }

    // Событие 3. Школьный архив и улика №1.
    if (!isCompleted(2))
    {
        cout << "\nВ конце коридора вы замечаете дверь школьного архива. Она заперта.\n";
        cout << "Через небольшое стекло видны шкафы со старыми газетами и документами.\n";
        cout << "Возможно, здесь найдётся информация о трагедии 1967 года.\n";
        cout << "\n1. Открыть ключом.\n";
        cout << "2. Пробраться через окно.\n";
        cout << "3. Пока не входить.\n";

        int choice = game.readChoice(3);
        if (choice == 1)
        {
            if (player.getInventory().hasItem("Ключ"))
            {
                player.getInventory().removeItem("Ключ");
                cout << "\nВы открываете архив ключом и бесшумно входите внутрь.\n";
            }
            else
            {
                cout << "\nКлюча нет. Вы можете попробовать пробраться через окно при следующем посещении.\n";
                return;
            }
        }
        else if (choice == 2)
        {
            cout << "\nВы разбиваете окно и пробираетесь внутрь, порезав руку.\n";
            player.takeDamage(1);
            if (!player.isAlive())
            {
                game.finish(6);
                return;
            }
        }
        else
        {
            return;
        }

        cout << "\nСреди старых газет вы находите статью о гибели детей в приюте в 1967 году.\n";
        try
        {
            player.getInventory().addItem(Item(
                "Газетная вырезка",
                "Статья о трагедии в приюте в 1967 году."));
        }
        catch (string error)
        {
            cout << error << "\n";
        }

        if (!player.hasClue(0))
            player.addClue(0);

        markCompleted(2);
    }

    // Событие 4. Полезные предметы.
    if (!isCompleted(3))
    {
        cout << "\nВ соседнем кабинете вы находите небольшой стол. На нём лежат фонарик и аптечка.\n";
        cout << "Возможно, эти вещи пригодятся во время дальнейшего расследования.\n";
        cout << "\n1. Взять фонарик.\n";
        cout << "2. Взять аптечку.\n";
        cout << "3. Взять оба предмета.\n";
        cout << "4. Уйти.\n";

        int choice = game.readChoice(4);
        if (choice == 1 || choice == 3)
        {
            try
            {
                player.getInventory().addItem(Item(
                    "Фонарик",
                    "Освещает тёмные помещения и отпугивает Звонаря."));
            }
            catch (string error)
            {
                cout << error << "\n";
            }
        }
        if (choice == 2 || choice == 3)
        {
            try
            {
                player.getInventory().addItem(Item(
                    "Аптечка",
                    "Восстанавливает одну жизнь."));
            }
            catch (string error)
            {
                cout << error << "\n";
            }
        }
        markCompleted(3);
    }

    // Событие 5. Первая встреча со Звонарём.
    if (!isCompleted(4))
    {
        cout << "\nВы направляетесь к выходу. Внезапно свет в коридоре начинает мигать.\n";
        cout << "Из темноты доносится металлический звон. В конце коридора появляется высокая фигура в белой маске.\n";
        showImage("images/boy.JPG");
        game.getMonster().interact(player);

        cout << "\n1. Осветить его фонариком.\n";
        cout << "2. Спрятаться.\n";
        cout << "3. Убежать.\n";
        cout << "4. Подойти к нему.\n";

        int choice = game.readChoice(4);
        if (choice == 1 && player.getInventory().hasItem("Фонарик"))
            cout << "Свет фонарика ослепляет Звонаря, и существо отступает.\n";
        else if (choice == 1)
        {
            cout << "Фонарика нет. Звонарь успевает ударить вас.\n";
            game.getMonster().attack(player);
        }
        else if (choice == 2)
            cout << "Вы прячетесь в кладовой. Через несколько секунд существо проходит мимо.\n";
        else if (choice == 3)
            game.getMonster().attack(player);
        else
            game.getMonster().attack(player, 3);

        markCompleted(4);
        if (!player.isAlive())
        {
            game.finish(6);
            return;
        }
    }

    // Событие 6. Эмили сообщает о находке в парке.
    if (!isCompleted(5))
    {
        showImage("images/devochka.JPG");
        cout << "\nПосле встречи со Звонарём вы пытаетесь прийти в себя. Из-за угла выбегает Эмили.\n";
        cout << "Она выглядит встревоженной и явно спешила вас найти.\n";
        game.getNPC(1).interact(player);

        cout << "\n1. Поблагодарить её.\n";
        cout << "2. Сразу отправиться дальше.\n";

        if (game.readChoice(2) == 1)
            game.getNPC(1).changeTrust(1);

        markCompleted(5);
    }

    game.unlockLocation(1);
    cout << "\nШкола исследована. Открыта локация: Заброшенный парк.\n";
}
