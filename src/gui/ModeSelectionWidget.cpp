#include "ModeSelectionWidget.h"
#include <QVBoxLayout>
#include <QLabel>

ModeSelectionWidget::ModeSelectionWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignTop);
    auto* label = new QLabel("Choose Adoption List Format:", this);
    layout->addWidget(label);

    formatBox = new QComboBox(this);
    formatBox->addItem("CSV");
    formatBox->addItem("HTML");
    layout->addWidget(formatBox);

    adminButton = new QPushButton("Admin Mode", this);
    userButton = new QPushButton("User Mode", this);

    layout->addWidget(adminButton);
    layout->addWidget(userButton);

    connect(adminButton, &QPushButton::clicked, this, [this]() {
        formatBox->setEnabled(false);
        emit startAdmin(selectedFormat());
    });

    connect(userButton, &QPushButton::clicked, this, [this]() {
        formatBox->setEnabled(false);
        emit startUser(selectedFormat());
    });
}

AdoptionFormat ModeSelectionWidget::selectedFormat() const {
    return formatBox->currentIndex() == 0 ? AdoptionFormat::CSV : AdoptionFormat::HTML;
}
