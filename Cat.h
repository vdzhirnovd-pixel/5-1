#ifndef CAT_H
#define CAT_H

#include "Animal.h"

// Кошка: порода, окрас, ФИО владельца, кличка
class Cat : public Animal {
private:
    std::string ownerName;   // ФИО владельца
    std::string nickname;    // кличка

public:
    Cat();
    Cat(const std::string& breed, const std::string& color,
        const std::string& ownerName, const std::string& nickname);
    Cat(const Cat& other);
    ~Cat() override;
    Cat& operator=(const Cat& other);

    std::string getOwnerName() const;
    void setOwnerName(const std::string& value);
    std::string getNickname() const;
    void setNickname(const std::string& value);

    std::string getType() const override;
    std::string getTag() const override;
    Animal* clone() const override;
    int fieldCount() const override;
    std::string fieldName(int index) const override;
    std::string getField(int index) const override;
    void setField(int index, const std::string& value) override;
};

#endif
