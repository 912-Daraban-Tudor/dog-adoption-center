#pragma once
#include "../repo/FileRepository.h"
#include "../adoptList/AdoptionList.h"
#include "../domain/Validator.h"
#include <vector>
#include <string>
#include <memory>

class Service {
private:
    FileRepository& repo;
    DogValidator validator;
    std::unique_ptr<AdoptionList> adoptionList;

public:
    Service(FileRepository& repo, std::unique_ptr<AdoptionList> list);

    // Admin
    void addDog(const std::string& breed, const std::string& name, int age, const std::string& photo);
    void removeDog(const std::string& name, const std::string& breed);
    void updateDog(const std::string& breed, const std::string& name, int age, const std::string& photo);
    std::vector<Dog> getAllDogs() const;

    // User
    void adoptDog(const Dog& dog);
    void openLink(const std::string& url) const;
    std::vector<Dog> getAdoptionList() const;
    std::vector<Dog> getDogsByBreedAndAge(const std::string& breed, int maxAge) const;
    void openAdoptionListFile() const;
};
