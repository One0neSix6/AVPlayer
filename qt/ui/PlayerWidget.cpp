#include "PlayerWidget.h"

#include <QVBoxLayout>

PlayerWidget::PlayerWidget(QWidget* parent) : QWidget(parent) {
    auto vbox = new QVBoxLayout(this);
    vbox->setContentsMargins(0, 0, 0, 0);
}

PlayerWidget::~PlayerWidget() = default;