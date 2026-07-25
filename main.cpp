#include <iostream>
#include <string>
#include <limits>
using namespace std;

#include "SmartHome.h"

// Colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define RESET "\033[0m"

SmartHome home;

void flushInput()
{
    cin.ignore();
}

// ================================================
//  DEVICE MENU
// ================================================
void deviceMenu(Device *d)
{
    int choice;

    do
    {
        cout << "\n"
             << CYAN << "  -------- " << d->getType() << ": " << d->getName() << " --------" << RESET << "\n";
        cout << "  1. Turn ON\n";
        cout << "  2. Turn OFF\n";
        cout << "  3. Toggle (flip current state)\n";
        cout << "  4. Show Status\n";

        if (d->getType() == "Light")
        {
            cout << "  5. Set Brightness\n";
            cout << "  6. Set Color\n";
        }
        else if (d->getType() == "AC")
        {
            cout << "  5. Set Temperature\n";
            cout << "  6. Set Mode\n";
        }
        else if (d->getType() == "Fan")
        {
            cout << "  5. Set Speed\n";
        }
        else if (d->getType() == "Camera")
        {
            cout << "  5. Start Recording\n";
            cout << "  6. Stop Recording\n";
            cout << "  7. Set Resolution\n";
        }
        else if (d->getType() == "DoorLock")
        {
            cout << "  5. Unlock (enter PIN)\n";
            cout << "  6. Lock\n";
            cout << "  7. Change PIN\n";
        }

        cout << "  0. Back\n";
        cout << "  ---> Your choice: ";
        cin >> choice;

        if (choice == 1)
            d->turnOn();
        else if (choice == 2)
            d->turnOff();
        else if (choice == 3)
            d->toggle();
        else if (choice == 4)
            d->showStatus();

        else if (d->getType() == "Light")
        {
            Light *l = (Light *)d;
            if (choice == 5)
            {
                int b;
                cout << "  Enter brightness (0-100): ";
                cin >> b;
                l->setBrightness(b);
            }
            else if (choice == 6)
            {
                string c;
                cout << "  Enter color (White / Warm / Blue / Red): ";
                flushInput();
                getline(cin, c);
                l->setColor(c);
            }
        }
        else if (d->getType() == "AC")
        {
            AC *ac = (AC *)d;
            if (choice == 5)
            {
                int t;
                cout << "  Enter temperature (16-30): ";
                cin >> t;
                ac->setTemperature(t);
            }
            else if (choice == 6)
            {
                string m;
                cout << "  Enter mode (Cool / Heat / Fan / Auto): ";
                flushInput();
                getline(cin, m);
                ac->setMode(m);
            }
        }
        else if (d->getType() == "Fan")
        {
            Fan *f = (Fan *)d;
            if (choice == 5)
            {
                int s;
                cout << "  Enter speed (1-5): ";
                cin >> s;
                f->setSpeed(s);
            }
        }
        else if (d->getType() == "Camera")
        {
            Camera *cam = (Camera *)d;
            if (choice == 5)
                cam->startRecording();
            else if (choice == 6)
                cam->stopRecording();
            else if (choice == 7)
            {
                string r;
                cout << "  Enter resolution (720p / 1080p / 4K): ";
                flushInput();
                getline(cin, r);
                cam->setResolution(r);
            }
        }
        else if (d->getType() == "DoorLock")
        {
            DoorLock *dl = (DoorLock *)d;
            if (choice == 5)
            {
                int pin;
                cout << "  Enter PIN to unlock: ";
                cin >> pin;
                dl->unlock(pin);
            }
            else if (choice == 6)
                dl->lock();
            else if (choice == 7)
            {
                int oldPin, newPin;
                cout << "  Enter current PIN : ";
                cin >> oldPin;
                cout << "  Enter new PIN     : ";
                cin >> newPin;
                dl->changePin(oldPin, newPin);
            }
        }

        else if (choice != 0)
        {
            cout << RED << "  Invalid choice!\n"
                 << RESET;
        }

    } while (choice != 0);
}

// ================================================
//  ADD DEVICE MENU
// ================================================
void addDeviceMenu(Room *room)
{
    cout << "\n"
         << CYAN << "  --- Add Device to '" << room->getName() << "' ---" << RESET << "\n";
    cout << "  1. Light\n";
    cout << "  2. AC\n";
    cout << "  3. Fan\n";
    cout << "  4. Camera\n";
    cout << "  5. Door Lock\n";
    cout << "  0. Cancel\n";
    cout << "  ---> Your choice: ";

    int type;
    cin >> type;
    if (type == 0)
        return;

    flushInput();
    string dName;
    cout << "  Enter device name: ";
    getline(cin, dName);

    Device *d = NULL;

    if (type == 1)
        d = new Light(dName, room->getName());
    else if (type == 2)
        d = new AC(dName, room->getName());
    else if (type == 3)
        d = new Fan(dName, room->getName());
    else if (type == 4)
        d = new Camera(dName, room->getName());
    else if (type == 5)
    {
        int pin;
        cout << "  Set a 4-digit PIN: ";
        cin >> pin;
        d = new DoorLock(dName, room->getName(), pin);
    }
    else
    {
        cout << RED << "  Invalid type!\n"
             << RESET;
        return;
    }

    if (d != NULL)
        room->addDevice(d);
}

// ================================================
//  ROOM MENU
// ================================================
void roomMenu(Room *room)
{
    int choice;

    do
    {
        cout << "\n"
             << CYAN << "  -------- Room: " << room->getName() << " --------" << RESET << "\n";
        cout << "  1. List all devices\n";
        cout << "  2. Add a device\n";
        cout << "  3. Select a device to control\n";
        cout << "  4. Turn ALL devices ON\n";
        cout << "  5. Turn ALL devices OFF\n";
        cout << "  0. Back to Main Menu\n";
        cout << "  ---> Your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "\n  Devices in '" << room->getName() << "':\n";
            room->listDevices();
        }
        else if (choice == 2)
            addDeviceMenu(room);
        else if (choice == 3)
        {
            if (room->getCount() == 0)
            {
                cout << YELLOW << "  No devices in this room yet!\n"
                     << RESET;
            }
            else
            {
                cout << "\n  Select a device:\n";
                room->listDevices();
                cout << "  ---> Your choice: ";
                int idx;
                cin >> idx;
                Device *d = room->getDevice(idx - 1);
                if (d != NULL)
                    deviceMenu(d);
                else
                    cout << RED << "  Invalid selection!\n"
                         << RESET;
            }
        }
        else if (choice == 4)
            room->turnAllOn();
        else if (choice == 5)
            room->turnAllOff();
        else if (choice != 0)
            cout << RED << "  Invalid choice!\n"
                 << RESET;

    } while (choice != 0);
}

// ================================================
//  MAIN MENU
// ================================================
int main()
{

    cout << "\n"
         << CYAN << "  ===================================\n"
         << RESET;
    cout << CYAN << "    SMART HOME AI SECURITY SYSTEM\n"
         << RESET;
    cout << CYAN << "  ===================================\n"
         << RESET;
    cout << "  Enter your name: ";
    string ownerName;
    getline(cin, ownerName);
    home.setOwner(ownerName);

    int choice;

    do
    {
        cout << "\n"
             << CYAN << "  ========== MAIN MENU ==========\n"
             << RESET;
        cout << "  Owner  : " << home.getOwner() << "\n";
        cout << "  Rooms  : " << home.getRoomCount() << "\n";
        cout << "  Status : ";
        if (home.getIsArmed())
            cout << RED << "*** ARMED ***\n"
                 << RESET;
        else
            cout << GREEN << "Disarmed\n"
                 << RESET;
        cout << CYAN << "  --------------------------------\n"
             << RESET;
        cout << "  1. Add a Room\n";
        cout << "  2. Go to a Room\n";
        cout << "  3. Arm Security System\n";
        cout << "  4. Disarm Security System\n";
        cout << "  5. Turn OFF ALL devices\n";
        cout << "  6. Save data to file\n";
        cout << "  7. Load data from file\n";
        cout << "  0. Exit\n";
        cout << CYAN << "  --------------------------------\n"
             << RESET;
        cout << "  ---> Your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            flushInput();
            string rName;
            cout << "  Enter room name: ";
            getline(cin, rName);
            home.addRoom(rName);
        }
        else if (choice == 2)
        {
            if (home.getRoomCount() == 0)
            {
                cout << YELLOW << "  No rooms yet! Add a room first.\n"
                     << RESET;
            }
            else
            {
                cout << "\n  Select a room:\n";
                home.listRooms();
                cout << "  ---> Your choice: ";
                int ri;
                cin >> ri;
                Room *r = home.getRoom(ri - 1);
                if (r != NULL)
                    roomMenu(r);
                else
                    cout << RED << "  Invalid room number!\n"
                         << RESET;
            }
        }
        else if (choice == 3)
            home.armSystem();
        else if (choice == 4)
            home.disarmSystem();
        else if (choice == 5)
            home.turnAllOff();
        else if (choice == 6)
            home.saveToFile();
        else if (choice == 7)
            home.loadFromFile();
        else if (choice == 0)
        {
            cout << "\n"
                 << GREEN << "  Goodbye, " << home.getOwner() << "! Stay safe.\n"
                 << RESET;
        }
        else
            cout << RED << "  Invalid choice! Try again.\n"
                 << RESET;

    } while (choice != 0);

    return 0;
}