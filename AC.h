#pragma once

#include <iostream>
#include <string>
#include "Device.h"
#include "Setting.h"

using namespace std;
// Inheritance: AC IS-A Device
class AC : public Device
{
private:
    Setting<int> temperature;
    Setting<string> mode;

public:
    AC(string n, string r) : Device(n, r), temperature("Temperature (C)", 24), mode("Mode", string("Cool")) {}

    void turnOn()
    {
        isOn = true;
        cout << "  >> AC '" << name << "' is now ON  |  Temp: " << temperature.getValue() << "C  |  Mode: " << mode.getValue() << "\n";
    }

    void turnOff()
    {
        isOn = false;
        cout << "  >> AC '" << name << "' is now OFF\n";
    }

    void showStatus()
    {
        cout << "  ---------------------------\n";
        cout << "  Type   : AC\n";
        cout << "  Name   : " << name << "\n";
        cout << "  Room   : " << room << "\n";
        cout << "  Status : " << (isOn ? "ON" : "OFF") << "\n";
        temperature.display();
        mode.display();
        cout << "  ---------------------------\n";
    }

    string getType() { return "AC"; }

    void setTemperature(int t)
    {
        temperature.setValue(t);
        cout << "  Temperature set to " << t << "C\n";
    }
    void setMode(string m)
    {
        mode.setValue(m);
        cout << "  Mode set to " << m << "\n";
    }
};
