#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include <unordered_map>
#include <vector>

#include "Room.h"
#include "Device.h"

class DeviceManager {
    unordered_map<int, unique_ptr<Device>> devices;
    unordered_map<string, Room> rooms;
    int nextId = 1;

public:
    
    // Program entry
    void Run();

    // ID allocation
    int AllocateId();

    // Rooms
    bool CreateRoom(string roomName);
    void ListRooms();
    string FindDeviceRoom(int deviceId);
    bool MoveDeviceToRoom(int deviceId, string roomName);
    bool RemoveDeviceFromRoom(int deviceId, string roomName);
    bool ActivateRoom(string roomName);
    bool DeactivateRoom(string roomName);
    bool DuplicateRoom(string sourceRoom, string newRoom);

    // Devices
    bool HasDevice(int id);
    Device* GetDevice(int id);

    bool AddDevice(unique_ptr<Device> d, string roomName);
    bool DeleteDevice(int id);

    void ListAllDevices();
    void ActivateAll();
    void DeactivateAll();
    void InteractionAll();
    void ViewAll();

    void ListConnected(bool connectedState);
    bool ToggleConnection(int id);

    // File IO
    bool LoadFromFile(string path);
    bool SaveToFile(string path);

private:
    
    vector<string> SplitByComma(string line);
    unique_ptr<Device> CreateDeviceInteractive(int newId, string type);
    unique_ptr<Device> CreateDeviceFromTokens(vector<string> t);
};
