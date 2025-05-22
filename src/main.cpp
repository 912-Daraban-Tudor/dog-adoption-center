#include <QApplication>
#include "gui/MainWindow.h"
#include "repo/FileRepository.h"
#include "adoptList/CSVAdoptionList.h"
#include "adoptList/HTMLAdoptionList.h"
#include "service/service.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    std::string filePath = "dogs.txt";
    auto* repo = new FileRepository(filePath);

    // Default to CSV — in Week 12, this can be selected via GUI
    std::unique_ptr<AdoptionList> list = std::make_unique<CSVAdoptionList>();
    list->setFilename("adoption_list.csv");

    auto* service = new Service(*repo, std::move(list));

    MainWindow window(*service);  // pass Service& to MainWindow
    window.show();

    return app.exec();
}
