#include <iostream>
#include "src.hpp"

using namespace std;

MechTransport::MechTransport(): isworking(false) {}

void MechTransport::start() { isworking = true; }
void MechTransport::stop() { isworking = false; }
bool MechTransport::isWorking() { return isworking; }



Automobile::Automobile() : MechTransport(), curgear(0), light(0) {}


int Automobile::getGear() { return curgear; }
int Automobile::getLight() { return light; }



const char* TypetoStr(Type t) {
    if (t == tuktuk) return "tuktuk";
    else if (t == hatchback) return "hatchback";
    else return "notype";
}


Car::Car(Type t) : Automobile(), type(t) {}
const char* Car::getType() { return TypetoStr(type); }

void Car::changeGear(bool t)  {
    curgear += t ? 1 : -1; 
    if (curgear > 5) curgear = 5;
    else if (curgear < 0) curgear = 0;
}
void Car::turnLights(int l)  {
    if (l < 3 && l > 0) light = l;
}


Truck::Truck(int ns) : Automobile(), numsleep(ns) {};
int Truck::getNumSleep() { return numsleep; }

void Truck::changeGear(bool t)  {
    curgear += t ? 1 : -1; 
    if (curgear > 9) curgear = 9;
    else if (curgear < 0) curgear = 0;
}
void Truck::turnLights(int l)  {
    if (l < 5 && l > 0) light = l;
}

AirCraft::AirCraft(double ws): MechTransport(), wingspan(ws) {};

double AirCraft::getWingspan() { return wingspan; }

