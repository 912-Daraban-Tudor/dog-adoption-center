#include "dog.h"
#include <sstream>
#include <stdexcept>

Dog::Dog() : breed(""), name(""), age(0), photograph("") {}

Dog::Dog(const std::string& breed, const std::string& name, int age, const std::string& photo)
        : breed(breed), name(name), age(age), photograph(photo) {}

std::string Dog::getBreed() const { return breed; }
std::string Dog::getName() const { return name; }
int Dog::getAge() const { return age; }
std::string Dog::getPhotograph() const { return photograph; }

void Dog::setBreed(const std::string& newBreed) { breed = newBreed; }
void Dog::setName(const std::string& newName) { name = newName; }
void Dog::setAge(int newAge) { age = newAge; }
void Dog::setPhotograph(const std::string& newPhotograph) { photograph = newPhotograph; }

bool Dog::operator==(const Dog& other) const {
    return name == other.name && breed == other.breed;
}

std::string Dog::toString() const {
    std::ostringstream oss;
    oss << "Breed: " << breed << ", Name: " << name << ", Age: " << age << ", Photo: " << photograph;
    return oss.str();
}

std::ostream& operator<<(std::ostream& out, const Dog& dog) {
    out << dog.breed << "," << dog.name << "," << dog.age << "," << dog.photograph << "\n";
    return out;
}

std::istream& operator>>(std::istream& in, Dog& dog) {
    std::string line;
    if (!std::getline(in, line))
        return in;

    std::stringstream ss(line);
    std::string breed, name, ageStr, photo;
}