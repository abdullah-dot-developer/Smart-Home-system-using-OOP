#pragma once

#include <iostream>
#include <string>
#include "Device.h"
#include "Setting.h"

using namespace std;

// Inheritance: Light IS-A Device
class Light : public Device
{
private:
    Setting<int> brightness;
    Setting<string> color;

public:
    Light(string n, string r) : Device(n, r), brightness("Brightness", 100), color("Color", string("White")) {}

    void turnOn()
    {
        isOn = true;
        cout << "  >> Light '" << name << "' is now ON\n";
    }

    void turnOff()
    {
        isOn = false;
        cout << "  >> Light '" << name << "' is now OFF\n";
    }

    void showStatus()
    {
        cout << "  ---------------------------\n";
        cout << "  Type   : Light\n";
        cout << "  Name   : " << name << "\n";
        cout << "  Room   : " << room << "\n";
        cout << "  Status : " << (isOn ? "ON" : "OFF") << "\n";
        brightness.display();
        color.display();
        cout << "  ---------------------------\n";
    }

    string getType() { return "Light"; }

    void setBrightness(int b)
    {
        brightness.setValue(b);
        cout << "  Brightness set to " << b << "\n";
    }
    void setColor(string c)
    {
        color.setValue(c);
        cout << "  Color set to " << c << "\n";
    }
};
