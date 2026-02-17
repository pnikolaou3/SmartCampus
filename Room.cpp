#include "Room.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

bool Room::Contains(int id) {
    for (int x : deviceIds) {
        if (x == id) return true;
    }
    return false;
}

bool Room::Add(int id) {
    if (Contains(id)) return false;
    deviceIds.push_back(id);
    return true;
}

bool Room::Remove(int id) {
    for (int i = 0; i < deviceIds.size(); i++) {
        if (deviceIds[i] == id) {
            deviceIds.erase(deviceIds.begin() + i);
            return true;
        }
    }
    return false;
}
