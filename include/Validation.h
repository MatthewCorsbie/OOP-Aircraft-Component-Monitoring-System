#pragma once

#include <string>

// Small helper functions used to check and convert input values.
// Each one throws std::invalid_argument with a clear message if the value is bad.

// Throws if value is NaN/infinite or outside [min, max]  (DAT-01, SAF-03)
void requireInRange(double value, double min, double max, const std::string& what);

// Converts text such as "12.5" to a number. The WHOLE text must be a number,
// so "12abc" and "12,5" are rejected (DAT-04).
double parseNumber(const std::string& text);

// Converts text such as "42" to a whole number (no decimals, no sign).
int parseWholeNumber(const std::string& text);

// Removes spaces, tabs and line-ending characters from both ends of the text.
std::string trim(const std::string& text);
