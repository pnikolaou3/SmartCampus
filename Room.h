#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include <vector>

class Room {
    string name;
    vector<int> deviceIds;

public:
    Room() {}
    Room(string name) : name(name) {}

    string GetName() { return name; }
    vector<int> GetDeviceIds() { return deviceIds; }

    bool Contains(int id);
    bool Add(int id);
    bool Remove(int id);
};
