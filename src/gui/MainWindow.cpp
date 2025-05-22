#include "MainWindow.h"
#include "ModeSelectionWidget.h"
#include "UserWidget.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
        : QWidget(parent), repo("dogs.txt"), serviceInitialized(false) {

    stackLayout = new QStackedLayout(this);
    this->setLayout(stackLayout);

    modeSelector = new ModeSelectionWidget(this);
    stackLayout->addWidget(modeSelector);  // index 0

    setupConnections();

    stackLayout->setCurrentWidget(modeSelector);
}

void MainWindow::setupConnections() {
    connect(modeSelector, &ModeSelectionWidget::startAdmin, this, [this](AdoptionFormat format) {
        initServiceOnce(format);
        initAdminMode();
    });

    connect(modeSelector, &ModeSelectionWidget::startUser, this, [this](AdoptionFormat format) {
        initServiceOnce(format);
        initUserMode();
    });
}

void MainWindow::initServiceOnce(AdoptionFormat format) {
    if (serviceInitialized)
        return;

    selectedFormat = format;

    if (format == AdoptionFormat::CSV) {
        list = std::make_unique<CSVAdoptionList>();
        list->setFilename("adoption_list.csv");
    } else {
        list = std::make_unique<HTMLAdoptionList>();
        list->setFilename("adoption_list.html");
    }

    service = std::make_unique<Service>(repo, std::move(list));
    serviceInitialized = true;
}

void MainWindow::initAdminMode() {
    if (adminWidget) {
        stackLayout->removeWidget(adminWidget);
        delete adminWidget;
    }
    adminWidget = new AdminWidget(*service);
    stackLayout->addWidget(adminWidget);
    stackLayout->setCurrentWidget(adminWidget);

    auto* backButton = new QPushButton("Back", adminWidget);
    adminWidget->layout()->addWidget(backButton);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::goBack);
}

void MainWindow::initUserMode() {
    if (userWidget) {
        stackLayout->removeWidget(userWidget);
        delete userWidget;
    }
    userWidget = new UserWidget(*service);
    stackLayout->addWidget(userWidget);
    stackLayout->setCurrentWidget(userWidget);

    connect(userWidget, &UserWidget::backToMenu, this, &MainWindow::goBack);
}

void MainWindow::goBack() {
    stackLayout->setCurrentWidget(modeSelector);
}
