#include <iostream>
#include "src.hpp"
#include <string.h>
// #include <math.h>

Error::Error(const char* message) { 
    strcpy(this->message, message);
}

void Error::getMessage() { cout << message; }

Vehicle::Vehicle() {
    l = 0; w = 0; h = 0; hp = 0; stage = 0; damaged = 0;
}

Vehicle::Vehicle(int hp, int stage, bool damaged, double l, double w, double h) 
    : l(l), w(w), h(h), hp(hp), stage(stage), damaged(damaged)
{ 
    if (stage < 0 || stage > 3)
        throw Error("Stage must be in range 0..3.");
}

// смысл этих конструкторов копирования? в логическом смысле автомбилей

Vehicle::Vehicle(const Vehicle& other) 
    : l(other.l), w(other.w), h(other.h), hp(other.hp), stage(other.stage), damaged(other.damaged)
{}

Vehicle& Vehicle::operator=(const Vehicle& other) {
    if (this != &other) {
        l = other.l;
        w = other.w;
        h = other.h;
        hp = other.hp;
        stage = other.stage;
        damaged = other.damaged;
    }

    return *this;
}

Vehicle& Vehicle::operator+(Vehicle& other) {
    if (this != &other) {
        cout << "Terrible accident happend. The cars couldn't share the road." << endl;

        if (! damaged) damaged = true;
        if (! other.damaged) other.damaged = true;

        // линейные размеры менять не будем, хотя стоило бы
    }

    return *this;
}

Garage& Vehicle::operator+(Garage& g) {
    return g + *this;
}

bool Vehicle::operator<(const Vehicle& other) const {
    bool p;
    if (hp != other.hp) p = hp < other.hp;
    else p = stage < other.stage;

    return p;
}

bool Vehicle::operator>(const Vehicle& other) const {
    return other < *this;
}

bool Vehicle::operator==(const Vehicle& other) const {
    return hp == other.hp && stage == other.stage;
}

void Vehicle::operator++(){    
    if (stage == 3) throw Error("Stage is already 3. Couldn't chip tune more.");
    hp = int(hp * (1 + 0.15 * (stage + 1)) / (1 + 0.15 * stage));
    stage++;
}

void Vehicle::operator--() {
    if (stage == 0) throw Error("Stage is already 0. Couldn't chip tune less.");
    hp = int(hp * (1 + 0.15 * (stage - 1)) / (1 + 0.15 * stage));
    stage--;
}

void Vehicle::operator++(int) { ++(*this); }
void Vehicle::operator--(int) { --(*this); }

ostream& operator<<(ostream& os, const Vehicle& vec) {
    os << "Car's characteristics: " << vec.hp << " HP, stage " << vec.stage << '.';
    os << (vec.damaged ? " It is damaged " : " It is not damaged. ");
    os << "LxWxH are " << vec.l << 'x' << vec.w << 'x' << vec.h;

    return os;
}

istream& operator>>(istream& is, Vehicle& vec) {
    is >> vec.hp >> vec.stage >> vec.damaged;
    is >> vec.l >> vec.w >> vec.h;

    if (vec.stage < 0 || vec.stage > 3)
        throw Error("Stage must be in range 0..3.");

    return is;
}

Vehicle::operator double() const {
    return l * w * h;
}

Vehicle::operator char() const {
    char c;
    if (hp >= 500) c = 'S';
    else if (hp >= 350) c = 'A';
    else if (hp >= 200) c = 'B';
    else c = 'C';

    return c;
}

double Vehicle::getLength() const { return l; }
double Vehicle::getWidth()  const { return w; }
double Vehicle::getHeight() const { return h; }
int Vehicle::getHP() const { return hp; }
int Vehicle::getStage() const { return stage; }
bool Vehicle::isDamaged() const { return damaged; }



Garage::Garage() : Garage(6, 3, 2.5) {}

Garage::Garage(double l, double w, double h) 
    : l(l), w(w), h(h), count(0)
{
    if (l <= 0 || w <= 0 || h <= 0)
        throw Error("Garage dimensions must be positive.");
}

double Garage::usedVolume() const {
    double sum = 0;
    for (int i = 0; i < count; i++)
        sum += double(cars[i]);   // объём машины через operator double
    return sum;
}

Vehicle& Garage::operator[](unsigned int i) {
    if (i >= count)
        throw Error("Vehicle index is out of range.");
    return cars[i];
}

Garage& Garage::operator+(const Vehicle& vec) {
    if (count == NMAX)
        throw Error("Garage is full.");
    if (vec.getLength() > l || vec.getWidth() > w || vec.getHeight() > h)
        throw Error("Vehicle does not fit into the garage.");
    if (double(vec) > getFreeVolume())
        throw Error("Not enough free space in the garage.");

    cars[count++] = vec;
    return *this;
}

Garage& Garage::operator-(const Vehicle& vec) {
    for (int i = 0; i < count; i++) {
        if (cars[i] == vec) {
            for (int j = i; j < count - 1; j++)
                cars[j] = cars[j + 1];   // сдвигаем хвост
            count--;
            return *this;
        }
    }
    throw Error("No such vehicle in the garage.");
}

int Garage::operator/(const Vehicle& vec) const {
    double v = double(vec);
    if (v <= 0)
        throw Error("Vehicle volume must be positive.");
    if (vec.getLength() > l || vec.getWidth() > w || vec.getHeight() > h)
        return 0;

    int byVolume = int(getFreeVolume() / v);
    int bySlots = NMAX - count;
    return byVolume < bySlots ? byVolume : bySlots;
}

ostream& operator<<(ostream& os, const Garage& g) {
    os << "Garage " << g.l << 'x' << g.w << 'x' << g.h
       << " m, cars: " << g.count << '/' << NMAX << endl;
    for (int i = 0; i < g.count; i++)
        os << i+1 << ") " << g.cars[i] << endl;
    return os;
}

istream& operator>>(istream& is, Garage& g) {
    is >> g.l >> g.w >> g.h;
    g.count = 0;

    if (g.l <= 0 || g.w <= 0 || g.h <= 0)
        throw Error("Garage dimensions must be positive.");

    return is;
}

Garage::operator int() const { return count; }

Garage::operator double() const {
    return usedVolume() / (l * w * h);
}

double Garage::getLength() const { return l; }
double Garage::getWidth() const { return w; }
double Garage::getHeight() const { return h; }
int Garage::getCount() const { return count; }
int Garage::getCapacity() const { return NMAX; }
double Garage::getFreeVolume() const { return l * w * h - usedVolume(); }


