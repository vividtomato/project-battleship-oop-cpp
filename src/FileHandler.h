#ifndef FILEHANDLER_HPP
#define FILEHANDLER_HPP

#include <fstream>
#include <string>
#include "GameState.h"

class FileHandler {
public:
    explicit FileHandler(const std::string& filename, std::ios_base::openmode mode);
    ~FileHandler();

    void writeGameState(GameState& state);
    void readGameState(GameState& state);
    std::fstream& getFile();
    bool isOpen() const;

private:
    std::fstream file;
};

#endif // FILEHANDLER_HPP
