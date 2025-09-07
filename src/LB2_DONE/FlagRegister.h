#ifndef FLAGREGISTER_H
#define FLAGREGISTER_H

class FlagRegister {
public:
    int getFlag() const;
    void setFlag(int newFlag);
private:
    int flag = 0;
};


#endif //FLAGREGISTER_H
