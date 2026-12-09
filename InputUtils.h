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

inline string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

// Reads one line; if input ends (Ctrl+Z / Ctrl+D or end of file) exit cleanly
// Optional UI adapter; console input remains the default.
inline string (*&inputProvider())(const string&) {
    static string (*provider)(const string&) = nullptr;
    return provider;
}
inline string readLine(const string& prompt) {
    if(inputProvider()) return trim(inputProvider()(prompt));
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput ended. Goodbye!\n";
        exit(0);
    }
    return trim(line);
}

inline int readInt(const string& prompt, int minV, int maxV) {
    while (true) {
        string s = readLine(prompt);
        bool ok = !s.empty() && s.size() <= 9;
        size_t i = (ok && (s[0] == '-' || s[0] == '+')) ? 1 : 0;
        if (i == s.size()) ok = false;
        for (; ok && i < s.size(); i++)
            if (!isdigit((unsigned char)s[i])) ok = false;
        if (!ok) {
            cout << "  [!] Invalid input. Please enter a whole number.\n";
            continue;
        }
        int v = atoi(s.c_str());
        if (v < minV || v > maxV) {
            cout << "  [!] Please enter a number between " << minV << " and " << maxV << ".\n";
            continue;
        }
        return v;
    }
}

inline double readDouble(const string& prompt, double minV, double maxV) {
    while (true) {
        string s = readLine(prompt);
        bool decimal = !s.empty();
        int dots = 0, digits = 0;
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] == '.') dots++;
            else if (s[i] >= '0' && s[i] <= '9') digits++;
            else decimal = false;
        }
        decimal = decimal && dots <= 1 && digits > 0;
        char* end = nullptr;
        double v = strtod(s.c_str(), &end);
        if (!decimal || *end != '\0' || !std::isfinite(v)) {
            cout << "  [!] Invalid input. Please enter a number (e.g. 95.5).\n";
            continue;
        }
        if (v < minV || v > maxV) {
            cout << "  [!] Please enter a value between " << minV << " and " << maxV << ".\n";
            continue;
        }
        return v;
    }
}

// The application uses English/ASCII input in both its console and Win32 UI.
inline bool englishLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}
inline bool validName(const string& s) {
    int letters = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (englishLetter(s[i])) letters++;
        else if (s[i] == ' ' || s[i] == '-' || s[i] == '\'') {
            if (i == 0 || i + 1 == s.size()) return false;
            if (s[i] != ' ' && (!englishLetter(s[i-1]) || !englishLetter(s[i+1]))) return false;
        } else return false;
    }
    return letters >= 2;
}
inline bool validDescription(const string& s) {
    bool hasLetter = false;
    for (size_t i = 0; i < s.size(); i++) {
        if (englishLetter(s[i])) hasLetter = true;
        else if ((unsigned char)s[i] < 32 || (unsigned char)s[i] > 126) return false;
    }
    return hasLetter;
}
inline string readName(const string& prompt, size_t maxLen = 40) {
    while (true) {
        string s = readLine(prompt);
        if (s.size() <= maxLen && validName(s)) return s;
        cout << "  [!] Invalid name. Use English letters, spaces, hyphens or apostrophes (2-40 characters).\n";
    }
}
inline string readText(const string& prompt, size_t maxLen) {
    while (true) {
        string s = readLine(prompt);
        if (s.size() > maxLen) cout << "  [!] Too long (max " << maxLen << " characters).\n";
        else if (!validDescription(s)) cout << "  [!] Enter descriptive English text containing at least one letter.\n";
        else return s;
    }
}
inline bool validPhone(const string& s) {
    bool international = !s.empty() && s[0] == '+';
    size_t start = international ? 1 : 0;
    for (size_t i = start; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    if (international) {
        if (s.size() < 9 || s.size() > 16 || s[1] == '0') return false;
        if (s.substr(0,3) == "+20") return s.size() == 13 && s[3] == '1' &&
            (s[4] == '0' || s[4] == '1' || s[4] == '2' || s[4] == '5');
        return true;
    }
    return s.size() == 11 && s[0] == '0' && s[1] == '1' &&
           (s[2] == '0' || s[2] == '1' || s[2] == '2' || s[2] == '5');
}
inline string readPhone(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (validPhone(s)) return s;
        cout << "  [!] Enter an Egyptian mobile (010/011/012/015, 11 digits) or + international mobile number.\n";
    }
}

inline bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

// Local calendar date; offset is used for the demo records.
inline string localDate(int offset = 0) {
    time_t now = time(nullptr);
    tm date = {};
#ifdef _WIN32
    localtime_s(&date, &now);
#else
    tm* current = localtime(&now);
    if (current) date = *current;
#endif
    date.tm_mday += offset;
    date.tm_isdst = -1;
    mktime(&date);
    char buf[16] = {};
    strftime(buf, sizeof(buf), "%Y-%m-%d", &date);
    return buf;
}
// Accepts a real calendar date, not earlier than today's local date.
inline string readDate(const string& prompt) {
    static const int daysIn[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    while (true) {
        string s = readLine(prompt);
        bool ok = s.size() == 10 && s[4] == '-' && s[7] == '-';
        for (int i = 0; ok && i < 10; i++)
            if (i != 4 && i != 7 && !isdigit((unsigned char)s[i])) ok = false;
        if (ok) {
            int y = atoi(s.substr(0, 4).c_str());
            int m = atoi(s.substr(5, 2).c_str());
            int d = atoi(s.substr(8, 2).c_str());
            int maxD = (m >= 1 && m <= 12) ? daysIn[m - 1] + ((m == 2 && isLeap(y)) ? 1 : 0) : 0;
            ok = y >= 2024 && y <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= maxD;
        }
        if (ok && s < localDate()) { cout << "  [!] Due date cannot be in the past.\n"; continue; }
        if (ok) return s;
        cout << "  [!] Invalid date. Use format YYYY-MM-DD (e.g. 2026-12-15).\n";
    }
}

inline bool readYesNo(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "  [!] Please type y or n.\n";
    }
}

#endif
