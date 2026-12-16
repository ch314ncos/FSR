
#include "src.hpp"
#include <iostream>

using namespace std;

int main() {
    Knight knight(Gun, 3, Steel);
    Sorcerer sorcerer(Fire);
    Priest priest(30);
    Paladin paladin(Knife, 4, 20);
    Archon archon(Gun, 5, Ice, 25);

    BattleArena arena;

    cout << "CHARACTERS \n";

    arena.showCharacter(knight);
    arena.showCharacter(sorcerer);
    arena.showCharacter(priest);
    arena.showCharacter(paladin);
    arena.showCharacter(archon);

    cout << "\nBATTLE \n";

    // Виртуальный вызов attack()
    // через ссылку на Character
    arena.fight(knight, sorcerer);
    arena.fight(sorcerer, knight);
    arena.fight(paladin, knight);
    arena.fight(archon, paladin);

    // Priest лечит Knight
    arena.fight(priest, knight);

    cout << "\n AFTER BATTLE \n";

    arena.showCharacter(knight);
    arena.showCharacter(sorcerer);
    arena.showCharacter(priest);
    arena.showCharacter(paladin);
    arena.showCharacter(archon);

    cout << "\n STATIC_CAST \n";

    // Knight* -> Warrior*, восходящее
    Knight* k1 = &knight;
    Warrior* w1 = static_cast<Warrior*>(k1);

    cout << "Knight -> Warrior: ";
    cout << w1->physicalDamage() << endl;


    // Warrior* -> Knight*, нисходящее
    // допустимо, так как объект действительно Knight
    Knight* k2 = static_cast<Knight*>(w1);

    cout << "Warrior -> Knight: ";
    k2->getInfo();


    cout << "\n DYNAMIC_CAST \n";

    // Warrior* -> Knight*, нисходящее
    Warrior* w2 = &knight;

    Knight* k3 = dynamic_cast<Knight*>(w2);

    if (k3 != nullptr) {
        cout << "Warrior -> Knight successful\n";
        k3->getInfo();
    }

    cout << "\n ONLY DYNAMIC_CAST \n";

    // нисходящее преобр через вирт базу
    // Character* -> Knight*
    Character* c1 = &knight;

    Knight* k4 = dynamic_cast<Knight*>(c1);

    if (k4 != nullptr) {
        cout << "Character -> Knight successful\n";
        k4->getInfo();
    }

    // static_cast<Knight*>(c1);
    // ОШИБКА: Character - виртуальная база Knight

    // перекрестное преобразование
    // Warrior* -> Healer*
    // Объект Paladin реализует оба интерфейса
    Warrior* w3 = &paladin;

    Healer* h2 = dynamic_cast<Healer*>(w3);

    if (h2 != nullptr) {
        cout << "Warrior -> Healer successful\n";
        h2->heal(paladin);
    }

    // static_cast<Healer*>(w3);
    // ОШИБКА: нет прямой связи наследования

    // 10. Перекрестное преобразование
    // Mage* -> Warrior*
    // Объект Archon реализует оба интерфейса
    Mage* m3 = &archon;

    Warrior* w4 = dynamic_cast<Warrior*>(m3);

    if (w4 != nullptr) {
        cout << "Mage -> Warrior successful\n";
        cout << "Physical damage: "
             << w4->physicalDamage() << endl;
    }

    // static_cast<Warrior*>(m3);
    // ОШИБКА: нет прямой связи наследования

    // 11. Преобразование через виртуальную базу
    // Character* -> Archon*
    Character* c2 = &archon;

    Archon* a2 = dynamic_cast<Archon*>(c2);

    if (a2 != nullptr) {
        cout << "Character -> Archon successful\n";
        a2->getInfo();
    }

    // 12. Перекрестное преобразование
    // Character* -> Mage*
    Character* c3 = &sorcerer;

    Mage* m4 = dynamic_cast<Mage*>(c3);

    if (m4 != nullptr) {
        cout << "Character -> Mage successful\n";
        cout << "Magic damage: "
             << m4->magicDamage() << endl;
    }

    cout << "\n FAILED CAST \n";

    // 13. Неудачное преобразование
    // Warrior* указывает на Knight,
    // который не является Paladin
    Warrior* w5 = &knight;

    Paladin* p3 = dynamic_cast<Paladin*>(w5);

    if (p3 == nullptr) {
        cout << "Warrior -> Paladin failed\n";
    }

    // 14. Неудачное перекрестное преобразование
    // Knight не реализует интерфейс Mage
    Character* c4 = &knight;

    Mage* m5 = dynamic_cast<Mage*>(c4);

    if (m5 == nullptr) {
        cout << "Character -> Mage failed\n";
    }

    cout << "\n TRAINING \n";

    Warrior* warrior = &knight;

    warrior->train();
    warrior->train();
    warrior->train();

    arena.showCharacter(knight);

    return 0;
}
