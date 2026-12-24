#include <map>
#include <string>


class Character {
private:
    Character& operator=(const Character&) = delete;
    Character(Character&&) = delete;
    Character& operator=(Character&&) = delete;
protected:
    int hp;
    // разрешаем копирование только для использования внутри clone() у потомков
    Character(const Character&) = default;
public:
    Character();
    virtual void attack(Character&) = 0;
    virtual void getInfo() const = 0;

    // паттерн Прототип: виртуальный метод клонирования
    virtual Character* clone() const = 0;

    virtual int getHP() const;
    virtual void takeDamage(int);
    virtual void restoreHP(int);

    virtual ~Character() {};
};

enum Weapon { Knife, Gun };
const char* strWeapon(Weapon p);

class Warrior: virtual public Character {
protected:
    Weapon weapon;
    int strength; // коэф силы
public:
    Warrior(Weapon, int);
    void train();
    virtual int physicalDamage() const; 
    virtual ~Warrior() {};

    void setWeapon(Weapon weap);
    void setStrength(int stren);
};

enum Power { Fire, Ice };
const char* strPower(Power p);

class Mage: virtual public Character {
protected:
    int mana;
    Power power;
public:
    Mage(Power);
    void restoreMana();
    virtual int magicDamage() const;
    virtual ~Mage() {};

    void setMana(int mn);
    void setPower(Power p);
};

class Healer : virtual public Character {
protected:
    int healingCount;
public:
    Healer(int);
    virtual void heal(Character&);
    virtual ~Healer() {}

    void setHealingCount(int hlCount);
};

enum Armor {NoArmour, Leather, Steel, Netherite};
const char* strArmor(Armor);

// Наследование от одного класса
class Knight : public Warrior {
private:
    Armor armor; 
public:
    Knight(Weapon, int, Armor);

    void attack(Character&) override;
    void getInfo() const override;
    void takeDamage(int) override;
    Character* clone() const override;

    void setArmor(Armor arm);

    ~Knight() {}
};

// наследование от одного класса
class Sorcerer : public Mage {
public:
    Sorcerer(Power);

    void attack(Character&) override;
    void getInfo() const override;
    Character* clone() const override;
    
    ~Sorcerer() {}
};

// Наследование от одного класса
class Priest : public Healer {
public:
    Priest(int);

    void attack(Character&) override;
    void getInfo() const override;
    Character* clone() const override;

    ~Priest() {}
};

// Наследование от двух классов
class Paladin : public Warrior, public Healer {
public:
    Paladin(Weapon, int stren, int hlCount);

    // во время аттаки ресторит 10% хп от дамага нанесенного
    // нанесенный урон узнать можно двумя вызовами getHP у цели
    void attack(Character&) override;
    void getInfo() const override;
    Character* clone() const override;

    ~Paladin() {}
};


// Наследование от трех классов
class Archon : public Warrior,
               public Mage,
               public Healer {
public:
    Archon(Weapon, int stren, Power, int hlCount);

    // во время аттаки восстанавливет 20 % хп от нанесенного урона
    // аттакует всеми и оружием и магией, ресторит ману тоже
    void attack(Character&) override; 
    void getInfo() const override;
    Character* clone() const override;

    ~Archon() {}
};

// Отдельный класс для работы с иерархией
class BattleArena {
public:
    void fight(Character& attacker, Character& target);
    void showCharacter(const Character& character) const;
};

// Реестр прототипов: хранит эталоны и выдаёт их копии
class CharacterRegistry {
private:
    std::map<std::string, Character*> prototypes;
public:
    ~CharacterRegistry();

    void registerPrototype(const std::string& key, Character* prototype);
    Character* createClone(const std::string& key) const;
};
