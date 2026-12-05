//
// Created by tereh on 13.10.2026.
//

#ifndef LABA1_TREEEXCEPTIONS_H
#define LABA1_TREEEXCEPTIONS_H
#include <exception>
#include <string>
class TreeEmptyException: public std::exception{
private:
    std::string message_;
public:
    TreeEmptyException(std::string message): message_(message){}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

class NodeNotFoundException: public std::exception{
private:
    std::string message_;
public:
    NodeNotFoundException(std::string message): message_(message){}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

class InvalidPathException: public std::exception{
private:
    std::string message_;
public:
    InvalidPathException(std::string message): message_(message){}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

class InvalidFormatException: public std::exception{
private:
    std::string message_;
public:
    InvalidFormatException(std::string message): message_(message){}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

#endif //LABA1_TREEEXCEPTIONS_H