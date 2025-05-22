#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "../service/service.h"

class UserWidget : public QWidget {
Q_OBJECT

private:
    Service& service;
    std::vector<Dog> dogs;
    int currentIndex;

    QLabel* dogInfoLabel;
    QPushButton* adoptButton;
    QPushButton* nextButton;
    QPushButton* viewPhotoButton;
    QPushButton* viewListButton;
    QPushButton* backButton;

    void showCurrentDog();
    void connectSignals();

public:
    explicit UserWidget(Service& service, QWidget* parent = nullptr);

signals:
    void backToMenu();
};
