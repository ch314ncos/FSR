#include <iostream>
#include <string.h>
#include "src.h"

using namespace std;

// нужно иметь список со всеми странами? так как 

Country::Country(int p, double r): population(p), rating(r) {}

void Country::PlutoBomb(int n, Country& c_to, Country& c_from) { // us=1 по нам
    // считаем что кратер - масса земли исчезнувашая с планеты, количетсво земли - примерное масса плутона, так как с такого порядка заметно g меняется
    double dm = n*1e22;
    g -= G * dm / (R*R);
    if (g < 0) {
        g = 0;
        cout << "There is no planet anymore" << endl;
    }
    
    c_to.population -= n * 10000000;
    c_to.rating -= (n * 0.5 < c_to.rating )? n * 0.5 : c_to.rating;

    if (c_to.population < 0) {
        c_to.population = 0;
        c_to.rating = 0;
        cout << "No people left in your country" << endl;
    }

    c_from.rating += (n * 0.5 + c_from.rating <= 100) ? n * 0.5 : 100 - c_from.rating;
    
}

void Country::allowImmigrants() {
    population += 5000000;
    rating -= 0.2;
}

long long Country::getPopulation() const {return population;}
void Country::setPopulation(long long p) {population = p;}

double Country::getRating() const {return rating;}
void Country::setRating(double r) {rating = r;}

// инициализация в глобальной области видимости
double Country::g = 9.81;
const double Country::G = 6.67430e-11;
const double Country::R = 6.371e6;
void Country::setGravity(double grav) {g = grav;}
double Country::getGravity() {return g;}

void commands(Country &c_from, Country& c_to) {
    cout << "write commands below" << endl;

    bool f = 1;
    int n;
    double d;
    bool us;
    long long l;

    // char c_to[20];
    // char c_from[20];

    char comnd[20];
    
    while (f) {
        cin >> comnd;

        if (strcmp(comnd, "PlutoBomb") == 0) {
            cin >> n;
            c_from.PlutoBomb(n, c_to, c_from);
        }
        else if (strcmp(comnd, "SetGravity") == 0) {
            cin >> d;
            c_from.setGravity(d);
        }
        else if (strcmp(comnd, "getGravity") == 0) {
            cout << "gravity is " << c_from.getGravity() << endl;
        }
        else if (strcmp(comnd, "allowImmigrants") == 0) {
            c_from.allowImmigrants();
            cout << "New 5 mil people are in" << endl;
        }
        else if (strcmp(comnd, "getPopulation") == 0) {
            cout << "Population is " << c_from.getPopulation() << endl;
        }
        else if (strcmp(comnd, "getRating") == 0) {
            cout << "Your rating is " << c_from.getRating() << endl;
        }
        else if (strcmp(comnd, "setPopulation") == 0) {
            cin >> l;
            c_from.setPopulation(l);
            // cout << "Population is " << c.getPopulation() << endl;
        }
        else if (strcmp(comnd, "setRating") == 0) {
            cin >> d;
            c_from.setRating(d);
            // cout << "Your rating is " << c.getRating() << endl;
        }
        else if (strcmp(comnd, "exit") == 0) {
            cout << "work ended\n" << endl;
            f = 0;
        }
        else {
            cout << "unknown command, enter another" << endl;
        }
    }
}
