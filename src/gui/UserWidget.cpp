#include "UserWidget.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>

UserWidget::UserWidget(Service& service, QWidget* parent)
        : QWidget(parent), service(service), currentIndex(0) {

    dogs = service.getAllDogs();
    auto* layout = new QVBoxLayout(this);

    dogInfoLabel = new QLabel(this);
    dogInfoLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(dogInfoLabel);

    adoptButton = new QPushButton("Adopt", this);
    nextButton = new QPushButton("Next", this);
    viewPhotoButton = new QPushButton("See Photo", this);
    viewListButton = new QPushButton("See Adoption List", this);
    backButton = new QPushButton("Back", this);

    layout->addWidget(adoptButton);
    layout->addWidget(nextButton);
    layout->addWidget(viewPhotoButton);
    layout->addWidget(viewListButton);
    layout->addWidget(backButton);

    connectSignals();
    showCurrentDog();
}

void UserWidget::showCurrentDog() {
    if (dogs.empty()) {
        dogInfoLabel->setText("No dogs available.");
        return;
    }

    if (currentIndex >= dogs.size()) currentIndex = 0;

    const Dog& d = dogs[currentIndex];
    dogInfoLabel->setText(QString::fromStdString(d.toString()));
}

void UserWidget::connectSignals() {
    connect(nextButton, &QPushButton::clicked, this, [this]() {
        currentIndex = (currentIndex + 1) % dogs.size();
        showCurrentDog();
    });

    connect(adoptButton, &QPushButton::clicked, this, [this]() {
        const Dog& d = dogs[currentIndex];

        // Check if already adopted
        for (const auto& adopted : service.getAdoptionList()) {
            if (adopted == d) {
                QMessageBox::warning(this, "Already Adopted", "You have already adopted this dog.");
                return;
            }
        }

        try {
            service.adoptDog(d);
            QMessageBox::information(this, "Adopted", "Dog added to adoption list.");
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", e.what());
        }
    });

    connect(viewPhotoButton, &QPushButton::clicked, this, [this]() {
        const Dog& d = dogs[currentIndex];
        QDesktopServices::openUrl(QUrl(QString::fromStdString("https://" + d.getPhotograph())));
    });

    connect(viewListButton, &QPushButton::clicked, this, [this]() {
        try {
            service.openAdoptionListFile();
        } catch (const std::exception& e) {
            QMessageBox::critical(this, "Error", e.what());
        }
    });

    connect(backButton, &QPushButton::clicked, this, [this]() {
        emit backToMenu();
    });
}
