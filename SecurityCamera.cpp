#include "SecurityCamera.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Input.h"

SecurityCamera::SecurityCamera(int id, string name, string manufacturer, string quality, string power)
    : Device(id, name, manufacturer) {
    this->quality = quality;
    this->power = power;
}

string SecurityCamera::GetType() { 
    return "SecurityCamera"; 
}

void SecurityCamera::InteractionEvent() {
    cout << "Now viewing camera: " << name << "\n";
}

void SecurityCamera::ViewInfo() {
    string a,c;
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
        << ", Quality=" << quality
        << ", Power=" << power << "\n";
}

void SecurityCamera::EditInteractive() {
    quality = Input::ReadChoice("Camera quality", { "720p","1080p","4k" });
    power = Input::ReadChoice("Power", { "Mains","Battery","Battery+Solar" });
}

string SecurityCamera::CreatePath() {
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
    return "DEVICE,SecurityCamera," + to_string(id) + "," + name + "," + manufacturer + "," +
        a + "," + c + "," + quality + "," + power;
}
