#pragma once

#include <QMainWindow>
#include <QSlider>

#include "ControllerWidget.h"
#include "PlayerWidget.h"

class MainWindow final : public QWidget {
    Q_OBJECT
public:
    MainWindow();
    ~MainWindow() override;
protected:
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
private slots:
    void onSliderMoved(int value);
private:
    PlayerWidget* m_playerWidget{nullptr};
    ControllerWidget* m_controllerWidget{nullptr};
    QSlider* m_progressSlider{nullptr};
};
