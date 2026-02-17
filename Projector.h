#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;

#include "Device.h"

class Projector : public Device {
    string inputSource;
    int brightness;
public:
    Projector(int id, string name, string manufacturer, string inputSource, int brightness);

    string GetType() override;
    void ViewInfo() override;

protected:
    void InteractionEvent() override;

public:
    void EditInteractive() override;
    string CreatePath() override;
};

