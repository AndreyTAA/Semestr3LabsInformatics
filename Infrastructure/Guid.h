#ifndef GUID_H
#define GUID_H

#include <string>
#include <random>
#include <sstream>
#include <iomanip>
#include <functional>

class GUID {
private:
    std::string value_;

public:

    GUID() : value_(generate()) {}


    GUID(const std::string& value) : value_(value) {}


    static std::string generate() {
        static std::random_device rd;
        static std::mt19937_64 gen(rd());
        static std::uniform_int_distribution<> dis(0, 15);
        static std::uniform_int_distribution<> dis2(8, 11);

        std::stringstream ss;
        ss << std::hex;


        for (int i = 0; i < 8; i++) ss << dis(gen);
        ss << "-";

        for (int i = 0; i < 4; i++) ss << dis(gen);
        ss << "-4";

        for (int i = 0; i < 3; i++) ss << dis(gen);
        ss << "-";

        ss << dis2(gen);
        for (int i = 0; i < 3; i++) ss << dis(gen);
        ss << "-";

        for (int i = 0; i < 12; i++) ss << dis(gen);

        return ss.str();
    }

    const std::string& toString() const { return value_; }


    bool operator==(const GUID& other) const { return value_ == other.value_; }
    bool operator!=(const GUID& other) const { return value_ != other.value_; }
    bool operator<(const GUID& other) const { return value_ < other.value_; }
};




#endif // GUID_H
