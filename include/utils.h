// ============================================================================
//  utils.h  -  Shared constants, input validation and display helpers
//  Smart City Infrastructure System
// ============================================================================
#ifndef UTILS_H
#define UTILS_H

#include <string>

// Maximum records for the fixed-size (static) arrays.
// Roads, Facilities, Emergency Units and Requests use fixed arrays of this size.
// Utilities use a DYNAMIC array instead (see utilities.cpp).
const int MAX_RECORDS = 50;

// ---------- Input validation ----------
// Keeps asking until the user types a whole number between minVal and maxVal.
int readInt(const std::string& prompt, int minVal, int maxVal);

// Keeps asking until the user types a non-empty line of text.
std::string readLine(const std::string& prompt);

// Shows a numbered list of options and returns the option the user picked.
std::string readOption(const std::string& prompt, const std::string options[], int count);

// Asks a Y/N question. Returns true for Y.
bool readYesNo(const std::string& prompt);

// ---------- Display helpers ----------
void printHeader(const std::string& title);   // big "=====" banner
void printLine(char ch, int width);            // horizontal line
void pauseScreen();                            // "Press Enter to continue..."
std::string fit(const std::string& text, int width);   // cut long text for tables

// ---------- String helpers ----------
std::string toLower(std::string text);
bool containsIgnoreCase(const std::string& text, const std::string& key);

#endif
