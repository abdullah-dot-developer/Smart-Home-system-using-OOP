#pragma once

#include <iostream>
#include <string>
#include "Device.h"
#include "Setting.h"

using namespace std;
// Inheritance: Fan IS-A Device
class Fan : public Device
{
private:
    Setting<int> speed;

public:
    Fan(string n, string r) : Device(n, r), speed("Speed (1-5)", 3) {}

    void turnOn()
    {
        isOn = true;
        cout << "  >> Fan '" << name << "' is now ON  |  Speed: " << speed.getValue() << "\n";
    }

    void turnOff()
    {
        isOn = false;
        cout << "  >> Fan '" << name << "' is now OFF\n";
    }

    void showStatus()
    {
        cout << "  ---------------------------\n";
        cout << "  Type   : Fan\n";
        cout << "  Name   : " << name << "\n";
        cout << "  Room   : " << room << "\n";
        cout << "  Status : " << (isOn ? "ON" : "OFF") << "\n";
        speed.display();
        cout << "  ---------------------------\n";
    }

    string getType() { return "Fan"; }

    void setSpeed(int s)
    {
        speed.setValue(s);
        cout << "  Speed set to " << s << "\n";
    }
};
