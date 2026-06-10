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
void TestAdventure() { //код для перехода по локациям

   
     int chouse;

    while (true) { //цикл для нахождения героя на локации где он находится

        for (int i = 0; i < 6; i++) {

            cout << loc[i].id << "\t" << loc[i].name << "\n"; // выводит локации

        }


        cout << "\n[Выберите номер локации на которую хотите пойти]\n";
        cin >> chouse; // для ввода номера локации

     
        if (Mein.id + 1 == chouse || Mein.id - 1 == chouse) { // чтобы нельзя было перескочить больше чем на одну локацию

          
            Mein.id = chouse; // куда герой придет
            cout << "\n[Вы перешли на другую локацию]\n";
            cout << "Вы перешли на локацию:\t";
            cout << loc[chouse - 1].name << "\n";
            cout << loc[chouse - 1].desc << "\n";

            Fight();
        }
        else if (Mein.id == chouse) {
           
            cout << "Вы уже находитесь на этой локации, выберете другую:\n";
        }
        else {
           
            cout << "Вы не можете попасть на данную локацию пока не посетите предыдущую\n";
        }

       
       
        enum move {pike,drope,look,defoult};
        move action = defoult;

        switch (action) {
        case pike:
            {


            break;
            }
        case drope:
            {


            break;
            }
        case look:
            {



            break;
            }

        case defoult:
        {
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

