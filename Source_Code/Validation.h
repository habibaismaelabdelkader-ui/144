#pragma once
#include <iostream>
#include <string>
using namespace std;

int readInt(string msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && cin.peek() == '\n') {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int readId(string msg) {
    int x = readInt(msg);
    while (x <= 0) {
        cout << "ID must be a positive number!\n";
        x = readInt(msg);
    }
    return x;
}

double readDouble(string msg) {
    double x;
    while (true) {
        cout << msg;
        if (cin >> x && cin.peek() == '\n') {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string readText(string msg) {
    string s;
    while (true) {
        cout << msg;
        getline(cin, s);
        if (cin.eof()) exit(0);
        if (!s.empty()) return s;
        cout << "Input can't be empty!\n";
    }
}

string readName(string msg) {
    while (true) {
        string s = readText(msg);
        bool valid = false;
        for (char c : s) {
            if (isalpha((unsigned char)c)) {
                valid = true;
            }
            else if (c != ' ') {
                valid = false;
                break;
            }
        }
        if (valid) return s;
        cout << "Invalid name! Use letters only.\n";
    }
}

bool readYesNo(string msg) {
    while (true) {
        string s = readText(msg);
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "Please enter y or n.\n";
    }
}
