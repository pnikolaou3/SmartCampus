#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Device.h"

class SecurityCamera : public Device {
    string quality;
    string power;
public:
    SecurityCamera(int id, string name, string manufacturer, string quality, string power);

    string GetType() override;
    void ViewInfo() override;

protected:
    void InteractionEvent() override;

public:
    void EditInteractive() override;
    string CreatePath() override;
};
