#pragma once
#include <iostream>
#include <string>
#include <memory>
using namespace std;
class Device
{
protected:
	int id = 0;
	string name;
	string manufacturer;
	bool status = false;
	bool connected = true;
public:

	Device(int id, string name, string manufacturer);

	virtual ~Device() {}

	int GetID();
	string GetName();
	string GetManufacturer();
	bool IsActive();
	void Activate();
	void Deactivate();
	bool CheckConnection();
	void SetConnection(bool value);
	
	void SetName(string newName);
	void SetManufacturer(string newManufacturer);

	virtual string GetType();
	virtual void ViewInfo();

	void TestInteractionEvent ();

	virtual void EditInteractive();
	virtual string CreatePath();
protected:
	virtual void InteractionEvent();


};

