#include "Input.h"
#include <iostream>
#include <string>
#include <memory>
using namespace std;

string Input::ReadLine(string prompt, bool allowEmpty) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);

        if (allowEmpty || !line.empty()){
            return line;
        }
        cout << "Input cannot be empty.\n";
    }
}

int Input::ReadInt(string prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        int value;

        if (cin >> value) {
            
            if (value >= minValue && value <= maxValue){
                return value;
            }
            cout << "Value must be between " << minValue << " and " << maxValue << ".\n";
        }
        else {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

bool Input::ReadBool(string prompt){
    while (true){
        cout << prompt << " (1 = yes, 0 = no): ";
        int v;

        if (cin >> v) {
            cin.ignore(10000, '\n');
            if (v == 1) {
                return true;
            }
            if (v == 0){
                return false;
            }
        }
        else {
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Please enter 1 or 0.\n";
    }
}

string Input::ReadChoice(string prompt, vector<string> options) {
    while (true) {
        cout << prompt << endl;

        for (int i = 0; i < options.size(); ++i){
            cout << i + 1 << ". " << options[i] << endl;
        }

        cout << "Choice: ";

        int choice;
        if (cin >> choice) {
            cin.ignore(10000, '\n');
            if (choice >= 1 && choice <= (int)options.size()){
                return options[choice - 1];
            }
        }
        else {
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Invalid choice.\n";
    }
}
