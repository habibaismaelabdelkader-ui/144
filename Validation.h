#pragma once
#include "Models.h"
#include <sstream>
#include <cctype>
#include <cstdlib>

int readInt(string msg) {
    while (true) {
        cout << msg;
        string line;
        if (!getline(cin, line)) exit(0);
        istringstream input(line);
        int x;
        if (input >> x) {
            input >> ws;
            if (input.eof()) return x;
        }
        cout << "Enter a valid integer.\n";
    }
}
int readId(string msg) {
    int x = readInt(msg);
    while (x <= 0) {
        cout << "Enter a positive number.\n";
        x = readInt(msg);
    }
    return x;
}
double readDouble(string msg) {
    while (true) {
        cout << msg;
        string line;
        if (!getline(cin, line)) exit(0);
        istringstream input(line);
        double x;
        if (input >> x) {
            input >> ws;
            if (input.eof() && x >= 0) return x;
        }
        cout << "Enter a valid non-negative price.\n";
    }
}
string readName(string msg) {
    while (true) {
        cout << msg;
        string s;
        if (!getline(cin, s)) exit(0);
        bool valid = true, letter = false;
        for (unsigned char c : s) {
            if (isalpha(c)) letter = true;
            else if (c != ' ') valid = false;
        }
        if (valid && letter) return s;
        cout << "Use letters only.\n";
    }
}
bool readYesNo(string msg) {
    while (true) {
        cout << msg;
        string s;
        if (!getline(cin, s)) exit(0);
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "Enter y or n.\n";
    }
}
