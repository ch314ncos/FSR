#include "src_pattern.hpp"
#include <iostream>

int main() {
    CharacterRegistry registry;

    // 1. Создаём и регистрируем эталонных персонажей (прототипы)
    registry.registerPrototype("elite_knight", new Knight(Gun, 5, Netherite));
    registry.registerPrototype("fire_mage", new Sorcerer(Fire));
    registry.registerPrototype("boss_archon", new Archon(Gun, 4, Fire, 30));

    // 2. Создаём копии через прототип (без явного вызова new Knight / new Archon)
    Character* knight1 = registry.createClone("elite_knight");
    Character* knight2 = registry.createClone("elite_knight");
    Character* mage = registry.createClone("fire_mage");
    Character* boss = registry.createClone("boss_archon");

    BattleArena arena;

    std::cout << "Created clones"<< std::endl;
    arena.showCharacter(*knight1);
    arena.showCharacter(*mage);
    arena.showCharacter(*boss);

    // 3. Проводим бой между клонами
    arena.fight(*knight1, *boss);
    arena.fight(*mage, *knight2);

    std::cout << "\nState after battle" << std::endl;
    arena.showCharacter(*boss);
    arena.showCharacter(*knight2);

    // 4. Убеждаемся, что эталон в реестре не пострадал
    Character* freshBoss = registry.createClone("boss_archon");
    std::cout << "\nFresh clone from untouched prototype" << std::endl;
    arena.showCharacter(*freshBoss);

    // Освобождаем память клонов (эталоны удалит деструктор CharacterRegistry)
    delete knight1;
    delete knight2;
    delete mage;
    delete boss;
    delete freshBoss;

    return 0;
}