#pragma once

#include <QLabel>
#include <QMainWindow>
#include <QOpenGLContext>
#include <QSlider>
#include <QSplitter>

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
    QSlider* m_progressSlider{nullptr};
};
