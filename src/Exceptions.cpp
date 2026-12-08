//
// Created by Andrei on 08-Dec-26.
//

#include "Exceptions.h"

StratOneError::StratOneError(const std::string &message) :
    std::runtime_error(message) {}

MissingDataError::MissingDataError(const std::string &file, const std::string &missing) :
    StratOneError("Missing data in " + file + ": " + missing) {}

InvalidDataError::InvalidDataError(const std::string &details) :
    StratOneError("Invalid data: " + details) {}

InvalidRequestError::InvalidRequestError(const std::string &details) :
    StratOneError("Invalid request: " + details) {}
