#include "src_pattern.hpp"
#include <iostream>

int main() {
    CharacterRegistry registry;
    BattleArena arena;

    // регаем прототиипы
    registry.registerPrototype("elite_knight",  new Knight(Knife, 3, Netherite));
    registry.registerPrototype("fire_mage", new Sorcerer(Fire));
    registry.registerPrototype("high_priest", new Priest(25));
    registry.registerPrototype("royal_paladin", new Paladin(Gun, 4, 20));
    registry.registerPrototype("boss_archon", new Archon(Gun, 5, Fire, 30));

    // клонируем
    Character* knight = registry.createClone("elite_knight");
    Character* mage = registry.createClone("fire_mage");
    Character* priest = registry.createClone("high_priest");
    Character* paladin = registry.createClone("royal_paladin");
    Character* archon = registry.createClone("boss_archon");

    // смотрим начальное состояние
    std::cout << "Prototypes" << std::endl;
    arena.showCharacter(*knight);
    arena.showCharacter(*mage);
    arena.showCharacter(*priest);
    arena.showCharacter(*paladin);
    arena.showCharacter(*archon);

    // настраиваем копии через сеттеры
    if (Knight* kn = dynamic_cast<Knight*>(knight)) {
        kn->setWeapon(Gun);
        kn->setStrength(1);
        kn->setArmor(Leather);
    }

    if (Sorcerer* s = dynamic_cast<Sorcerer*>(mage)) {
        s->setMana(60);
        s->setPower(Ice);
    }

    if (Priest* p = dynamic_cast<Priest*>(priest)) {
        p->setHealingCount(40);
    }

    if (Paladin* pal = dynamic_cast<Paladin*>(paladin)) {
        pal->setWeapon(Knife);
        pal->setStrength(2);
        pal->setHealingCount(35);
    }

    if (Archon* a = dynamic_cast<Archon*>(archon)) {
        a->setWeapon(Knife);
        a->setStrength(2);
        a->setMana(80);
        a->setPower(Ice);
        a->setHealingCount(15);
    }

    std::cout << "\nModified clones" << std::endl;
    arena.showCharacter(*knight);
    arena.showCharacter(*mage);
    arena.showCharacter(*priest);
    arena.showCharacter(*paladin);
    arena.showCharacter(*archon);

    // проверяем что прототип не изменился
    Character* freshArchon = registry.createClone("boss_archon");
    std::cout << "\nOriginal prototype clone (untouched, before battle)" << std::endl;
    arena.showCharacter(*freshArchon);

    // драться можно 
    arena.fight(*knight, *archon);
    delete freshArchon;
    freshArchon = registry.createClone("boss_archon");
    std::cout << "\nOriginal prototype clone (untouched, after battle)" << std::endl;
    arena.showCharacter(*freshArchon);


    // Освобождаем память клонов (эталоны удалит деструктор CharacterRegistry)
    delete knight;
    delete mage;
    delete priest;
    delete paladin;
    delete archon;
    delete freshArchon;

    return 0;
}