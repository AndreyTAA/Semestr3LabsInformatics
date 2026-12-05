#ifndef CSVHANDLER_H
#define CSVHANDLER_H

#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include "DataStructures/ArraySequence.h"
#include "Core/Person.h"

class CSVHandler {
public:

    static void savePersonsToCSV(const std::string& filename, const ArraySequence<Person>& persons, char delimiter = ',') {
        std::ofstream file(filename);
        if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл для записи");

        file << "LastName" << delimiter << "FirstName" << delimiter << "MiddleName" << delimiter << "Age" << delimiter << "Salary\n";
        for (const auto& p : persons) {
            file << p.getLastName() << delimiter
                 << p.getFirstName() << delimiter
                 << p.getMiddleName() << delimiter
                 << p.getAge() << delimiter
                 << p.getSalary() << "\n";
        }
        file.close();
    }


    static ArraySequence<Person> loadPersonsFromCSV(const std::string& filename, char delimiter = ',') {
        ArraySequence<Person> persons;
        std::ifstream file(filename);
        if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл для чтения");

        std::string line;
        std::getline(file, line);
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string lastName, firstName, middleName, ageStr, salaryStr;

            std::getline(ss, lastName, delimiter);
            std::getline(ss, firstName, delimiter);
            std::getline(ss, middleName, delimiter);
            std::getline(ss, ageStr, delimiter);
            std::getline(ss, salaryStr, delimiter);


            if (!lastName.empty()) {
                int age = ageStr.empty() ? 0 : std::stoi(ageStr);
                double salary = salaryStr.empty() ? 0.0 : std::stod(salaryStr);
                persons.Append(Person(lastName, firstName, middleName, age, salary));
            }
        }
        file.close();
        return persons;
    }
};

#endif // CSVHANDLER_H
