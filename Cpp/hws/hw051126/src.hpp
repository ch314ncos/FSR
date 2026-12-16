class Character {
private:
    Character(const Character&) = delete;
    Character& operator=(const Character&) = delete;
    Character(Character&&) = delete;
    Character& operator=(Character&&) = delete;
protected:
    int hp;
public:
    Character();
    virtual void attack(Character&) = 0;
    virtual void getInfo() const  = 0;

    virtual int getHP() const; 
    virtual void takeDamage(int);
    virtual void restoreHP(int);

    virtual ~Character() {};
};

enum Weapon { Knife, Gun };
const char* strWeapon(Weapon p);

class Warrior: virtual public Character {
protected:
    Weapon w;
    int strength; // коэф силы
public:
    Warrior(Weapon, int);
    void train();

    virtual int physicalDamage() const; 

    virtual ~Warrior() {};
};

enum Power { Fire, Ice };
const char* strPower(Power p);

class Mage: virtual public Character {
protected:
    int mana;
    Power p;
public:
    Mage(Power);
    void restoreMana();

    virtual int magicDamage() const;

    virtual ~Mage() {};
};

class Healer : virtual public Character {
protected:
    int healingPower;

public:
    Healer(int);

    virtual void heal(Character&);

    virtual ~Healer() {}
};

enum Armor {NoArmour, Leather, Steel, Netherite};
const char* strArmor(Armor);

class Knight : public Warrior {
private:
    Armor a; 

public:
    Knight(Weapon, int, Armor);

    void attack(Character&) override;
    void getInfo() const override;

    void takeDamage(int) override;

    ~Knight() {}
};

// Наследование от одного класса
class Sorcerer : public Mage {
public:
    Sorcerer(Power);

    void attack(Character&) override;
    void getInfo() const override;
    
    ~Sorcerer() {}
};

// Наследование от одного класса
class Priest : public Healer {
public:
    Priest(int);

    void attack(Character&) override;
    void getInfo() const override;

    ~Priest() {}
};

// Наследование от двух классов
class Paladin : public Warrior, public Healer {
public:
    Paladin(Weapon, int, int);

    // во время аттаки ресторит 10% хп от дамага нанесенного
    // нанесенный урон узнать можно двумя вызовами getHP у цели
    void attack(Character&) override;
    void getInfo() const override;

    ~Paladin() {}
};


// Наследование от трех классов
class Archon : public Warrior,
               public Mage,
               public Healer {
public:
    Archon(Weapon, int, Power, int);

    // во время аттаки восстанавливет 20 % хп от нанесенного урона
    // аттакует всеми и оружием и магией, ресторит ману тоже
    void attack(Character&) override; 
    void getInfo() const override;

    ~Archon() {}
};

// Отдельный класс для работы с иерархией
class BattleArena {
public:
    void fight(Character& attacker, Character& target);
    void showCharacter(const Character& character) const;
};
