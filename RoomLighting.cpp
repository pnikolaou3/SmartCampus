#include "RoomLighting.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Input.h"

RoomLighting::RoomLighting(int id, string name, string manufacturer, int brightness)
    : Device(id, name, manufacturer) {
    this->brightness = brightness;
}

string RoomLighting::GetType() { return "RoomLighting"; }

void RoomLighting::InteractionEvent() {
    brightness = Input::ReadInt("Set brightness (0-100): ", 0, 100);
    cout << "Lighting brightness set.\n";
}

void RoomLighting::ViewInfo() {
    string a, c;
    if (status) {
        a = "true";
    }
    else {
        a = "false";
    }
    if (connected) {
        c = "true";
    }
    else {
        c = "false";
    }
    cout << "[" << GetType() << "] ID=" << id
        << ", Name=" << name
        << ", Manufacturer=" << manufacturer
        << ", Active=" << a
        << ", Connected=" << c
        << ", Brightness=" << brightness << "\n";
}

void RoomLighting::EditInteractive() {
    brightness = Input::ReadInt("New brightness (0-100): ", 0, 100);
}

string RoomLighting::CreatePath() {
    string a, c;
    if (status) {
        a = "1";
    }
    else {
        a = "0";
    }
    if (connected) {
        c = "1";
    }
    else {
        c = "0";
    }
    return "DEVICE,RoomLighting," + to_string(id) + "," + name + "," + manufacturer + "," +
        a + "," + c + "," + to_string(brightness);
}
