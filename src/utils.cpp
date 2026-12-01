// ============================================================================
//  utils.cpp  -  Input validation and display helpers
// ============================================================================
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "../include/utils.h"

using namespace std;

// If the input stream closes (Ctrl+Z / Ctrl+D, or end of a test file),
// leave the program cleanly instead of looping forever.
static void checkEndOfInput()
{
    if (cin.eof())
    {
        cout << "\n\nInput ended. Closing the system...\n";
        exit(0);   // memory is still released by the atexit() handler in main.cpp
    }
}

int readInt(const string& prompt, int minVal, int maxVal)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        checkEndOfInput();

        if (cin.fail())                       // user typed letters/symbols
        {
            cin.clear();                      // reset the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');   // throw away bad input
            cout << "   [!] Invalid input. Please enter a whole number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');       // remove leftover Enter

        if (value < minVal || value > maxVal)
        {
            cout << "   [!] Out of range. Enter a number from "
                 << minVal << " to " << maxVal << ".\n";
            continue;
        }
        return value;
    }
}

string readLine(const string& prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        getline(cin, text);
        checkEndOfInput();

        // trim spaces at both ends
        size_t start = text.find_first_not_of(" \t\r");
        size_t end = text.find_last_not_of(" \t\r");
        if (start == string::npos)
        {
            cout << "   [!] This field cannot be empty.\n";
            continue;
        }
        return text.substr(start, end - start + 1);
    }
}

string readOption(const string& prompt, const string options[], int count)
{
    cout << prompt << "\n";
    for (int i = 0; i < count; i++)
        cout << "      [" << (i + 1) << "] " << options[i] << "\n";
    int choice = readInt("   Choose (1-" + to_string(count) + "): ", 1, count);
    return options[choice - 1];
}

bool readYesNo(const string& prompt)
{
    while (true)
    {
        string answer = readLine(prompt + " (Y/N): ");
        if (answer == "Y" || answer == "y") return true;
        if (answer == "N" || answer == "n") return false;
        cout << "   [!] Please type Y or N.\n";
    }
}

void printLine(char ch, int width)
{
    for (int i = 0; i < width; i++)
        cout << ch;
    cout << "\n";
}

void printHeader(const string& title)
{
    cout << "\n";
    printLine('=', 60);
    int pad = (60 - (int)title.length()) / 2;
    if (pad < 0) pad = 0;
    cout << string(pad, ' ') << title << "\n";
    printLine('=', 60);
}

void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
    checkEndOfInput();
}

string fit(const string& text, int width)
{
    if ((int)text.length() <= width)
        return text;
    return text.substr(0, width - 2) + "..";
}

string toLower(string text)
{
    for (size_t i = 0; i < text.length(); i++)
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] - 'A' + 'a';
    return text;
}

bool containsIgnoreCase(const string& text, const string& key)
{
    return toLower(text).find(toLower(key)) != string::npos;
}
