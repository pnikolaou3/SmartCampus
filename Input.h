#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>
using namespace std;

class Input{
public:
	static string ReadLine(string prompt, bool allowEmpty = false);
	static int ReadInt(string prompt, int minValue, int maxValue);
	static bool ReadBool(string prompt);
	static string ReadChoice(string prompt, vector<string> options);

};