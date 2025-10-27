#include "PlayerWidget.h"

#include <QVBoxLayout>
#include <QDebug>

PlayerWidget::OpenFileListener::OpenFileListener(PlayerWidget* playerWidget) : m_playerWidget(playerWidget) {};
PlayerWidget::OpenFileListener::~OpenFileListener() = default;
void PlayerWidget::OpenFileListener::NotifyOpenFileSuccess(int width, int height) {
    // qDebug() << "NotifyOpenFileSuccess, " << width << ", " << height;
    m_playerWidget->m_glWidget->SetVideoSourceSize(width, height);
}

PlayerWidget::PlayerWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player) : QWidget(parent), m_player(player) {
    auto vbox = new QVBoxLayout(this);
    vbox->setContentsMargins(0, 0, 0, 0);

    m_glWidget = new OpenGLWidget(this);
    vbox->addWidget(m_glWidget);
    m_player->SetOpenFileListener(std::make_shared<PlayerWidget::OpenFileListener>(this));
    m_player->SetVideoDisplayView(m_glWidget->GetVideoDisplayView());
}

PlayerWidget::~PlayerWidget() = default;