#include "Validator.h"
#include <regex>

void DogValidator::validate(const Dog& dog) {
    std::string errors;

    if (dog.getBreed().empty())
        errors += "Breed cannot be empty.\n";
    if (dog.getName().empty())
        errors += "Name cannot be empty.\n";
    if (dog.getAge() < 0)
        errors += "Age must be a non-negative integer.\n";

    const std::string& url = dog.getPhotograph();
    if (!(url.rfind("https://", 0) == 0 || url.rfind("http://", 0) == 0 || url.rfind("www.", 0) == 0))
        errors += "Photograph must start with www., http:// or https://\n";

    if (!errors.empty())
        throw ValidationException(errors);
}
