//
// Created by PC on 15.11.2024.
//

#include "FlagRegister.h"

int FlagRegister::getFlag() const {
    return this->flag;
}

void FlagRegister::setFlag(int newFlag) {
    this->flag = newFlag;
}
