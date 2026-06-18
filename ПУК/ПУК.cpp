// ПУК
#include <iostream> //библиотеки
#include <Windows.h> //
#include <vector> //
#include <string> //

using namespace std; // именнованая область 

struct  item { // Структура - шаблон для предметов
    string name; //название
    string desc; //описание
    int damage; //урон
    int hp; //здоровье
    int id; // местонахождение
    bool key;

};

struct location { // шаблон названия для локаций
    string name;
    string desc;
    int id;
    vector <item> drope; // хранилище предметов на локации

};

struct hero { // шаблон для героя
    string name;
    string desc;
    int hp;
    int damage;
    int id;
    vector <item> invet; //инвентарь героя

};

struct enemy { //шаблон для врагов
    string name;
    string desc;
    int hp;
    int damage;
    int id;
};

item resources[8]; //табличка для ресурсов
location loc[6]; //табличка для локаций
hero Mein;
enemy bos[3]; //табличка для врагов

void Init() { // функция данных

    //РЕСУРСЫ
    resources[0] = { "Ламинария", "Дает + 2 здоровья" ,0, 2, };
    resources[1] = { "Водоросли", "Дает + 5 здоровья" ,0, 5, };
    resources[2] = { "Коралловая палка", "Временное орудие что бы наносить больше урона" ,10, 30, };
    resources[3] = { "Косточка мертвой рыбы", "Позволяет открыть закрытый сундук" ,0, 0, true };
    resources[4] = { "Ведерко с жидкостью для нахождения на суши", "Временно позволяет находится на суше" ,0, 0, };
    resources[5] = { "Сетка", "Ставится ловушка для врага" ,5, 1, };
    resources[6] = { "Ракушка", "Дает временную защиту герою" ,0, 50, };
    resources[7] = { "Жемчужина", "Метная валюта" ,0, 0, };

    // ЛОКАЦИИ
    loc[0] = { "Тронный зал","Место правления",1, };
    loc[0].drope.push_back(resources[0]); //Ламинария
    loc[0].drope.push_back(resources[7]); // Жемчужина

    loc[1] = { "Тюрьма","Заключенные предатели мира",2 };
    loc[1].drope.push_back(resources[1]); // Водоросли

    loc[2] = { "Улица","проход между водой и сушей",3, };
    loc[2].drope.push_back(resources[5]); //Сетка
    loc[2].drope.push_back(resources[4]); //Ведро с жидкостью

    loc[3] = { "Торговая площадка","Место для торговли",4 };
    loc[3].drope.push_back(resources[3]); //Косточка мертвой рыбы
    loc[3].drope.push_back(resources[2]); //Кораловая палка

    loc[4] = { "Пляж","Заброшенное место на суше",5 };
    loc[4].drope.push_back(resources[3]); //Косточка мертвой рыбы
    loc[4].drope.push_back(resources[7]); //Жемчужина

    loc[5] = { "Мрачная заправка","Место для восполнение жидкости для возможности дашать на суше",6 };
    loc[5].drope.push_back(resources[6]); //Ракушка

    //ОПИСАНИЕ ГЕРОЯ
    Mein.name = "Реим";
    Mein.desc = "Принц подводного царства полу человек полу рыба смерти";
    Mein.hp = 100;
    Mein.damage = 10;
    Mein.id = 1;

    //ОПИСАНИЕ БОСОВ
    bos[0] = { "Рыба смерти","слабые скелеты очень агрессивные", 30, 10, 3 };
    bos[1] = { "Сгусток водорослей","Собирается из тины и кучи водорослей", 50, 50, 5 };
    bos[2] = { "Кораловый бегун","Быстрый сложно поймать", 70, 80, 6 };



}



void ShowInventory() { //Функция для просмотра инвентаря

    cout << "\nИНВЕНТАРЬ\n";
    if (Mein.invet.empty()) {
        cout << "\nИнвентарь пуст\n";

    }
    else {
        for (int i = 0; i < Mein.invet.size(); i++) {
            cout << i + 1 << Mein.invet[i].name << Mein.invet[i].desc;
        }
    }
}

void ShowLocationItems(int LocIndex) { //Функция для просмотра предметов на локации
    cout << "\nПредметы на локации\n";
    if (loc[LocIndex].drope.empty()) {
        cout << "\nНа локации нет предметов\n";
    }
    else {
        for (int i = 0; i < loc[LocIndex].drope.size(); i++) {
            cout << i + 1 << loc[LocIndex].drope[i].name << loc[LocIndex].desc;
        }


    }
}

void PickUpItem(int locIndex) { // Функции для подбора предмета
    if (loc[locIndex].drope.empty()) {
        cout << "Нечего подобрать!\n";

        return;
    }

    ShowLocationItems(locIndex);

    int chouce;

    cout << "Выберите номер предмета для подбора (0 - отмена): ";
    cin >> chouce;

    if (chouce == 0) {
        cout << "Подбор отменен.\n";

        return;
    }

    if (chouce < 1 || chouce > loc[locIndex].drope.size()) {
        cout << "Неверный номер предмета\n";

        return;
    }

    // Добавляем предмет в инвентарь (=)
    Mein.invet.push_back(loc[locIndex].drope[chouce - 1]);
    cout << "Вы подобрали: " << loc[locIndex].drope[chouce - 1].name << "\n";

    //Удаляем предмет с локации
    loc[locIndex].drope.erase(loc[locIndex].drope.begin() + (chouce - 1));

    //Применяем эффекты предмета

    if (Mein.invet.back().hp > 0) {
        Mein.hp + -Mein.invet.back().hp;
        cout << "Здоровье увеличено на " << Mein.invet.back().hp << "! Текущее HP: " << Mein.hp << "\n";
    }

    if (Mein.invet.back().damage > 0) {
        Mein.damage + -Mein.invet.back().damage;
        cout << "Урон увеличен на " << Mein.invet.back().damage << "! Текущий урон: " << Mein.damage << "\n";
    }
}

//Функции для выбрасывания предмета
void DropItem(int locIndex) {
    if (Mein.invet.empty()) {
        cout << "Нечего выбрасывать!\n";

        return;
    }

    ShowInventory();

    int chouce;
    cout << "Выберите номер предмета для выбрасывания (0 - отмена): ";
    cin >> chouce; //вписать выбор

    if (chouce == 0) {
        cout << "Выбрасывание отменено.\n";

        return;
    }

    if (chouce < 1 || chouce > Mein.invet.size()) {
        cout << "Неверный номер предмета! ";

        return;
    }

    //Отменяем эффекты предмета
    if (Mein.invet[chouce - 1].hp > 0) {
        Mein.hp -= Mein.invet[chouce - 1].hp;
        cout << "Здоровье уменьшено на " << Mein.invet[chouce - 1].hp << "\n";

    }
    if (Mein.invet[chouce - 1].damage > 0) {
        Mein.damage -= Mein.invet[chouce - 1].damage;
        cout << "Урон уменьшен на " << Mein.invet[chouce - 1].damage << "\n";
    }

    //Добавляем предмет на локацию
    loc[locIndex].drope.push_back(Mein.invet[chouce - 1]);
    cout << "Вы выбросили: " << Mein.invet[chouce - 1].name << "\n";

    //Удаляем предмет из инвентаря
    Mein.invet.erase(Mein.invet.begin() + (chouce - 1));
}

void Fight() { // отдельный код для боя героя с врагами

    for (int i = 0; i < 3; i++) { //Цикл для проверки каждого из врагов есть ли он с тобой на локации

        if (Mein.id == bos[i].id) { //проверка сопадает ли айди героя с врагом на данной локации
            cout << "Ты встретил врага " << bos[i].name << "\n" << bos[i].desc << "\n";
            cout << "Начинается бой\n";

            while (true) { //цикл для начала боя

                cout << "Враг вас атакует!\n";
                Mein.hp -= bos[i].damage;
                cout << "Ваше здоровье " << Mein.hp;
                int d;
                cout << "Вы атакуете врага 1-Атака 2-отступить";
                cin >> d;
                if (d == 1) {
                    cout << "Враг получил урон!";
                    bos[i].hp -= Mein.damage;
                    cout << "Здороье врага " << bos[i].hp;
                }
                else {
                    cout << "Вы пропустили ход";
                }

                if (bos[i].hp <= 0 || Mein.hp <= 0) {
                    break; // закрывает цикл если здоровье одного равна нулю
                }
            }


        }


    }

}

enum Actions {
    pike = 1,
    drope = 2,
    look = 3,
    Move = 4,
    defoult = 5

};

void TestAdventure() { //код для перехода по локациям


    int choice;

    while (true) { //цикл для нахождения героя на локации где он находится

        cout << "\n========================================\n";
        cout << "Вы находитесь на локации: " << loc[Mein.id - 1].name << "\n";
        cout << loc[Mein.id - 1].desc << "\n";
        cout << "Ваше HP: " << Mein.hp << " | Урон: " << Mein.damage << "\n";
        cout << "========================================\n";

        // Меню действий
        cout << "\nДОСТУПНЫЕ ДЕЙСТВИЯ:\n";
        cout << "1. Подобрать предмет\n";
        cout << "2. Выбросить предмет\n";
        cout << "3. Осмотреться\n";
        cout << "4. Перейти на другую локацию\n";
        cout << "Выберите действие: ";

        cin >> choice;



        switch (choice) { //Действие героя
        case pike:
        {
            PickUpItem(Mein.id - 1); //Функция для подбора предмета

            break;
        }
        case drope:
        {
            DropItem(Mein.id - 1); //Функция для выбрасывания предмета

            break;
        }
        case look:
        {

            cout << "\n" << loc[Mein.id - 1].name << " - " << loc[Mein.id - 1].desc << "\n";

            ShowLocationItems(Mein.id - 1); //Функция для просмотра предмета на локации

            break;
        }

        case Move: { //Функция для перемещения по локации

            cout << "\nДоступные локации:\n";
            for (int i = 0; i < 6; i++) {
                cout << loc[i].id << ". " << loc[i].name;
                if (loc[i].id == Mein.id) {
                    cout << " [вы здесь]";
                }
                cout << "\n";
            }

            cout << "\nВыберите номер локации: ";
            int moveChouce;
            cin >> moveChouce;

            if (moveChouce == Mein.id + 1 || moveChouce == Mein.id - 1) {

                Mein.id = moveChouce;
                cout << "Вы перешли на локацию: " << loc[moveChouce - 1].name << "\n";
                Fight();
            }
            else if (moveChouce == Mein.id) {

                cout << "Вы уже находитесь на этой локации.\n";

            }
            else {
                cout << "Нельзя перейти так далеко!\n";
            }
            break;
        }

        case defoult: //Если ничего не выбрали
        {
            cout << "Неверный выбор!\n";
            break;
        }
        }
    }


}
int main()
{
    setlocale(LC_ALL, "");

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Init();
    TestAdventure();
    // Написать систему инвентаря с поднятием, выкидыванием и просмотром предметов или прокомментириовать оставшийся код и написать комментарии для дальнейшего создания инвентаря
}