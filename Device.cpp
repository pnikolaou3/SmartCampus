#include "Device.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

Device::Device(int id, string name, string manufacturer){
    this->id = id;
    this->name = name;
    this->manufacturer = manufacturer;
    status = false;    
    connected = true;    
}

int Device::GetID(){ 
    return id; 
}
string Device::GetName(){ 
    return name; 
}
string Device::GetManufacturer(){ 
    return manufacturer; 
}

void Device::SetName(string newName){ 
    name = newName; 
}
void Device::SetManufacturer(string newManufacturer){ 
    manufacturer = newManufacturer; 
}
bool Device::IsActive(){ 
    return status; 
}
void Device::Activate(){ 
    status = true; 
}
void Device::Deactivate(){ 
    status = false; 
}

bool Device::CheckConnection(){ 
    return connected; 
}
void Device::SetConnection(bool value){ 
    connected = value; 
}
string Device::GetType(){
    return "Device";
}

void Device::ViewInfo(){
    cout << "[Generic Device] ID=" << id << " Name=" << name << "\n";
}
void Device::InteractionEvent(){
    cout << "Generic device interaction.\n";
}

void Device::EditInteractive(){
    cout << "Generic edit.\n";
}

string Device::CreatePath(){
    return "DEVICE,Generic," + to_string(id) + "," + name + "," + manufacturer;
}
void Device::TestInteractionEvent(){
    if (!status){
        cout << " The device with id: " << id << " is inactive. Activate it first.\n";
        return;
    }
    InteractionEvent();
}