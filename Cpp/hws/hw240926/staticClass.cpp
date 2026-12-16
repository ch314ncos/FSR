/*Придумать нетривиальный класс у которого оправдано наличие статического поля 
(не со смыслом счетчика объектов).  Должны быть описаны все разумные конструкторы, 
модификаторы и селекторы; методы, не меняющие объект -- помечены константными!*/

#include <iostream>
#include <math.h>
#include <string.h>

// using namespace std;

// // последовательно подключение
// class ElectricityNet {
//     static double totalVoltage;
//     static double totalResistance;

//     public:
//         // static double setVoltage(double v) {return totalVoltage = v;}

//         double addGadget(double v, double res) {
//             double nomCur = v / res;
//             double cur = totalVoltage / (totalResistance + res);
//             if (nomCur < cur) {
//                 cout << "The gadget will not work\n";
//             }
//         }

//         double getCurrent() {
//             return totalVoltage / totalResistance;
//         }
// }

// class Room {
//     static double tempOutside;
//     static double temp;
//     double coef;

//     public:
//         void openWindow(double time) {
//             // закон ньютона-рихмана
//             temp = tempOutside + (tempOutside - temp) * exp(-coef*time);
//         }
//         void addPerson() {
//             temp += 2;
//         }

// }

using namespace std;

// class ProbeDuck {
//     static double stamine;

//     const double enrgPerFly;
//     const double enrgPerEat;
//     const double enrgPerSwim;
//     const double enrgPerSleep;
//     const double stamineMax;
//     char name[50];

//     public:
//         explicit ProbeDuck(
//             const char* s = "Unnamed", 
//             double 
//         ):
//             enrgPerEat;


//         }

//         void changeName(const char* s) {
//             strcpy(name, s);
//         }

//         const char* getName() {
//             return name;
//         }

//         double getStamine() {
//             return stamine;
//         }

//         void fly(double time) {
//             if (time > 0) {
//                 double e = enrgPerFly * time;
    
//                 if (stamine > e)
//                     stamine -= e;
//                 else {
//                     cout << "The duck cannot fly this long. It flew till stamine got 0. Sleeping or eating is needed;\n" << endl;
//                     stamine = 0;
//                 }
//             }
//             else 
//                 cout << "Negative time is not allowed\n" << endl;
            
//         }
//         void eat(double gram) {
//             if (gram > 0) {
//                 stamine += enrgPerEat*gram;
//                 cout << "Thank you for eating. The duck is ready to go\n" << endl;
//             }
//             else {
//                 cout << "Go and eat negative gram. You stupid. \n" << endl;
//             }

//         }
//         void swim(double time) {
//             if (time > 0) {
//                 double e = enrgPerSwim*time;

//                 if (stamine > e)
//                     stamine -= e;
//                 else {
//                     cout << "The duck cannot swim this long. It swum till stamine got 0. Sleeping or eating is needed;\n" << endl;
//                     stamine = 0;
//                 }
//             }
//             else 
//                 cout << "Negative time is not allowed\n" << endl;
            
//         }

//         void sleep(double time) {
//             if (time > 0) {
//                 if (time > 100) 
//                     cout << "It was such a hard day. The duck slept like a log\n" << endl;
//                 else 
//                     cout << "The duck caught forty winks\n" << endl;
            
//                 stamine += enrgPerSleep*time;

//             }
//             else if (time == 0) {
//                 cout << "Not sleep a wink\n" << endl;
//             }
//             else {
//                 cout << "Negative time bruh. Are you for real?\n" << endl;
//             }
            
//         }

// }


class Country {
    static double g; 
    static const double G;
    static const double R;

    long long population; 
    double rating; // рейтинг президента


    public:
        Country(int p=1000000000, double r=60.0): population(p), rating(r) {}

        void setGravity(double grav) {g = grav;}
        double getGravity() const {return g;}

        void PlutoBomb(int n=1, bool us=0) { // us=1 по нам
            // считаем что кратер - масса земли исчезнувашая с планеты, количетсво земли - примерное масса плутона, так как с такого порядка заметно g меняется
            double dm = n*1e22;
            g -= G * dm / (R*R);
            if (g < 0) {
                g = 0;
                cout << "There is no planet anymore" << endl;
            }

            if (us) {
                population -= n * 10000000;
                rating -= (n * 0.5 < rating )? n * 0.5 : rating;

                if (population < 0) {
                    population = 0;
                    rating = 0;
                    cout << "No people left in your country" << endl;
                }
            }
            else {
                rating += (n * 0.5 + rating <= 100) ? n * 0.5 : 100 - rating;
            }
        }

        void allowImmigrants() {
            population += 5000000;
            rating -= 0.2;
        }

        long long getPopulation() const {return population;}
        void setPopulation(long long p) {population = p;}

        double getRating() const {return rating;}
        void setRating(double r) {rating = r;}

};

// инициализация в глобальной области видимости
double Country::g = 9.81;
const double Country::G = 6.67430e-11;
const double Country::R = 6.371e6;

void commands(Country &c) {
    cout << "write commands below" << endl;

    bool f = 1;
    int n;
    double d;
    bool us;
    long long l;

    char comnd[20];
    
    while (f) {
        cin >> comnd;

        if (strcmp(comnd, "PlutoBomb") == 0) {
            cin >> n >> us;
            c.PlutoBomb(n, us);
        }
        else if (strcmp(comnd, "SetGravity") == 0) {
            cin >> d;
            c.setGravity(d);
        }
        else if (strcmp(comnd, "getGravity") == 0) {
            cout << "gravity is " << c.getGravity() << endl;
        }
        else if (strcmp(comnd, "allowImmigrants") == 0) {
            c.allowImmigrants();
            cout << "New 5 mil people are in" << endl;
        }
        else if (strcmp(comnd, "getPopulation") == 0) {
            cout << "Population is " << c.getPopulation() << endl;
        }
        else if (strcmp(comnd, "getRating") == 0) {
            cout << "Your rating is " << c.getRating() << endl;
        }
        else if (strcmp(comnd, "setPopulation") == 0) {
            cin >> l;
            c.setPopulation(l);
            // cout << "Population is " << c.getPopulation() << endl;
        }
        else if (strcmp(comnd, "setRating") == 0) {
            cin >> d;
            c.setRating(d);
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

int main() {
    cout << "RUSSIA" << endl;
    Country Russia(1e9, 80);

    commands(Russia);
    
    cout << "USA" << endl;
    Country USA;

    commands(USA);
    

    return 0;
}
