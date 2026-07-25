# Smart Home AI Security System

### Object Oriented Programming — semester Project

### Language: C++

---

## What is this project?

This project is a simulation of a Smart Home Security System built in C++. The idea is simple — in a real smart home, you have devices like lights, fans, ACs, cameras, and door locks all connected together and controlled from one place. This project does exactly that, but in software form through a console menu.

The user can add rooms, add devices to those rooms, and then control each device individually. The door lock has a PIN system with a security alarm that goes off if you enter the wrong PIN too many times. Everything the user does is interactive — nothing happens automatically.

The project also saves your data to a file so you don't lose your rooms and devices when you close the program.

---

## How to Run

```
g++ -std=c++17 main.cpp -o smarthome
./smarthome
```

You will be asked to enter your name and then the main menu appears. From there you control everything.

---

## Project Files

| File          | What it does                                               |
| ------------- | ---------------------------------------------------------- |
| `Device.h`    | The base abstract class that all devices inherit from      |
| `Setting.h`   | A template class to store any type of setting              |
| `Light.h`     | The Light device class                                     |
| `AC.h`        | The Air Conditioner device class                           |
| `Fan.h`       | The Fan device class                                       |
| `Camera.h`    | The Security Camera device class                           |
| `DoorLock.h`  | The Door Lock device class with PIN and alarm              |
| `Room.h`      | Holds up to 20 devices using composition                   |
| `SmartHome.h` | The main system class, holds rooms and handles file saving |
| `main.cpp`    | All the menus and user interaction                         |

---

## OOP Concepts Used

### 1. Abstract Class

`Device` is an abstract class. This means you cannot create a `Device` object directly — it only exists to be inherited by other classes. The reason we made it abstract is because a "device" on its own doesn't make sense. You need to know if it's a light, a fan, or something specific. So `Device` just defines what every device must have.

```cpp
class Device {
protected:
    string name;
    string room;
    bool isOn;
public:
    virtual void turnOn()    = 0;
    virtual void turnOff()   = 0;
    virtual void showStatus() = 0;
    virtual string getType() = 0;
};
```

---

### 2. Pure Virtual Functions

The four functions `turnOn()`, `turnOff()`, `showStatus()`, and `getType()` are pure virtual. The `= 0` at the end means every child class is forced to write their own version of these functions. If any class forgets to implement them, the compiler gives an error. This is how we make sure every device behaves correctly.

---

### 3. Inheritance

All five device classes — `Light`, `AC`, `Fan`, `Camera`, and `DoorLock` — inherit from `Device`. This means they all automatically have `name`, `room`, and `isOn` from the parent. They just add their own extra features on top.

For example, `Light` adds brightness and color. `AC` adds temperature and mode. `DoorLock` adds a PIN code and a failed attempts counter.

```cpp
class Light : public Device {
    // Light IS-A Device
};
```

This is called an **IS-A** relationship. A Light is a Device. A Fan is a Device.

---

### 4. Polymorphism

This is where things get interesting. In `Room.h`, we have a function called `turnAllOn()`. It loops through all devices and calls `turnOn()` on each one. But since every device has its own version of `turnOn()`, the correct one gets called automatically depending on what type of device it is.

```cpp
void turnAllOn() {
    for (int i = 0; i < count; i++)
        devices[i]->turnOn();   // calls Light's turnOn, or Fan's turnOn, etc.
}
```

This is **runtime polymorphism** — the program decides at runtime which function to call based on the actual object type, not the pointer type.

---

### 5. Encapsulation

All data in every class is `private` or `protected`. You cannot directly access or change it from outside. You have to go through the functions (getters and setters) the class provides. For example, you cannot directly change the temperature of an AC — you call `setTemperature()` which controls the process.

This protects the data from being accidentally changed to invalid values.

---

### 6. Composition

`Room` contains devices and `SmartHome` contains rooms. This is called a **HAS-A** relationship — a Room has devices, a SmartHome has rooms. This is different from inheritance. We didn't make Room a type of Device. We just made Room own a collection of devices.

```cpp
class Room {
    Device* devices[20];   // Room HAS-A devices
};

class SmartHome {
    Room rooms[10];        // SmartHome HAS-A rooms
};
```

---

### 7. Templates

`Setting<T>` is a template class. The `T` means it can work with any data type. Instead of writing a separate class for integer settings and another for string settings, we wrote one class that handles both.

```cpp
Setting<int>    temperature("Temperature", 24);
Setting<string> mode("Mode", "Cool");
Setting<bool>   nightVision("Night Vision", true);
```

All three are using the same `Setting` class with different types.

---

### 8. File Handling

The system can save all your rooms and devices to a text file called `smarthome_save.txt`. When you choose to load, it reads that file and rebuilds everything. This uses `ofstream` for writing and `ifstream` for reading.

```cpp
ofstream file("smarthome_save.txt");   // writing
ifstream file("smarthome_save.txt");   // reading
```

---

## Features

**Rooms**

- Add as many rooms as you want (up to 10)
- Each room can hold up to 20 devices
- You can turn all devices in a room ON or OFF at once

**Light**

- Turn on/off
- Set brightness (0 to 100)
- Set color (White, Warm, Blue, etc.)

**AC**

- Turn on/off
- Set temperature (16 to 30 degrees)
- Set mode (Cool, Heat, Fan, Auto)

**Fan**

- Turn on/off
- Set speed (1 to 5)

**Camera**

- Turn on/off
- Start and stop recording
- Set resolution (720p, 1080p, 4K)

**Door Lock**

- Arm/disarm the lock system
- Unlock using a PIN you set yourself
- Lock it again manually
- Change the PIN (requires old PIN first)
- After 3 wrong PIN attempts, a security alarm triggers with a beep sound and red flashing alert

**Security System**

- Arm and disarm the whole home security from the main menu

**Save and Load**

- Save your current setup to a file
- Load it back anytime

---

## How the Menu Works

When you run the program, you enter your name and land on the main menu. From there you add rooms. Once you go into a room, you can add devices and then select any device to control it. Each device has its own sub-menu based on what it can do.

```
Main Menu
  └── Add Room
  └── Go to Room
        └── Add Device
        └── Select Device
              └── Turn ON / OFF
              └── Device-specific settings
```

---

## Why This is a Simulation

This project runs on a PC as a console program. In a real smart home, this same code would be connected to actual hardware like an Arduino or Raspberry Pi. The classes, the logic, and the structure would remain exactly the same — the only difference is that instead of printing "Light turned ON" to the console, it would send a signal to a real light bulb. The software layer is what this project demonstrates.

---

## Summary

This project covers all the major OOP concepts taught in the course. It is interactive, saves data, and simulates a real-world system in a clean and organized way using classes, inheritance, and polymorphism working together.
