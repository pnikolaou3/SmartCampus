#include "DeviceManager.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include <fstream>
#include <vector>

#include "Input.h"          
#include "SecurityCamera.h"
#include "AirConditioning.h"
#include "Projector.h"
#include "RoomLighting.h"
#include "DoorLock.h"
vector<string> DeviceManager::SplitByComma(string line) {
    vector<string> parts;
    string current = "";

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];
        if (c == ',') {
            parts.push_back(current);
            current = "";
        }
        else {
            current += c;
        }
    }
    parts.push_back(current);
    return parts;
}

bool DeviceManager::HasDevice(int id) {
    return devices.find(id) != devices.end();
}

Device* DeviceManager::GetDevice(int id) {
    if (!HasDevice(id)) return nullptr;
    return devices[id].get();
}

int DeviceManager::AllocateId() {
    while (HasDevice(nextId)) nextId++;
    return nextId++;
}

bool DeviceManager::CreateRoom(string roomName) {
    if (roomName.empty()) return false;
    if (rooms.find(roomName) != rooms.end()) return false;
    rooms[roomName] = Room(roomName);
    return true;
}

void DeviceManager::ListRooms() {
    if (rooms.empty()) {
        cout << "No rooms.\n";
        return;
    }

    cout << "Rooms:\n";
    for (auto& kv : rooms) {
        string roomName = kv.first;
        cout << "- " << roomName << " (devices: " << kv.second.GetDeviceIds().size() << ")\n";
    }
}
static bool ToBool01(string s) {
    bool temp;
    if(s == "1" || s == "true" || s == "TRUE" || s == "True"){
        temp = true;
    }else{
        temp = false;
    }
    return temp;
}

string DeviceManager::FindDeviceRoom(int deviceId) {
    for (auto& kv : rooms) {
        if (kv.second.Contains(deviceId)) return kv.first;
    }
    return ""; // not found
}

bool DeviceManager::MoveDeviceToRoom(int deviceId, string roomName) {
    if (!HasDevice(deviceId)) return false;
    if (rooms.find(roomName) == rooms.end()) {
        rooms[roomName] = Room(roomName); // auto-create
    }

    string currentRoom = FindDeviceRoom(deviceId);
    if (!currentRoom.empty()) {
        rooms[currentRoom].Remove(deviceId);
    }
    rooms[roomName].Add(deviceId);
    return true;
}

bool DeviceManager::RemoveDeviceFromRoom(int deviceId, string roomName) {
    if (rooms.find(roomName) == rooms.end()) return false;
    return rooms[roomName].Remove(deviceId);
}

bool DeviceManager::AddDevice(unique_ptr<Device> d, string roomName) {
    if (!d) return false;

    int id = d->GetID();
    if (HasDevice(id)) {
        cout << "Error: Duplicate ID " << id << "\n";
        return false;
    }

    devices[id] = move(d);

    if (rooms.find(roomName) == rooms.end()) {
        rooms[roomName] = Room(roomName);
    }
    rooms[roomName].Add(id);

    // keep nextId safely above max
    if (id >= nextId) nextId = id + 1;

    return true;
}

bool DeviceManager::DeleteDevice(int id) {
    if (!HasDevice(id)) return false;

    // remove from any room
    string r = FindDeviceRoom(id);
    if (!r.empty()) rooms[r].Remove(id);

    devices.erase(id);
    return true;
}

void DeviceManager::ListAllDevices() {
    if (devices.empty()) {
        cout << "No devices.\n";
        return;
    }

    cout << "Devices:\n";
    for (auto& kv : devices) {
        int id = kv.first;
        Device* d = kv.second.get();
        string room = FindDeviceRoom(id);
        cout << "- ID=" << id << " Type=" << d->GetType()
            << " Name=" << d->GetName()
            << " Room=" << (room.empty() ? "(none)" : room)
            << " Active=" << (d->IsActive() ? "true" : "false")
            << " Connected=" << (d->CheckConnection() ? "true" : "false")
            << "\n";
    }
}

void DeviceManager::ActivateAll() {
    for (auto& kv : devices) kv.second->Activate();
}

void DeviceManager::DeactivateAll() {
    for (auto& kv : devices) kv.second->Deactivate();
}

void DeviceManager::InteractionAll() {
    for (auto& kv : devices) kv.second->TestInteractionEvent();
}

void DeviceManager::ViewAll() {
    for (auto& kv : devices) kv.second->ViewInfo();
}

void DeviceManager::ListConnected(bool connectedState) {
    bool any = false;
    for (auto& kv : devices) {
        Device* d = kv.second.get();
        if (d->CheckConnection() == connectedState) {
            any = true;
            cout << "ID=" << d->GetID() << " " << d->GetType() << " " << d->GetName() << "\n";
        }
    }
    if (!any) cout << "None.\n";
}

bool DeviceManager::ToggleConnection(int id) {
    Device* d = GetDevice(id);
    if (!d) return false;
    d->SetConnection(!d->CheckConnection());
    return true;
}

bool DeviceManager::ActivateRoom(string roomName) {
    if (rooms.find(roomName) == rooms.end()) return false;
    vector<int> ids = rooms[roomName].GetDeviceIds();
    for (int id : ids) {
        if (HasDevice(id)) devices[id]->Activate();
    }
    return true;
}

bool DeviceManager::DeactivateRoom(string roomName) {
    if (rooms.find(roomName) == rooms.end()) return false;
    vector<int> ids = rooms[roomName].GetDeviceIds();
    for (int id : ids) {
        if (HasDevice(id)) devices[id]->Deactivate();
    }
    return true;
}

bool DeviceManager::DuplicateRoom(string sourceRoom, string newRoom) {
    if (rooms.find(sourceRoom) == rooms.end()) return false;
    if (rooms.find(newRoom) != rooms.end()) return false;

    rooms[newRoom] = Room(newRoom);

    vector<int> ids = rooms[sourceRoom].GetDeviceIds();
    for (int oldId : ids) {
        if (!HasDevice(oldId)) continue;

        Device* oldDev = devices[oldId].get();

        
        string line = oldDev->CreatePath();
        vector<string> t = SplitByComma(line);

        
        if (t.size() < 7) continue;

        int newId = AllocateId();
        t[2] = to_string(newId);
        t[3] = oldDev->GetName() + "_copy";

        unique_ptr<Device> copy = CreateDeviceFromTokens(t);
        if (copy) {
            AddDevice(move(copy), newRoom);
        }
    }

    return true;
}

bool DeviceManager::LoadFromFile(string path) {
    ifstream in(path);
    if (!in.is_open()) {
        cout << "Could not open file: " << path << "\n";
        return false;
    }

    // clear current state
    devices.clear();
    rooms.clear();
    nextId = 1;

    string currentRoom = "";

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        vector<string> t = SplitByComma(line);
        if (t.empty()) continue;

        if (t[0] == "ROOM") {
            if (t.size() >= 2) {
                currentRoom = t[1];
                if (rooms.find(currentRoom) == rooms.end())
                    rooms[currentRoom] = Room(currentRoom);
            }
        }
        else if (t[0] == "DEVICE") {
            if (currentRoom.empty()) {
                // requirement: all devices must be in a room
                currentRoom = "DefaultRoom";
                if (rooms.find(currentRoom) == rooms.end())
                    rooms[currentRoom] = Room(currentRoom);
            }

            unique_ptr<Device> d = CreateDeviceFromTokens(t);
            if (d) {
                AddDevice(move(d), currentRoom);
            }
        }
    }

    cout << "Loaded from " << path << "\n";
    return true;
}

bool DeviceManager::SaveToFile(string path) {
    ofstream out(path);
    if (!out.is_open()) {
        cout << "Could not write file: " << path << "\n";
        return false;
    }

    // Write each room then its devices
    for (auto& rkv : rooms) {
        string roomName = rkv.first;
        out << "ROOM," << roomName << "\n";

        vector<int> ids = rkv.second.GetDeviceIds();
        for (int id : ids) {
            if (HasDevice(id)) {
                out << devices[id]->CreatePath() << "\n";
            }
        }
        out << "\n";
    }

    cout << "Saved to " << path << "\n";
    return true;
}
unique_ptr<Device> DeviceManager::CreateDeviceFromTokens(vector<string> t) {
    if (t.size() < 7) return nullptr;
    if (t[0] != "DEVICE") return nullptr;

    string type = t[1];
    int id = stoi(t[2]);
    string name = t[3];
    string manufacturer = t[4];
    bool status = ToBool01(t[5]);
    bool connected = ToBool01(t[6]);

    unique_ptr<Device> dev;

    if (type == "SecurityCamera") {
        dev = make_unique<SecurityCamera>(id, name, manufacturer, t[7], t[8]);
    }
    else if (type == "AirConditioning") {
        dev = make_unique<AirConditioning>(id, name, manufacturer, stoi(t[7]));
    }
    else if (type == "Projector") {
        dev = make_unique<Projector>(id, name, manufacturer, t[7], stoi(t[8]));
    }
    else if (type == "RoomLighting") {
        dev = make_unique<RoomLighting>(id, name, manufacturer, stoi(t[7]));
    }
    else if (type == "DoorLock") {
        dev = make_unique<DoorLock>(id, name, manufacturer, ToBool01(t[7]), t[8]);
    }
    else return nullptr;

    if (status) dev->Activate();
    else dev->Deactivate();

    dev->SetConnection(connected);
    return dev;
}

unique_ptr<Device> DeviceManager::CreateDeviceInteractive(int newId, string type) {
    string name = Input::ReadLine("Device name: ");
    string manufacturer = Input::ReadLine("Manufacturer: ");

    if (type == "SecurityCamera") {
        string quality = Input::ReadChoice("Camera quality", { "720p","1080p","4k" });
        string power = Input::ReadChoice("Power", { "Mains","Battery","Battery+Solar" });
        return make_unique<SecurityCamera>(newId, name, manufacturer, quality, power);
    }

    if (type == "AirConditioning") {
        int temp = Input::ReadInt("Target temperature (16-30): ", 16, 30);
        return make_unique<AirConditioning>(newId, name, manufacturer, temp);
    }

    if (type == "Projector") {
        string input = Input::ReadChoice("Input source", { "VGA","HDMI","Wireless" });
        int bright = Input::ReadInt("Brightness (0-100): ", 0, 100);
        return make_unique<Projector>(newId, name, manufacturer, input, bright);
    }

    if (type == "RoomLighting") {
        int bright = Input::ReadInt("Brightness (0-100): ", 0, 100);
        return make_unique<RoomLighting>(newId, name, manufacturer, bright);
    }

    if (type == "DoorLock") {
        bool locked = Input::ReadBool("Locked?");
        string lastBy = Input::ReadLine("Last opened by: ");
        return make_unique<DoorLock>(newId, name, manufacturer, locked, lastBy);
    }

    return nullptr;
}
void DeviceManager::Run() {
    while (true) {
        cout << "\n=== Smart Campus Menu ===\n";
        cout << "1. List all devices\n";
        cout << "2. Manage device by ID\n";
        cout << "3. Bulk actions (ALL devices)\n";
        cout << "4. Connection menu\n";
        cout << "5. Add device\n";
        cout << "6. Delete device\n";
        cout << "7. Rooms menu\n";
        cout << "8. Search device by ID\n";
        cout << "9. Load from file\n";
        cout << "10. Save to file\n";
        cout << "0. Exit\n";

        int choice = Input::ReadInt("Choice: ", 0, 10);

        if (choice == 0) break;

        if (choice == 1) {
            ListAllDevices();
        }
        else if (choice == 2) {
            int id = Input::ReadInt("Enter device ID: ", 1, 1000000);
            Device* d = GetDevice(id);
            if (!d) {
                cout << "Device not found.\n";
                continue;
            }

            while (true) {
                cout << "\n--- Manage Device ID " << id << " ---\n";
                cout << "1. Activate\n";
                cout << "2. Deactivate\n";
                cout << "3. InteractionEvent\n";
                cout << "4. ViewInfo\n";
                cout << "5. Toggle connection\n";
                cout << "6. Edit device\n";
                cout << "7. Move to room\n";
                cout << "0. Back\n";

                int c = Input::ReadInt("Choice: ", 0, 7);
                if (c == 0) break;

                if (c == 1) d->Activate();
                else if (c == 2) d->Deactivate();
                else if (c == 3) d->TestInteractionEvent();
                else if (c == 4) d->ViewInfo();
                else if (c == 5) {
                    d->SetConnection(!d->CheckConnection());
                    cout << "Connected=" << (d->CheckConnection() ? "true" : "false") << "\n";
                }
                else if (c == 6) {
                    // Edit common + device-specific
                    bool editName = Input::ReadBool("Edit name?");
                    if (editName) d->SetName(Input::ReadLine("New name: "));
                    bool editMan = Input::ReadBool("Edit manufacturer?");
                    if (editMan) d->SetManufacturer(Input::ReadLine("New manufacturer: "));
                    d->EditInteractive();
                }
                else if (c == 7) {
                    string roomName = Input::ReadLine("Move to room: ");
                    MoveDeviceToRoom(id, roomName);
                }
            }
        }
        else if (choice == 3) {
            cout << "\n--- Bulk Actions ---\n";
            cout << "1. Activate ALL\n";
            cout << "2. Deactivate ALL\n";
            cout << "3. InteractionEvent ALL\n";
            cout << "4. ViewInfo ALL\n";
            int c = Input::ReadInt("Choice: ", 1, 4);
            if (c == 1) ActivateAll();
            else if (c == 2) DeactivateAll();
            else if (c == 3) InteractionAll();
            else if (c == 4) ViewAll();
        }
        else if (choice == 4) {
            cout << "\n--- Connection Menu ---\n";
            cout << "1. List CONNECTED devices\n";
            cout << "2. List DISCONNECTED devices\n";
            cout << "3. Toggle connection by ID\n";
            int c = Input::ReadInt("Choice: ", 1, 3);
            if (c == 1) ListConnected(true);
            else if (c == 2) ListConnected(false);
            else if (c == 3) {
                int id = Input::ReadInt("Device ID: ", 1, 1000000);
                if (!ToggleConnection(id)) cout << "Device not found.\n";
            }
        }
        else if (choice == 5) {
            // Add device with Factory
            if (rooms.empty()) {
                cout << "No rooms exist. Creating DefaultRoom.\n";
                CreateRoom("DefaultRoom");
            }

            string roomName = Input::ReadLine("Add to room: ");
            if (rooms.find(roomName) == rooms.end()) {
                bool create = Input::ReadBool("Room does not exist. Create it?");
                if (create) CreateRoom(roomName);
                else {
                    cout << "Cancelled.\n";
                    continue;
                }
            }

            string type = Input::ReadChoice("Device type", {
                "SecurityCamera", "AirConditioning", "Projector", "RoomLighting", "DoorLock"
                });

            int newId = AllocateId();
            unique_ptr<Device> d = CreateDeviceInteractive(newId, type);
            if (!d) {
                cout << "Failed to create device.\n";
                continue;
            }
            AddDevice(move(d), roomName);
        }
        else if (choice == 6) {
            int id = Input::ReadInt("Enter device ID to delete: ", 1, 1000000);
            if (!DeleteDevice(id)) cout << "Device not found.\n";
            else cout << "Deleted.\n";
        }
        else if (choice == 7) {
            while (true) {
                cout << "\n=== Rooms Menu ===\n";
                cout << "1. List rooms\n";
                cout << "2. Create room\n";
                cout << "3. List devices in a room\n";
                cout << "4. Activate room\n";
                cout << "5. Deactivate room\n";
                cout << "6. Duplicate room\n";
                cout << "0. Back\n";

                int c = Input::ReadInt("Choice: ", 0, 6);
                if (c == 0) break;

                if (c == 1) {
                    ListRooms();
                }
                else if (c == 2) {
                    string rn = Input::ReadLine("Room name: ");
                    if (CreateRoom(rn)) cout << "Room created.\n";
                    else cout << "Could not create room.\n";
                }
                else if (c == 3) {
                    string rn = Input::ReadLine("Room name: ");
                    if (rooms.find(rn) == rooms.end()) {
                        cout << "Room not found.\n";
                        continue;
                    }
                    vector<int> ids = rooms[rn].GetDeviceIds();
                    cout << "Devices in " << rn << ":\n";
                    for (int id : ids) {
                        if (HasDevice(id)) {
                            cout << "- ID=" << id << " " << devices[id]->GetType()
                                << " " << devices[id]->GetName() << "\n";
                        }
                    }
                }
                else if (c == 4) {
                    string rn = Input::ReadLine("Room name: ");
                    if (!ActivateRoom(rn)) cout << "Room not found.\n";
                }
                else if (c == 5) {
                    string rn = Input::ReadLine("Room name: ");
                    if (!DeactivateRoom(rn)) cout << "Room not found.\n";
                }
                else if (c == 6) {
                    string src = Input::ReadLine("Source room: ");
                    string dst = Input::ReadLine("New room name: ");
                    if (!DuplicateRoom(src, dst)) cout << "Could not duplicate room.\n";
                    else cout << "Room duplicated.\n";
                }
            }
        }
        else if (choice == 8) {
            int id = Input::ReadInt("Search ID: ", 1, 1000000);
            Device* d = GetDevice(id);
            if (!d) cout << "Device not found.\n";
            else {
                cout << "Found:\n";
                d->ViewInfo();
                string room = FindDeviceRoom(id);
                cout << "Room: " << (room.empty() ? "(none)" : room) << "\n";
            }
        }
        else if (choice == 9) {
            string path = Input::ReadLine("File path to load: ");
            LoadFromFile(path);
        }
        else if (choice == 10) {
            string path = Input::ReadLine("File path to save: ");
            SaveToFile(path);
        }
    }
    
}
