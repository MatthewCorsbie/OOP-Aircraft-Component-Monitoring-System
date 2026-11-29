#pragma once

// A very small test framework.
//
// Each test has an ID, the requirement(s) it checks, a category
// (Normal / Boundary / Invalid / Robustness) and a description. Every check
// records the EXPECTED and ACTUAL value, so the runner can write the test
// results table (expected vs actual) needed for the report.

#include <exception>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

struct CheckResult {
    bool passed;
    std::string expression;
    std::string expected;
    std::string actual;
};

class TestContext {
public:
    template <typename Expected, typename Actual>
    void checkEqual(const Expected& expected, const Actual& actual, const std::string& expression) {
        std::ostringstream e;
        std::ostringstream a;
        e << expected;
        a << actual;
        results.push_back({expected == actual, expression, e.str(), a.str()});
    }

    void checkTrue(bool condition, const std::string& expression) {
        results.push_back({condition, expression, "true", condition ? "true" : "false"});
    }

    // Passes if the code throws an exception (i.e. the bad input was rejected).
    void checkThrows(const std::function<void()>& code, const std::string& expression) {
        try {
            code();
            results.push_back({false, expression, "rejected", "accepted (no exception)"});
        } catch (const std::exception& error) {
            results.push_back({true, expression, "rejected", std::string("rejected: ") + error.what()});
        }
    }

    std::vector<CheckResult> results;
};

struct TestCase {
    std::string id;
    std::string requirements;
    std::string category;
    std::string description;
    std::function<void(TestContext&)> body;
};

bool registerTest(const TestCase& test);

// Runs every test. With "--report <file>" it also writes a Markdown results table.
int runAllTests(int argc, char* argv[]);

#define TEST(name, requirements, category, description)                                                         \
    static void name(TestContext& t);                                                                           \
    [[maybe_unused]] static const bool name##_registered = registerTest({#name, requirements, category, description, name}); \
    static void name(TestContext& t)

#define CHECK_EQUAL(expected, actual) t.checkEqual((expected), (actual), #actual)
#define CHECK_TRUE(condition) t.checkTrue((condition), #condition)
#define CHECK_THROWS(statement) t.checkThrows([&] { statement; }, #statement)
