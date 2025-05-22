#pragma once
#include <string>
#include <iostream>

class Dog {
private:
    std::string breed;
    std::string name;
    int age;
    std::string photograph;  // URL

public:
    Dog();  // Default constructor
    Dog(const std::string& breed, const std::string& name, int age, const std::string& photo);

    // Getters
    std::string getBreed() const;
    std::string getName() const;
    int getAge() const;
    std::string getPhotograph() const;

    // Setters
    void setBreed(const std::string& newBreed);
    void setName(const std::string& newName);
    void setAge(int newAge);
    void setPhotograph(const std::string& newPhotograph);

    // Equality (used to identify unique dogs)
    bool operator==(const Dog& other) const;

    // String representation
    std::string toString() const;

    // I/O operators
    friend std::istream& operator>>(std::istream& in, Dog& dog);
    friend std::ostream& operator<<(std::ostream& out, const Dog& dog);
};
