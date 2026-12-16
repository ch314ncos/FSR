#include <iostream>

using namespace std;

class MechTransport {
protected:
    bool isworking;

public: 
    MechTransport();

    void start();
    void stop();
    bool isWorking();
};

class Automobile: public MechTransport {
protected:
    int curgear;
    int light;

public:
    Automobile();

    virtual void changeGear(bool t) = 0;
    virtual void turnLights(int l) = 0;
    int getGear();
    int getLight();

    virtual ~Automobile() {}
};

enum Type {
    notype,
    hatchback, 
    tuktuk
};

const char* TypetoStr(Type t);

class Car: public Automobile {
    Type type;

public:
    Car(Type t);
    const char* getType();

    void changeGear(bool t) override ;
    void turnLights(int l) override ;

    virtual ~Car() {}
};

class Truck: public Automobile {
    int numsleep;

public:
    Truck(int ns);
    int getNumSleep();

    void changeGear(bool t) override ;
    void turnLights(int l) override ;

    virtual ~Truck() {}
};

class AirCraft: public MechTransport {
    double wingspan;

public:
    AirCraft(double ws);

    double getWingspan();

};