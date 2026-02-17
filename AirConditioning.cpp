#include "AirConditioning.h"
#include <iostream>
#include <string>
#include <memory>
#include "Input.h"
using namespace std;



AirConditioning::AirConditioning(int id, string name, string manufacturer, int targetTemperature) : Device(id, name, manufacturer) {
    this->targetTemperature = targetTemperature;
}

string AirConditioning::GetType(){ 
    return "AirConditioning"; 
}

void AirConditioning::InteractionEvent() {
    targetTemperature = Input::ReadInt("Set target temperature (16-30): ", 16, 30);
    cout << "Target temperature set to " << targetTemperature << "C\n";
}

void AirConditioning::ViewInfo() {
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
        << ", TargetTemp=" << targetTemperature << "\n";
}

void AirConditioning::EditInteractive() {
    targetTemperature = Input::ReadInt("New target temperature (16-30): ", 16, 30);
}

string AirConditioning::CreatePath() {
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
    return "DEVICE,AirConditioning," + to_string(id) + "," + name + "," + manufacturer + "," +
        a + "," + c + "," + to_string(targetTemperature);
}
