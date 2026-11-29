#include "XmlDataProvider.h"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <map>
#include <regex>
#include <sstream>
#include <stdexcept>

#include "Engine.h"
#include "LandingGear.h"
#include "Validation.h"

namespace {

using Attributes = std::map<std::string, std::string>;

const std::size_t MAX_FILE_SIZE = 1024 * 1024;  // 1 MB (PERF-03)

int lineNumberAt(const std::string& text, std::size_t position) {
    return 1 + static_cast<int>(std::count(text.begin(), text.begin() + static_cast<std::ptrdiff_t>(position), '\n'));
}

// Reads name="value" pairs from the inside of a tag.
Attributes readAttributes(const std::string& tag) {
    static const std::regex pattern(R"re((\w+)\s*=\s*"([^"]*)")re");
    Attributes attributes;
    for (auto it = std::sregex_iterator(tag.begin(), tag.end(), pattern); it != std::sregex_iterator(); ++it) {
        const std::string name = (*it)[1];
        if (attributes.count(name) > 0) {
            throw std::invalid_argument("attribute '" + name + "' appears twice");
        }
        attributes[name] = (*it)[2];
    }
    return attributes;
}

std::string required(const Attributes& attributes, const std::string& name) {
    const auto it = attributes.find(name);
    if (it == attributes.end()) {
        throw std::invalid_argument("missing attribute '" + name + "'");
    }
    return it->second;
}

// Rejects misspelled or unknown attribute names, so a typo is not silently ignored.
void checkOnlyAllowed(const Attributes& attributes, const std::vector<std::string>& allowed) {
    for (const auto& entry : attributes) {
        if (std::find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw std::invalid_argument("unknown attribute '" + entry.first + "'");
        }
    }
}

int countPresent(const Attributes& attributes, const std::vector<std::string>& names) {
    int present = 0;
    for (const auto& name : names) {
        present += static_cast<int>(attributes.count(name));
    }
    return present;
}

std::unique_ptr<Component> makeEngine(const Attributes& a) {
    const std::vector<std::string> readings = {"egt", "oilPressure", "vibration"};
    checkOnlyAllowed(a, {"id", "name", "interval", "hoursSince", "egt", "oilPressure", "vibration"});
    auto engine = std::make_unique<Engine>(required(a, "id"), required(a, "name"), parseNumber(required(a, "interval")),
                                           parseNumber(required(a, "hoursSince")));
    const int present = countPresent(a, readings);
    if (present == 3) {
        engine->updateReadings(parseNumber(a.at("egt")), parseNumber(a.at("oilPressure")),
                               parseNumber(a.at("vibration")));
    } else if (present != 0) {
        throw std::invalid_argument("egt, oilPressure and vibration must be given together");
    }
    return engine;
}

std::unique_ptr<Component> makeLandingGear(const Attributes& a) {
    const std::vector<std::string> readings = {"brakeWear", "tyrePressure"};
    checkOnlyAllowed(a, {"id", "name", "interval", "hoursSince", "cycleLimit", "cycles", "brakeWear", "tyrePressure"});
    auto gear = std::make_unique<LandingGear>(required(a, "id"), required(a, "name"),
                                              parseNumber(required(a, "interval")),
                                              parseNumber(required(a, "hoursSince")),
                                              parseWholeNumber(required(a, "cycleLimit")),
                                              parseWholeNumber(required(a, "cycles")));
    const int present = countPresent(a, readings);
    if (present == 2) {
        gear->updateReadings(parseNumber(a.at("brakeWear")), parseNumber(a.at("tyrePressure")));
    } else if (present != 0) {
        throw std::invalid_argument("brakeWear and tyrePressure must be given together");
    }
    return gear;
}

}  // namespace

std::vector<std::unique_ptr<Component>> XmlDataProvider::loadComponents() {
    std::ifstream file(filename_, std::ios::binary);
    if (!file) {
        throw std::runtime_error("cannot open file '" + filename_ + "'");
    }
    std::ostringstream buffer;
    buffer << file.rdbuf();
    const std::string text = buffer.str();
    if (text.size() > MAX_FILE_SIZE) {
        throw std::runtime_error("file is larger than 1 MB");
    }
    return parseXml(text);
}

std::vector<std::unique_ptr<Component>> XmlDataProvider::parseXml(const std::string& text) {
    std::vector<std::unique_ptr<Component>> components;
    bool foundStart = false;  // <components>
    bool foundEnd = false;    // </components>
    std::size_t pos = 0;

    while ((pos = text.find('<', pos)) != std::string::npos) {
        const std::string where = "line " + std::to_string(lineNumberAt(text, pos)) + ": ";

        if (text.compare(pos, 4, "<!--") == 0) {  // skip comments
            const std::size_t commentEnd = text.find("-->", pos);
            if (commentEnd == std::string::npos) {
                throw std::runtime_error(where + "comment is not closed");
            }
            pos = commentEnd + 3;
            continue;
        }

        const std::size_t tagEnd = text.find('>', pos);
        if (tagEnd == std::string::npos) {
            throw std::runtime_error(where + "tag is not closed with '>'");
        }
        const std::string tag = text.substr(pos + 1, tagEnd - pos - 1);
        pos = tagEnd + 1;

        if (!tag.empty() && tag[0] == '?') {
            continue;  // the <?xml ... ?> declaration
        }
        if (!tag.empty() && tag[0] == '!') {
            // Blocks DOCTYPE/ENTITY tricks such as "billion laughs" (SAF-07).
            throw std::runtime_error(where + "<!DOCTYPE>, <!ENTITY> and CDATA are not allowed");
        }

        // The name ends at the first space or '/'. Start looking at position 1 so
        // that the '/' at the START of a closing tag such as </components> is
        // kept as part of the name (defect DEF-01).
        const std::string name = tag.substr(0, tag.find_first_of(" \t\r\n/", 1));
        if (foundEnd) {
            throw std::runtime_error(where + "nothing is allowed after </components>");
        }
        if (name == "components") {
            foundStart = true;
            foundEnd = (tag.back() == '/');  // <components/> is an empty, complete list
        } else if (name == "/components") {
            foundEnd = true;
        } else if (name == "engine" || name == "landingGear") {
            if (tag.back() != '/') {
                throw std::runtime_error(where + "<" + name + "> must end with '/>'");
            }
            try {
                const Attributes attributes = readAttributes(tag);
                components.push_back(name == "engine" ? makeEngine(attributes) : makeLandingGear(attributes));
            } catch (const std::invalid_argument& error) {
                throw std::runtime_error(where + name + ": " + error.what());
            }
        } else {
            throw std::runtime_error(where + "unknown element <" + name + ">");
        }
    }

    if (!foundStart) {
        throw std::runtime_error("no <components> element found");
    }
    // A missing end tag means the file may have been cut off part-way through,
    // so some components could be missing. Reject it (DEF-02, SAF-06).
    if (!foundEnd) {
        throw std::runtime_error("file is incomplete: </components> not found");
    }
    return components;
}
