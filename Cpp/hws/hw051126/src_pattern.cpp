#include "src_pattern.hpp"
#include <iostream>

using namespace std;

Character* Knight::clone() const {
    return new Knight(*this);
}

Character* Sorcerer::clone() const {
    return new Sorcerer(*this);
}

Character* Priest::clone() const {
    return new Priest(*this);
}

Character* Paladin::clone() const {
    return new Paladin(*this);
}

Character* Archon::clone() const {
    return new Archon(*this);
}

CharacterRegistry::~CharacterRegistry() {
    for (std::pair<const string, Character*>& pair : prototypes) {
        delete pair.second;
    }
    prototypes.clear();
}

void CharacterRegistry::registerPrototype(const std::string& key, Character* prototype) {
    if (prototypes.count(key)) {
        delete prototypes[key];
    }
    prototypes[key] = prototype;
}

Character* CharacterRegistry::createClone(const std::string& key) const {
    auto it = prototypes.find(key);
    if (it != prototypes.end() && it->second != nullptr) {
        return it->second->clone();
    }
    return nullptr;
}


using namespace std;

const int MAX_HP = 100;
const int MAX_MANA = 100;
const int MAX_STRENGTH = 5;

Character::Character() : hp(MAX_HP) {}

int Character::getHP() const {
    return hp;
}

void Character::takeDamage(int damage) {
    if (damage > 0) {
        hp -= damage;
        if (hp < 0) 
            hp = 0;
    }
}

void Character::restoreHP(int amount) {
    if (amount > 0) {
        hp += amount;

        if (hp > MAX_HP) 
            hp = MAX_HP;
    }
}

const char* strWeapon(Weapon w) {
    switch (w) {
        case Knife: return "Knife";
        case Gun:   return "Gun";
        default:    return "Unknown";
    }
}

Warrior::Warrior(Weapon weapon, int str)
    : w(weapon), strength(str) 
{
    if (strength < 1)
        strength = 1;
    if (strength > MAX_STRENGTH)
        strength = MAX_STRENGTH;
}

void Warrior::train() {
    if (strength < MAX_STRENGTH)
        strength++;
    cout << "Strength increased to "
         << strength << endl;
}

int Warrior::physicalDamage() const {
    int baseDamage = 0;

    switch (w) {
        case Knife: baseDamage = 10; break;
        case Gun:   baseDamage = 20; break;
    }

    return baseDamage * strength;
}

const char* strPower(Power p) {
    switch (p) {
        case Fire: return "Fire";
        case Ice:  return "Ice";
        default:   return "Unknown";
    }
}

Mage::Mage(Power power)
    : mana(MAX_MANA), p(power) {}

void Mage::restoreMana() {
    mana += 20;

    if (mana > MAX_MANA) 
        mana = MAX_MANA;

    cout << "Mana restored: " << mana << endl;
}

int Mage::magicDamage() const {
    switch (p) {
        case Fire: return 35;
        case Ice:  return 25;
        default:   return 0;
    }
}

Healer::Healer(int power)
    : healingPower(power > 0 ? power : 0) {}

void Healer::heal(Character& target) {
    target.restoreHP(healingPower);

    cout << "Healer_person heals for "
         << healingPower << " HP" << endl;
}

const char* strArmor(Armor a) {
    switch (a) {
        case NoArmour:  return "No armour";
        case Leather:   return "Leather";
        case Steel:     return "Steel";
        case Netherite: return "Netherite";
        default:        return "Unknown";
    }
}

Knight::Knight(Weapon weapon, int str, Armor armor)
    : Character(), Warrior(weapon, str), a(armor) {}


void Knight::attack(Character& target) {
    int damage = this->physicalDamage();

    cout << "Knight attacks with "
         << strWeapon(w)
         << " (damage: " << damage << ")" << endl;

    target.takeDamage(damage);
}

void Knight::takeDamage(int damage) {
    double reduction = 0.0;

    switch (a) {
        case NoArmour:  reduction = 0.0; break;
        case Leather:   reduction = 0.2; break;
        case Steel:     reduction = 0.4; break;
        case Netherite: reduction = 0.6; break;
    }

    int actualDamage = damage * (1 - reduction);

    cout << "Knight blocks "
         << reduction * 100 << "% of damage" << endl;

    this->Character::takeDamage(actualDamage);
}

void Knight::getInfo() const {
    cout << "Knight | HP: " << hp
         << " | Weapon: " << strWeapon(w)
         << " | Strength: " << strength
         << " | Armor: " << strArmor(a)
         << endl;
}

Sorcerer::Sorcerer(Power power)
    : Character(), Mage(power) {}


void Sorcerer::attack(Character& target) {
    const int manaCost = 20;

    if (mana < manaCost) {
        cout << "Not enough mana!" << endl;
    } 
    else {
        mana -= manaCost;
    
        int damage = this->magicDamage();
    
        cout << "Sorcerer casts "
             << strPower(p)
             << " (damage: " << damage
             << ", mana: " << mana << ")" << endl;
    
        target.takeDamage(damage);
    }


}

void Sorcerer::getInfo() const {
    cout << "Sorcerer | HP: " << hp
         << " | Mana: " << mana
         << " | Power: " << strPower(p)
         << endl;
}


Priest::Priest(int power)
    : Character(), Healer(power) {}

// сомнительно но окей
void Priest::attack(Character& target) {
    heal(target);
}

void Priest::getInfo() const {
    cout << "Priest | HP: " << hp
         << " | Healing power: " << healingPower
         << endl;
}

Paladin::Paladin(Weapon weapon, int str, int healPower)
    : Character(),
      Warrior(weapon, str),
      Healer(healPower) 
{}


void Paladin::attack(Character& target) {
    int oldHP = target.getHP();

    int damage = this->physicalDamage();

    cout << "Paladin attacks with "
         << strWeapon(w)
         << " (damage: " << damage << ")" << endl;

    target.takeDamage(damage);

    int dealtDamage = oldHP - target.getHP();

    if (dealtDamage < 0) dealtDamage = 0;

    int restored = dealtDamage * 0.1;

    this->restoreHP(restored);

    cout << "Paladin restores "
         << restored << " HP" << endl;
}

void Paladin::getInfo() const {
    cout << "Paladin | HP: " << hp
         << " | Weapon: " << strWeapon(w)
         << " | Strength: " << strength
         << " | Healing power: " << healingPower
         << endl;
}

Archon::Archon(Weapon weapon, int str,
               Power power, int healPower)
    : Character(),
      Warrior(weapon, str),
      Mage(power),
      Healer(healPower) 
{}


void Archon::attack(Character& target) {
    int oldHP = target.getHP();

    int damage = this->physicalDamage();

    cout << "Archon physical attack: "
         << damage << endl;

    target.takeDamage(damage);

    const int manaCost = 20;

    if (mana >= manaCost) {
        mana -= manaCost;

        damage = this->magicDamage();

        cout << "Archon casts "
             << strPower(p)
             << " (damage: " << damage << ")" << endl;

        target.takeDamage(damage);
    }
    else {
        cout << "Not enough mana for magic!" << endl;
    }

    int dealtDamage = oldHP - target.getHP();

    if (dealtDamage < 0) {
        dealtDamage = 0;
    }

    int restored = dealtDamage * 0.2;

    this->restoreHP(restored);

    cout << "Archon restores "
         << restored << " HP" << endl;

    this->restoreMana();
}

void Archon::getInfo() const {
    cout << "Archon | HP: " << hp
         << " | Mana: " << mana
         << " | Weapon: " << strWeapon(w)
         << " | Strength: " << strength
         << " | Power: " << strPower(p)
         << " | Healing power: " << healingPower
         << endl;
}


void BattleArena::fight(Character& attacker,
                        Character& target) {
    if (attacker.getHP() <= 0) {
        cout << "Attacker is defeated!" << endl;
    }
    else if (target.getHP() <= 0) {
        cout << "Target is defeated!" << endl;
    }
    else {
        cout << "\nBattle " << endl;
    
        attacker.attack(target);
    
        cout << "Target HP: "
             << target.getHP() << endl;
    
        if (target.getHP() == 0) 
            cout << "Target is defeated!" << endl;
    }

}

void BattleArena::showCharacter(
    const Character& character) const {
    character.getInfo();
}
