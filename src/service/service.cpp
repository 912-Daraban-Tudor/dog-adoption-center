#include "service.h"
#include "../domain/Exceptions.h"
#include <algorithm>
#include <windows.h>

Service::Service(FileRepository& repo, std::unique_ptr<AdoptionList> list)
        : repo(repo), adoptionList(std::move(list)) {}

void Service::addDog(const std::string& breed, const std::string& name, int age, const std::string& photo) {
    Dog dog(breed, name, age, photo);
    validator.validate(dog);
    repo.addDog(dog);
}

void Service::removeDog(const std::string& name, const std::string& breed) {
    if (name.empty() || breed.empty())
        throw ValidationException("Name and breed cannot be empty.");
    repo.removeDog(name, breed);
}

void Service::updateDog(const std::string& breed, const std::string& name, int age, const std::string& photo) {
    Dog dog(breed, name, age, photo);
    validator.validate(dog);
    repo.updateDog(dog);
}

std::vector<Dog> Service::getAllDogs() const {
    return repo.getAll();
}

std::vector<Dog> Service::getDogsByBreedAndAge(const std::string& breed, int maxAge) const {
    std::vector<Dog> all = repo.getAll();
    std::vector<Dog> filtered;

    std::copy_if(all.begin(), all.end(), std::back_inserter(filtered), [&](const Dog& d) {
        return (breed.empty() || d.getBreed() == breed) && d.getAge() < maxAge;
    });

    return filtered;
}

void Service::adoptDog(const Dog& dog) {
    adoptionList->add(dog);
    adoptionList->saveToFile();
}

std::vector<Dog> Service::getAdoptionList() const {
    return adoptionList->getAll();
}

void Service::openAdoptionListFile() const {
    adoptionList->openFile();
}


void Service::openLink(const std::string& url) const {
    ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);
}
