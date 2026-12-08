//
// Created by Andrei on 08-Dec-26.
//

#ifndef OOP_EXCEPTIONS_H
#define OOP_EXCEPTIONS_H
#include <stdexcept>
#include <string>

class StratOneError : public std::runtime_error {
protected:
    explicit StratOneError(const std::string &message);
};

class MissingDataError : public StratOneError {
public:
    MissingDataError(const std::string &file, const std::string &missing);
};

class InvalidDataError : public StratOneError {
public:
    explicit InvalidDataError(const std::string &details);
};

class InvalidRequestError : public StratOneError {
public:
    explicit InvalidRequestError(const std::string &details);
};

#endif //OOP_EXCEPTIONS_H
