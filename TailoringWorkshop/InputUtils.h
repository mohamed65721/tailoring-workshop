// ============================================================
//  InputUtils.h  -  Safe input functions (validation)
//  Every read loops until the user gives valid data, so wrong
//  input (letters instead of numbers, empty text, bad dates)
//  never crashes or terminates the program.
// ============================================================
#ifndef INPUTUTILS_H
#define INPUTUTILS_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <ctime>
#include <sstream>
using namespace std;

string trim(const string& s);

// Reads one line; if input ends (Ctrl+Z / Ctrl+D or end of file) exit cleanly
string readLine(const string& prompt);

// Shared numeric bounds check for integers and decimals.
bool inRange(double value, double minimum, double maximum);

int readInt(const string& prompt, int minV, int maxV);

double readDouble(const string& prompt, double minV, double maxV);

// The application uses English/ASCII input in its console.
bool englishLetter(char c);
bool validName(const string& s);
bool validDescription(const string& s);
string readName(const string& prompt, size_t maxLen = 40);
string readText(const string& prompt, size_t maxLen);
bool validPhone(const string& s);
string readPhone(const string& prompt);

bool isLeap(int y);

// Local calendar date; offset is used for the demo records.
string localDate(int offset = 0);
// Accepts a real calendar date, not earlier than today's local date.
string readDate(const string& prompt);

bool readYesNo(const string& prompt);

#endif
