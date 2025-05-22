#include "HTMLAdoptionList.h"
#include <fstream>
#include <windows.h>

void HTMLAdoptionList::saveToFile() const {
    std::ofstream out(filename);
    out << "<!DOCTYPE html>\n<html>\n<head>\n<title>Adoption List</title>\n</head>\n<body>\n";
    out << "<table border=\"1\">\n";
    out << "<tr><td>Breed</td><td>Name</td><td>Age</td><td>Photograph</td></tr>\n";

    for (const auto& dog : dogs) {
        out << "<tr><td>" << dog.getBreed() << "</td><td>" << dog.getName() << "</td><td>" << dog.getAge()
            << "</td><td><a href=\"" << dog.getPhotograph() << "\">Link</a></td></tr>\n";
    }

    out << "</table>\n</body>\n</html>\n";
    out.close();
}

void HTMLAdoptionList::openFile() const {
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
}
