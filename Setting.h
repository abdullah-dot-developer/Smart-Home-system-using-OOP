#pragma once
#include <iostream>
#include <string>
using namespace std;

// Template Class
template <typename T>
class Setting
{
private:
    string key;
    T value;

public:
    Setting(string k, T v)
    {
        key = k;
        value = v;
    }

    T getValue() { return value; }
    void setValue(T v) { value = v; }
    string getKey() { return key; }

    void display()
    {
        cout << "   " << key << " : " << value << "\n";
    }
};
