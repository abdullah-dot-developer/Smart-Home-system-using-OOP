#pragma once
#include <iostream>
#include <string>

using namespace std;

class Device
{
protected:
    string name;
    string room;
    bool isOn;

public:
    Device(string n, string r)
    {
        name = n;
        room = r;
        isOn = false;
    }

    virtual ~Device() {}

    // Pure Virtual Functions - Abstract Class
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual void showStatus() = 0;
    virtual string getType() = 0;

    string getName() { return name; }
    string getRoom() { return room; }
    bool getIsOn() { return isOn; }

    void toggle()
    {
        if (isOn)
            turnOff();
        else
            turnOn();
    }
};
