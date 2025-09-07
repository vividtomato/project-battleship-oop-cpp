#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <exception>

class NoSkillsException : public std::exception {
public:
    const char* what() const noexcept override;
};

class NoSpaceException : public std::exception {
public:
    const char* what() const noexcept override;
};

class OutsideBoardException : public std::exception {
public:
    const char* what() const noexcept override;
};

class NotEnoughSkillArguments : public std::exception {
public:
    const char* what() const noexcept override;
};

class CorruptedSave : public std::exception {
public:
    const char* what() const noexcept override;
};

#endif
