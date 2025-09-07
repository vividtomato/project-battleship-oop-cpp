#include "Exceptions.h"

const char* NoSkillsException::what() const noexcept {
        return "Нет доступных способностей!";
}

const char* NoSpaceException::what() const noexcept {
        return "Новый корабль не может пересекать существующий!";
}

const char* OutsideBoardException::what() const noexcept {
        return "Указанная клетка вне поля!";
}

const char* NotEnoughSkillArguments::what() const noexcept {
    return "Недостаточно указанных данных для использования способности!";
}

const char *CorruptedSave::what() const noexcept {
    return "Ваш файл сохранения побит!!";
}
