#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <ostream>
#include <tuple>

class Person {
private:
    std::string lastName_;
    std::string firstName_;
    std::string middleName_;
    int age_;
    double salary_;

public:
    Person() : age_(0), salary_(0) {}

    Person(const std::string& lastName, const std::string& firstName, const std::string& middleName, int age, double salary)
        : lastName_(lastName), firstName_(firstName), middleName_(middleName), age_(age), salary_(salary) {}

    std::string getLastName() const { return lastName_; }
    std::string getFirstName() const { return firstName_; }
    std::string getMiddleName() const { return middleName_; }
    int getAge() const { return age_; }
    double getSalary() const { return salary_; }


    std::string getFullName() const {
        return lastName_ + " " + firstName_ + " " + middleName_;
    }


    bool operator<(const Person& other) const {

        return std::tie(lastName_, firstName_, middleName_, age_) <
               std::tie(other.lastName_, other.firstName_, other.middleName_, other.age_);
    }

    bool operator==(const Person& other) const {
        return lastName_ == other.lastName_ &&
               firstName_ == other.firstName_ &&
               middleName_ == other.middleName_ &&
               age_ == other.age_;
    }


    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << p.lastName_ << " " << p.firstName_ << " " << p.middleName_;
        return os;
    }
};

#endif // PERSON_H
