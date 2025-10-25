#include "PlayerWidget.h"

#include <QVBoxLayout>

PlayerWidget::PlayerWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player) : QWidget(parent), m_player(player) {
    auto vbox = new QVBoxLayout(this);
    vbox->setContentsMargins(0, 0, 0, 0);

    m_glWidget = new OpenGLWidget(this);
    vbox->addWidget(m_glWidget);

    m_player->SetVideoDisplayView(m_glWidget->GetVideoDisplayView());
}

PlayerWidget::~PlayerWidget() = default;