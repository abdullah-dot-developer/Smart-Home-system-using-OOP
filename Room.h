#pragma once
#include <iostream>
#include <string>
#include "Device.h"

using namespace std;
// Composition: Room HAS-A Devices
class Room
{
private:
    string name;
    Device *devices[20];
    int count;

public:
    Room()
    {
        name = "";
        count = 0;
        for (int i = 0; i < 20; i++)
            devices[i] = NULL;
    }

    Room(string n)
    {
        name = n;
        count = 0;
        for (int i = 0; i < 20; i++)
            devices[i] = NULL;
    }

    void setName(string n) { name = n; }
    string getName() { return name; }
    int getCount() { return count; }

    void addDevice(Device *d)
    {
        if (count >= 20)
        {
            cout << "  Room is full (max 20 devices)!\n";
            return;
        }
        devices[count] = d;
        count++;
        cout << "  '" << d->getType() << " - " << d->getName() << "' added to room '" << name << "'\n";
    }

    void listDevices()
    {
        if (count == 0)
        {
            cout << "  (No devices in this room)\n";
            return;
        }
        for (int i = 0; i < count; i++)
        {
            cout << "  [" << i + 1 << "] "
                 << devices[i]->getType() << " - "
                 << devices[i]->getName()
                 << "  [" << (devices[i]->getIsOn() ? "ON" : "OFF") << "]\n";
        }
    }

    Device *getDevice(int index)
    {
        if (index >= 0 && index < count)
            return devices[index];
        return NULL;
    }

    // Polymorphism in action
    void turnAllOn()
    {
        for (int i = 0; i < count; i++)
            devices[i]->turnOn();
    }

    void turnAllOff()
    {
        for (int i = 0; i < count; i++)
            devices[i]->turnOff();
    }
};
