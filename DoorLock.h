#pragma once
#include <iostream>
#include <string>
#include <windows.h>

#include "Device.h"
#include "Setting.h"

using namespace std;

// Colors
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

// Inheritance: DoorLock IS-A Device
class DoorLock : public Device
{
private:
    Setting<int> pinCode; // key: value
    bool isLocked;
    int failedAttempts;

    void triggerAlarm()
    {
        cout << "\n";
        for (int i = 0; i < 5; i++)
        {
            cout << RED << "  !!! SECURITY ALERT - INTRUDER DETECTED !!!" << RESET << "\a\n";
            Sleep(400);
            cout << "                                             \r";
            Sleep(300);
        }
        cout << RED << "  !!! SECURITY ALERT - INTRUDER DETECTED !!!" << RESET << "\n\n";
    }

public:
    DoorLock(string n, string r, int pin) : Device(n, r), pinCode("PIN", pin), isLocked(true), failedAttempts(0) {}

    void turnOn()
    {
        isOn = true;
        cout << GREEN << "  >> Door Lock '" << name << "' system ARMED" << RESET << "\n";
    }

    void turnOff()
    {
        isOn = false;
        cout << YELLOW << "  >> Door Lock '" << name << "' system OFF" << RESET << "\n";
    }

    void showStatus()
    {
        cout << "  ---------------------------\n";
        cout << "  Type            : Door Lock\n";
        cout << "  Name            : " << name << "\n";
        cout << "  Room            : " << room << "\n";
        cout << "  System          : " << (isOn ? "ARMED" : "OFF") << "\n";
        cout << "  Lock            : ";
        if (isLocked)
            cout << RED << "LOCKED" << RESET << "\n";
        else
            cout << GREEN << "UNLOCKED" << RESET << "\n";
        cout << "  Failed Attempts : " << failedAttempts << "\n";
        cout << "  ---------------------------\n";
    }

    string getType() { return "DoorLock"; }

    void unlock(int entered)
    {
        // PIN checking animation
        cout << "  Checking PIN";
        for (int i = 0; i < 3; i++)
        {
            Sleep(400);
            cout << ".";
            cout.flush();
        }
        cout << "\n";

        if (entered == pinCode.getValue())
        {
            isLocked = false;
            failedAttempts = 0;
            cout << GREEN << "  >> Correct PIN! Door is now UNLOCKED" << RESET << "\n";
        }
        else
        {
            failedAttempts++;
            cout << RED << "  >> Wrong PIN! Failed attempts: " << failedAttempts << RESET << "\n";
            cout << "\a"; // beep
            if (failedAttempts >= 3)
                triggerAlarm();
        }
    }

    void lock()
    {
        isLocked = true;
        cout << RED << "  >> Door '" << name << "' is now LOCKED" << RESET << "\n";
    }

    void changePin(int oldPin, int newPin)
    {
        if (oldPin != pinCode.getValue())
        {
            cout << RED << "  >> Wrong old PIN! Cannot change." << RESET << "\n";
            return;
        }
        pinCode.setValue(newPin);
        cout << GREEN << "  >> PIN changed successfully!" << RESET << "\n";
    }
};