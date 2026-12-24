#ifndef GAMEEXCEPTIONS_H
#define GAMEEXCEPTIONS_H

#include <stdexcept>
#include <string>

class GameException : public std::runtime_error {
    public:
    explicit GameException(const std::string& message) : std::runtime_error(message) {}
};

class DataLoadException : public GameException {
    public:
    explicit DataLoadException(const std::string& message) : GameException("Data load error: " + message){}
};

class InvalidConfigException : public GameException {
    public:
    explicit InvalidConfigException(const std::string& message) : GameException("Invalid config: " + message){}
};

class GameplayException : public GameException {
    public:
    explicit GameplayException(const std::string& message) : GameException("Gameplay error: " + message){}
};

#endif