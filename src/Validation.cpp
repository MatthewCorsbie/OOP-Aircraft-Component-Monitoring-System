#include "Validation.h"

#include <cctype>
#include <cmath>
#include <sstream>
#include <stdexcept>

namespace {

std::string formatNumber(double value) {
    std::ostringstream out;
    out << value;
    return out.str();
}

}  // namespace

void requireInRange(double value, double min, double max, const std::string& what) {
    // NaN fails every comparison, so it must be rejected explicitly.
    if (!std::isfinite(value) || value < min || value > max) {
        throw std::invalid_argument(what + " must be between " + formatNumber(min) + " and " +
                                    formatNumber(max) + " (got " + formatNumber(value) + ")");
    }
}

std::string trim(const std::string& text) {
    const std::string spaces = " \t\r\n";
    const auto first = text.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

double parseNumber(const std::string& text) {
    const std::string cleaned = trim(text);
    std::istringstream in(cleaned);
    in.imbue(std::locale::classic());  // always use '.' as the decimal point
    double value = 0.0;
    in >> value;
    // Fail if nothing was read, or if anything is left over (e.g. "12abc").
    if (cleaned.empty() || in.fail() || !in.eof()) {
        throw std::invalid_argument("'" + cleaned + "' is not a valid number");
    }
    return value;
}

int parseWholeNumber(const std::string& text) {
    const std::string cleaned = trim(text);
    if (cleaned.empty() || cleaned.size() > 9) {
        throw std::invalid_argument("'" + cleaned + "' is not a valid whole number");
    }
    for (const char c : cleaned) {
        if (std::isdigit(static_cast<unsigned char>(c)) == 0) {
            throw std::invalid_argument("'" + cleaned + "' is not a valid whole number");
        }
    }
    return std::stoi(cleaned);
}
