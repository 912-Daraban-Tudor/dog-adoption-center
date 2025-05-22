#include "CSVAdoptionList.h"
#include <fstream>
#include <windows.h>

void CSVAdoptionList::saveToFile() const {
    std::ofstream out(filename);
    for (const auto& dog : dogs) {
        out << dog.getBreed() << "," << dog.getName() << "," << dog.getAge() << "," << dog.getPhotograph() << "\n";
    }
    out.close();
}

void CSVAdoptionList::openFile() const {
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
}
