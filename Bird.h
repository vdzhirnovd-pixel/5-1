#ifndef BIRD_H
#define BIRD_H

#include "Animal.h"

// Птица: порода, окрас, чем питается, где обитает
class Bird : public Animal {
private:
    std::string diet;      // чем питается
    std::string habitat;   // где обитает

public:
    Bird();
    Bird(const std::string& breed, const std::string& color,
         const std::string& diet, const std::string& habitat);
    Bird(const Bird& other);
    ~Bird() override;
    Bird& operator=(const Bird& other);

    std::string getDiet() const;
    void setDiet(const std::string& value);
    std::string getHabitat() const;
    void setHabitat(const std::string& value);

    std::string getType() const override;
    std::string getTag() const override;
    Animal* clone() const override;
    int fieldCount() const override;
    std::string fieldName(int index) const override;
    std::string getField(int index) const override;
    void setField(int index, const std::string& value) override;
};

#endif
