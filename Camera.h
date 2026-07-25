#pragma once

#include <iostream>
#include <string>
#include "Device.h"
#include "Setting.h"

using namespace std;
// Inheritance: Camera IS-A Device
class Camera : public Device
{
private:
    Setting<string> resolution;
    bool isRecording;

public:
    Camera(string n, string r) : Device(n, r), resolution("Resolution", string("1080p")), isRecording(false) {}

    void turnOn()
    {
        isOn = true;
        cout << "  >> Camera '" << name << "' is now ACTIVE\n";
    }

    void turnOff()
    {
        isOn = false;
        isRecording = false;
        cout << "  >> Camera '" << name << "' is now OFF\n";
    }

    void showStatus()
    {
        cout << "  ---------------------------\n";
        cout << "  Type       : Camera\n";
        cout << "  Name       : " << name << "\n";
        cout << "  Room       : " << room << "\n";
        cout << "  Status     : " << (isOn ? "ACTIVE" : "OFF") << "\n";
        cout << "  Recording  : " << (isRecording ? "YES" : "NO") << "\n";
        resolution.display();
        cout << "  ---------------------------\n";
    }

    string getType() { return "Camera"; }

    void startRecording()
    {
        if (!isOn)
        {
            cout << "  Camera is OFF! Turn it ON first.\n";
            return;
        }
        isRecording = true;
        cout << "  >> Camera '" << name << "' started RECORDING\n";
    }

    void stopRecording()
    {
        isRecording = false;
        cout << "  >> Camera '" << name << "' stopped recording\n";
    }

    void setResolution(string r)
    {
        resolution.setValue(r);
        cout << "  Resolution set to " << r << "\n";
    }
};
