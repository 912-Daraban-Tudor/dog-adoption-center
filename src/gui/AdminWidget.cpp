#include "AdminWidget.h"
#include <QTableWidgetItem>

AdminWidget::AdminWidget(Service& service, QWidget* parent)
        : QWidget(parent), service(service) {
    auto* layout = new QVBoxLayout(this);
    table = new QTableWidget(this);
    layout->addWidget(table);
    loadDogsFromService();
}

void AdminWidget::loadDogsFromService() {
    table->clear();

    auto dogs = service.getAllDogs();

    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Breed", "Name", "Age", "Photo"});
    table->setRowCount(static_cast<int>(dogs.size()));

    for (int row = 0; row < dogs.size(); ++row) {
        const Dog& d = dogs[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(d.getBreed())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(d.getName())));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(d.getAge())));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(d.getPhotograph())));
    }

    table->resizeColumnsToContents();
}
