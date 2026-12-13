#ifndef FISH_H
#define FISH_H

#include "Animal.h"

// Рыба: порода, окрас, тип питания
class Fish : public Animal {
private:
    std::string foodType;   // тип питания

public:
    Fish();
    Fish(const std::string& breed, const std::string& color, const std::string& foodType);
    Fish(const Fish& other);
    ~Fish() override;
    Fish& operator=(const Fish& other);

    std::string getFoodType() const;
    void setFoodType(const std::string& value);

    std::string getType() const override;
    std::string getTag() const override;
    Animal* clone() const override;
    int fieldCount() const override;
    std::string fieldName(int index) const override;
    std::string getField(int index) const override;
    void setField(int index, const std::string& value) override;
};

#endif
