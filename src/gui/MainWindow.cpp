#include "MainWindow.h"
#include "AdminWidget.h"
#include <QVBoxLayout>


MainWindow::MainWindow(Service& service, QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    auto* adminWidget = new AdminWidget(service, this);
    layout->addWidget(adminWidget);
}