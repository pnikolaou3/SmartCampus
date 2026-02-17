#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Device.h"

class RoomLighting : public Device {
    int brightness;
public:
    RoomLighting(int id, string name, string manufacturer, int brightness);

    string GetType() override;
    void ViewInfo() override;

protected:
    void InteractionEvent() override;

public:
    void EditInteractive() override;
    string CreatePath() override;
};
