#include "MainWindow.h"

#include <iostream>

#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>
#include <thread>

// PlayBackListener
MainWindow::PlayBackListener::PlayBackListener(MainWindow* mainWindow): m_mainWindow(mainWindow) {}
MainWindow::PlayBackListener::~PlayBackListener() = default;
void MainWindow::PlayBackListener::NotifyPlaybackTimeChange(double timestamp, double duration) {
    QMetaObject::invokeMethod(m_mainWindow, [this, timestamp, duration]() -> void {
        auto s = m_mainWindow->m_progressSlider;
        if (s && !s->isSliderDown() && !m_mainWindow->m_userSeeking) {
            QSignalBlocker block(s); // 避免触发 valueChanged/sliderMoved
            s->setValue(static_cast<int>(timestamp / duration * 10000));
        }
    }, Qt::QueuedConnection);
}

MainWindow::MainWindow() : m_sharedContext(std::make_shared<av::GLContext>(QOpenGLContext::globalShareContext())) {
    qDebug() << "[Debug] GUI thread, threadId = " << std::this_thread::get_id;
    m_player = std::shared_ptr<av::IPlayer>(av::IPlayer::Create(m_sharedContext));
    m_player->SetPlaybackListener(std::make_shared<PlayBackListener>(this));

    // 设置布局
    auto vbox = new QVBoxLayout();
    vbox->setContentsMargins(0, 0, 0, 0);
    setLayout(vbox);

    // 添加播放器主界面
    m_playerWidget = new PlayerWidget(this, m_player);
    vbox->addWidget(m_playerWidget);

    // 添加进度条
    m_progressSlider = new QSlider(Qt::Horizontal, this);
    m_progressSlider->setRange(0, 10000);
    m_progressSlider->setValue(0);

    // 进度条拖动，松开鼠标触发 Seek
    connect(m_progressSlider, &QSlider::sliderPressed, this, [this]() -> void {
        m_userSeeking = true;
    });
    connect(m_progressSlider, &QSlider::sliderReleased, this, [this]() -> void {
        m_userSeeking = false;
        if (m_player) {
            m_player->Seek(static_cast<double>(m_progressSlider->value()) / 10000);
        }
    });

    vbox->addWidget(m_progressSlider);

    // 添加播放控件
    m_controllerWidget = new ControllerWidget(this, m_player);
    vbox->addWidget(m_controllerWidget);

    // 设置窗口最小尺寸
    setMinimumWidth(1280);
    setMinimumHeight(720);
}

MainWindow::~MainWindow() {
    qDebug() << "[Debug] MainWindow::~MainWindow()";
}

void MainWindow::mouseDoubleClickEvent(QMouseEvent* event) {
    // 处理鼠标双击事件
    QWidget::mouseDoubleClickEvent(event);
    if (windowState() == Qt::WindowMaximized) {
        showNormal();  // 如果窗口已最大化，则恢复正常大小
    } else {
        showMaximized();  // 否则，最大化窗口
    }
}