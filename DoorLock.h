#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Device.h"

class DoorLock : public Device {
    bool locked;
    string lastOpenedBy;
public:
    DoorLock(int id, string name, string manufacturer, bool locked, string lastOpenedBy);

    string GetType() override;
    void ViewInfo() override;

protected:
    void InteractionEvent() override;

public:
    void EditInteractive() override;
    string CreatePath() override;
};
