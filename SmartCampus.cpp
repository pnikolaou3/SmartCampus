#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "RoomLighting.h"
#include "SecurityCamera.h"
#include "AirConditioning.h"
#include "Projector.h"
#include "DoorLock.h"
#include "DeviceManager.h"
int main() {
    DeviceManager manager;
    manager.Run();
    return 0;
}
