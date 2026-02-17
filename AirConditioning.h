#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Device.h"

class AirConditioning : public Device {
    int targetTemperature;
public:
    AirConditioning(int id, string name, string manufacturer, int targetTemperature);

    string GetType() override;
    void ViewInfo() override;

protected:
    void InteractionEvent() override;

public:
    void EditInteractive() override;
    string CreatePath() override;
};
