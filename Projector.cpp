#include "Projector.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Input.h"

Projector::Projector(int id, string name, string manufacturer, string inputSource, int brightness)
    : Device(id, name, manufacturer) {
    this->inputSource = inputSource;
    this->brightness = brightness;
}

string Projector::GetType() { return "Projector"; }

void Projector::InteractionEvent() {
    inputSource = Input::ReadChoice("Set input source", { "VGA","HDMI","Wireless" });
    brightness = Input::ReadInt("Set brightness (0-100): ", 0, 100);
    cout << "Projector updated.\n";
}

void Projector::ViewInfo() {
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
        << ", Input=" << inputSource
        << ", Brightness=" << brightness << "\n";
}

void Projector::EditInteractive() {
    inputSource = Input::ReadChoice("New input source", { "VGA","HDMI","Wireless" });
    brightness = Input::ReadInt("New brightness (0-100): ", 0, 100);
}

string Projector::CreatePath() {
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
    return "DEVICE,Projector," + to_string(id) + "," + name + "," + manufacturer + "," +
        a + "," + c + "," + inputSource + "," + to_string(brightness);
}
