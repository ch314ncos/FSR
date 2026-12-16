#include <iostream>

#define NMAX 10

using namespace std;

class Error {
    char message[100];

public:
    explicit Error(const char* message);
    void getMessage();
};

class Garage;

class Vehicle {
    double l, w, h;
    bool damaged;
    int hp, stage;


public:
    Vehicle();
    Vehicle(int hp, int stage, bool damaged, double l, double w, double h);
    Vehicle(const Vehicle& other);
    Vehicle& operator=(const Vehicle& other); // присвание с копированием

    Vehicle& operator+(Vehicle& other); // вывести что произошло столкновение, обеим поменять поле damaged
    Garage& operator+(Garage& g); // добавить машину в гараж
    bool operator==(const Vehicle& other) const;
    bool operator<(const Vehicle& other) const;
    bool operator>(const Vehicle& other) const;


    void operator++(); // улучшить машину повысить прошивку
    void operator++(int);
    void operator--(); // понизить прошивку
    void operator--(int);

    friend ostream& operator<<(ostream& os, const Vehicle& vec);
    friend istream& operator>>(istream& is, Vehicle& vec);

    operator double() const; 
    operator char() const; // класс крутости

    double getLength() const;
    double getWidth() const;
    double getHeight() const;
    int getHP() const;
    int getStage() const;
    bool isDamaged() const;
};


class Garage {
    double l, w, h; // in meters
    Vehicle cars[NMAX];
    int count;

    double usedVolume() const;

    Garage(const Garage& g) = delete; // долой конструтор копирования
    Garage& operator=(const Garage& g) = delete; 

public:
    Garage();
    Garage(double l, double w, double h);
    // еще конструктор нужен какой то

    Vehicle& operator[](unsigned int i); // получение опредленной машины по индексу - что такое индекс.
    // Vehicle& operator[](const char* name); // получение машины по название - более логично

    // https://ru.cppreference.com/cpp/language/operator_overloading 
    friend ostream& operator<<(ostream& os, const Garage& g); // все о гараже выводит
    friend istream& operator>>(istream& is, Garage& g); // заполнение полей класса, массив машин сделать nullptr

    Garage& operator+(const Vehicle& vec); // добавить машину
    Garage& operator-(const Vehicle& vec); // убрать машину мб не void возвращать
    int operator/(const Vehicle& vec) const; // сколько подобного рода машин может поместиться в целом / при текущей наполеннености гаража

    operator double() const;
    operator int() const;

    // дописать геттеры
    double getLength() const;
    double getWidth() const;
    double getHeight() const;
    int getCount() const;
    int getCapacity() const;
    double getFreeVolume() const;
    
};

