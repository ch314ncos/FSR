#include <iostream>
#include "src.hpp"

int main() {
    cout << "\nCAR IS GOING\n";

    Automobile& c = *new Car(tuktuk);
    c.start();
    cout << c.isWorking() << endl;
    c.stop();
    cout << c.isWorking() << endl;
    c.start();

    cout << "car change gear before 10 up " << c.getGear() << endl;
    for (int i=0; i < 10; ++i) {
        c.changeGear(true);
    }
    cout << "after " << c.getGear() << endl;

    cout << "car light before l=2 " << c.getLight() << endl;
    c.turnLights(2);
    cout << "after " << c.getLight() << endl;

    cout << "\nTRUCK IS GOING\n";
   
    Automobile& t = *new Truck(3);
    t.start();
    cout << t.isWorking() << endl;
    t.stop();
    cout << t.isWorking() << endl;
    t.start();

    cout << "truck gear before 10 up " << t.getGear() << endl;
    for (int i=0; i < 10; ++i) {
        t.changeGear(true);
    }
    cout << "after " << t.getGear() << endl;

    cout << "truck light before l=4 " << t.getLight() << endl;
    t.turnLights(4);
    cout << "after " << t.getLight() << endl;

    cout << "\nAIRCRAFT IS GOING\n";

    AirCraft a(20.5);
    a.start();
    cout << a.isWorking() << endl;
    a.stop();
    cout << a.isWorking() << endl;
    cout << a.getWingspan() << endl;
 
    delete &c;
    delete &t;
    // delete &a;

    return 0;
}



