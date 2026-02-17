#include "DoorLock.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Input.h"

DoorLock::DoorLock(int id, string name, string manufacturer, bool locked, string lastOpenedBy)
    : Device(id, name, manufacturer) {
    this->locked = locked;
    this->lastOpenedBy = lastOpenedBy;
}

string DoorLock::GetType() { 
    return "DoorLock"; 
}

void DoorLock::InteractionEvent(){
    string l;
    if (locked) {
        
        l = "true";
    }
    else {
        l = "false";
    }
    cout << "Door Lock status: " << l << "\n";
    bool newLocked = Input::ReadBool("Set locked? (1 yes / 0 no)");
    string user = Input::ReadLine("Username making change: ");

    locked = newLocked;
    lastOpenedBy = user;
    if (locked) {

        l = "true";
    }
    else {
        l = "false";
    }
    cout << "Door is now " << l << " (changed by " << lastOpenedBy << ")\n";
}

void DoorLock::ViewInfo() {
    string a, c,l;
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
    if (locked) {
        l = "true";
    }
    else {
        l = "false";
    }
    cout << "[" << GetType() << "] ID=" << id
        << ", Name=" << name
        << ", Manufacturer=" << manufacturer
        << ", Active=" << a
        << ", Connected=" << c
        << ", Locked=" << l
        << ", LastOpenedBy=" << lastOpenedBy << "\n";
}

void DoorLock::EditInteractive() {
    locked = Input::ReadBool("Locked? (1 yes / 0 no)");
    lastOpenedBy = Input::ReadLine("Last opened by: ");
}

string DoorLock::CreatePath() {
    string a, c, l;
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
    if (locked) {
        l = "1";
    }
    else {
        l = "0";
    }
    return "DEVICE,DoorLock," + to_string(id) + "," + name + "," + manufacturer + "," +
        a + "," + c + "," +
        l + "," + lastOpenedBy;
}
