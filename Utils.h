#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Utils {

    // Removes leading and trailing whitespace (spaces, tabs, newlines)
    std::string trim(const std::string& text);

    // Checks if a string represents a valid integer (optional leading +/-)
    bool isValidInt(const std::string& text);

    // Checks if a string represents a valid decimal number (optional leading +/-)
    bool isValidDouble(const std::string& text);

    // Converts a validated string to int or double
    int toInt(const std::string& text);
    double toDouble(const std::string& text);

    // Formats a floating-point number to fixed decimal places without <iomanip>
    std::string formatDouble(double value, int decimals = 2);

    // Pads or truncates text to a fixed console column width without <iomanip>
    std::string formatColumn(const std::string& text, int width, bool alignRight = false);

    // Prints a horizontal divider line to the console
    void printSeparator(char ch = '-', int width = 72);

} // namespace Utils

#endif
