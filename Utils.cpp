#include "Utils.h"
#include <iostream>
#include <cmath>
#include <cstdlib>

namespace Utils {

    std::string trim(const std::string& text) {
        int len = static_cast<int>(text.length());
        int start = 0;
        while (start < len && (text[start] == ' ' || text[start] == '\t' ||
               text[start] == '\r' || text[start] == '\n')) {
            start++;
        }

        int end = len - 1;
        while (end >= start && (text[end] == ' ' || text[end] == '\t' ||
               text[end] == '\r' || text[end] == '\n')) {
            end--;
        }

        if (start > end) {
            return "";
        }
        return text.substr(start, end - start + 1);
    }

    bool isValidInt(const std::string& text) {
        std::string cleaned = trim(text);
        int len = static_cast<int>(cleaned.length());
        if (len == 0) {
            return false;
        }

        int i = 0;
        if (cleaned[0] == '+' || cleaned[0] == '-') {
            if (len == 1) {
                return false; // Only a sign with no digits
            }
            i = 1;
        }

        long long value = 0;
        bool isNegative = (cleaned[0] == '-');
        for (; i < len; i++) {
            if (cleaned[i] < '0' || cleaned[i] > '9') {
                return false;
            }
            value = value * 10 + (cleaned[i] - '0');
            if (!isNegative && value > 2147483647LL) {
                return false;
            }
            if (isNegative && value > 2147483648LL) {
                return false;
            }
        }
        return true;
    }

    bool isValidDouble(const std::string& text) {
        std::string cleaned = trim(text);
        int len = static_cast<int>(cleaned.length());
        if (len == 0) {
            return false;
        }

        int i = 0;
        if (cleaned[0] == '+' || cleaned[0] == '-') {
            if (len == 1) {
                return false;
            }
            i = 1;
        }

        bool hasDigit = false;
        bool hasDecimalPoint = false;

        for (; i < len; i++) {
            char c = cleaned[i];
            if (c >= '0' && c <= '9') {
                hasDigit = true;
            } else if (c == '.' && !hasDecimalPoint) {
                hasDecimalPoint = true;
            } else {
                return false;
            }
        }
        return hasDigit;
    }

    int toInt(const std::string& text) {
        std::string cleaned = trim(text);
        return std::atoi(cleaned.c_str());
    }

    double toDouble(const std::string& text) {
        std::string cleaned = trim(text);
        return std::atof(cleaned.c_str());
    }

    std::string formatDouble(double value, int decimals) {
        if (decimals < 0) {
            decimals = 0;
        }

        bool isNegative = (value < 0.0);
        if (isNegative) {
            value = -value;
        }

        // Round the value to the requested number of decimal places
        double factor = std::pow(10.0, decimals);
        long long scaled = static_cast<long long>(std::round(value * factor));

        if (scaled == 0) {
            isNegative = false; // Avoid printing "-0.00"
        }

        long long intDivisor = static_cast<long long>(std::round(factor));
        long long wholePart = scaled / intDivisor;
        long long fracPart = scaled % intDivisor;

        std::string result = "";
        if (isNegative) {
            result += "-";
        }
        result += std::to_string(wholePart);

        if (decimals > 0) {
            result += ".";
            std::string fracStr = std::to_string(fracPart);
            // Pad leading zeros if fracPart is smaller than 10^(decimals-1)
            while (static_cast<int>(fracStr.length()) < decimals) {
                fracStr = "0" + fracStr;
            }
            result += fracStr;
        }

        return result;
    }

    std::string formatColumn(const std::string& text, int width, bool alignRight) {
        if (width <= 0) {
            return "";
        }

        int len = static_cast<int>(text.length());
        if (len > width) {
            if (width >= 4) {
                return text.substr(0, width - 3) + "...";
            }
            return text.substr(0, width);
        }

        int padding = width - len;
        std::string spaces = "";
        for (int i = 0; i < padding; i++) {
            spaces += ' ';
        }

        if (alignRight) {
            return spaces + text;
        }
        return text + spaces;
    }

    void printSeparator(char ch, int width) {
        std::string line = "";
        for (int i = 0; i < width; i++) {
            line += ch;
        }
        std::cout << line << "\n";
    }

} // namespace Utils
