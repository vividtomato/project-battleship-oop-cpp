#include "FileHandler.h"
#include <stdexcept>
#include <iostream>

FileHandler::FileHandler(const std::string& filename, std::ios_base::openmode mode)
        : file(filename, mode) {
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
}

FileHandler::~FileHandler() {
    if (file.is_open()) {
        file.close();
    }
}

void FileHandler::writeGameState(GameState& state) {
    if (file.is_open()) {
        file << state << std::endl;
    } else {
        throw std::runtime_error("File is not open for writing");
    }
}

void FileHandler::readGameState(GameState& state) {
    if (file.is_open()) {
        file >> state;
    } else {
        throw std::runtime_error("File is not open for reading");
    }
}

bool FileHandler::isOpen() const {
    return file.is_open();
}

std::fstream& FileHandler::getFile() {
    return file;
}
