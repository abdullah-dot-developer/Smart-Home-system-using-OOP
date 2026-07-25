#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include "Room.h"
#include "Light.h"
#include "AC.h"
#include "Fan.h"
#include "Camera.h"
#include "DoorLock.h"

using namespace std;
// Composition: SmartHome HAS-A Rooms
class SmartHome
{
private:
    string owner;
    bool isArmed;
    Room rooms[10]; // Simple array
    int roomCount;

public:
    SmartHome()
    {
        owner = "";
        isArmed = false;
        roomCount = 0;
    }

    void setOwner(string o) { owner = o; }
    string getOwner() { return owner; }
    bool getIsArmed() { return isArmed; }
    int getRoomCount() { return roomCount; }

    void addRoom(string name)
    {
        if (roomCount >= 10)
        {
            cout << "  Maximum 10 rooms allowed!\n";
            return;
        }
        rooms[roomCount].setName(name);
        roomCount++;
        cout << "  Room '" << name << "' added successfully!\n";
    }

    void listRooms()
    {
        if (roomCount == 0)
        {
            cout << "  No rooms added yet.\n";
            return;
        }
        for (int i = 0; i < roomCount; i++)
        {
            cout << "  [" << i + 1 << "] " << rooms[i].getName()
                 << "  (" << rooms[i].getCount() << " devices)\n";
        }
    }

    Room *getRoom(int index)
    {
        if (index >= 0 && index < roomCount)
            return &rooms[index];
        return NULL;
    }

    void armSystem()
    {
        isArmed = true;
        cout << "\n  *** SECURITY SYSTEM ARMED ***\n";
    }

    void disarmSystem()
    {
        isArmed = false;
        cout << "\n  Security system DISARMED.\n";
    }

    void turnAllOff()
    {
        for (int i = 0; i < roomCount; i++)
            rooms[i].turnAllOff();
    }

    // File Handling - Save
    void saveToFile()
    {
        ofstream file("smarthome_save.txt");
        if (!file)
        {
            cout << "  ERROR: Could not save file!\n";
            return;
        }
        file << owner << "\n";
        file << isArmed << "\n";
        file << roomCount << "\n";
        for (int i = 0; i < roomCount; i++)
        {
            file << rooms[i].getName() << "\n";
            file << rooms[i].getCount() << "\n";
            for (int j = 0; j < rooms[i].getCount(); j++)
            {
                Device *d = rooms[i].getDevice(j);
                file << d->getType() << "\n";
                file << d->getName() << "\n";
            }
        }
        file.close();
        cout << "  Data saved to smarthome_save.txt\n";
    }

    // File Handling - Load
    void loadFromFile()
    {
        ifstream file("smarthome_save.txt");
        if (!file)
        {
            cout << "  No saved file found!\n";
            return;
        }

        // Reset
        roomCount = 0;

        getline(file, owner);
        file >> isArmed;
        file >> roomCount;
        file.ignore();

        for (int i = 0; i < roomCount; i++)
        {
            string rName;
            int devCount;
            getline(file, rName);
            file >> devCount;
            file.ignore();
            rooms[i].setName(rName);

            for (int j = 0; j < devCount; j++)
            {
                string type, dName;
                getline(file, type);
                getline(file, dName);

                Device *d = NULL;
                if (type == "Light")
                    d = new Light(dName, rName);
                else if (type == "AC")
                    d = new AC(dName, rName);
                else if (type == "Fan")
                    d = new Fan(dName, rName);
                else if (type == "Camera")
                    d = new Camera(dName, rName);
                else if (type == "DoorLock")
                    d = new DoorLock(dName, rName, 1234);

                if (d != NULL)
                    rooms[i].addDevice(d);
            }
        }
        file.close();
        cout << "  Data loaded from smarthome_save.txt\n";
    }
};
