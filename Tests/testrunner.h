#ifndef TESTRUNNER_H
#define TESTRUNNER_H

#include <QString>
#include <vector>

struct TestResult {
    int id;
    QString description;
    bool passed;
    QString errorDetails;
};

class TestRunner {
public:
    static std::vector<TestResult> runAllTests();
};

#endif // TESTRUNNER_H
