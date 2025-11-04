#include "ControlWidget.h"

#include <iostream>

#include <QFileDialog>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStandardPaths>
#include <QMessageBox>

#include "IVideoFilter.h"

ControlWidget::ControlWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player) : QWidget(parent), m_player(player) {
    // 初始化导入按钮
    m_buttonImport = new QPushButton("导入", this);
    connect(m_buttonImport, &QPushButton::clicked, this, &ControlWidget::onImportButtonClicked);

    // 初始化播放按钮
    m_buttonPlay = new QPushButton("播放", this);
    connect(m_buttonPlay, &QPushButton::clicked, this, &ControlWidget::onPlayButtonClicked);

    // 初始化导出按钮
    m_buttonExport = new QPushButton("开始录制", this);
    connect(m_buttonExport, &QPushButton::clicked, this, &ControlWidget::onExportButtonClicked);

    // 初始化设置导出路径
    m_buttonExportPath = new QPushButton("设置导出路径", this);
    connect(m_buttonExportPath, &QPushButton::clicked, this, [this]() -> void {
        QString fileName = QFileDialog::getSaveFileName(
            this,
            tr("选择导出文件"),
            QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/output.mp4",  // 默认路径+文件名
            tr("MP4 文件 (*.mp4)")   // 文件类型过滤器
        );

        if (fileName.isEmpty()) {
            return; // 用户取消
        }

        // 如果用户没有手动输入 .mp4 后缀，则自动补上
        if (!fileName.endsWith(".mp4", Qt::CaseInsensitive)) {
            fileName += ".mp4";
        }
        m_exportPath = fileName;
    });

    // 初始化视频滤镜按钮 - 垂直翻转
    m_buttonVideoFilterFlipVertical = new QPushButton("添加垂直翻转滤镜", this);
    connect(m_buttonVideoFilterFlipVertical, &QPushButton::clicked, this,
            &ControlWidget::onVideoFilterFlipVerticalButtonClicked);

    // 初始化视频滤镜按钮 - 灰度
    m_buttonVideoFilterGray = new QPushButton("添加黑白滤镜", this);
    connect(m_buttonVideoFilterGray, &QPushButton::clicked, this, &ControlWidget::onVideoFilterGrayButtonClicked);

    // 初始化视频滤镜按钮 - 反色
    m_buttonVideoFilterInvert = new QPushButton("添加反色滤镜", this);
    connect(m_buttonVideoFilterInvert, &QPushButton::clicked, this,
            &ControlWidget::onVideoFilterInvertButtonClicked);

    // 布局设置
    auto* layout = new QHBoxLayout(this);
    layout->addWidget(m_buttonImport);
    layout->addWidget(m_buttonPlay);
    layout->addWidget(m_buttonExport);
    layout->addWidget(m_buttonExportPath);
    layout->addStretch();
    layout->addWidget(m_buttonVideoFilterFlipVertical);
    layout->addWidget(m_buttonVideoFilterGray);
    layout->addWidget(m_buttonVideoFilterInvert);
    setLayout(layout);
    SetButtonsEnabled(false);
}

void ControlWidget::onImportButtonClicked() {
    if (!m_player) {
        return;
    }
    QString videoFilePath = QFileDialog::getOpenFileName(
        nullptr, tr("打开视频文件"), QStandardPaths::writableLocation(QStandardPaths::HomeLocation),
        "media files(*.avi *.mp4 *.mov)", nullptr, QFileDialog::DontUseNativeDialog);

    if (videoFilePath.isEmpty()) {
        return;
    }

    std::string videoFilePathStd = videoFilePath.toStdString();
#ifdef DEBUG
    std::cout << "videoFilePath: " << videoFilePathStd << std::endl;
#endif
    if (m_player->Open(videoFilePathStd)) {
        SetButtonsEnabled(true);
        m_buttonImport->setEnabled(false);
    } else {
        QMessageBox::information(nullptr, "提示", "导入文件失败！");
    }
}

void ControlWidget::onPlayButtonClicked() {
    if (!m_player) {
        return;
    }
    if (m_player->IsPlaying()) {
        m_player->Pause();
        m_buttonPlay->setText("播放");
    } else {
        m_player->Play();
        m_buttonPlay->setText("暂停");
    }
}

void ControlWidget::onExportButtonClicked() {
    if (!m_player) {
        return;
    }
    if (m_player->IsRecording()) {
        m_player->StopRecording();
        m_buttonExport->setText("开始录制");
    } else {
        if (!m_player->IsPlaying()) {
            QMessageBox::information(nullptr, "提示", "非播放状态下无法录制视频！");
            return;
        }
        if (m_exportPath.isEmpty()) {
            QMessageBox::information(nullptr, "提示", "请先设置文件导出路径！");
            return;
        }
        RemoveAllVideoFilter();
        m_player->StartRecording(m_exportPath.toStdString());
        m_buttonExport->setText("停止录制");
    }
}

void ControlWidget::onVideoFilterFlipVerticalButtonClicked() {
    if (!m_player) {
        return;
    }
    if (m_buttonVideoFilterFlipVertical->text() == "添加垂直翻转滤镜") {
        m_player->AddVideoFilter(av::VideoFilterType::FlipVertical);
        m_buttonVideoFilterFlipVertical->setText("移除垂直翻转滤镜");
    } else {
        m_player->RemoveVideoFilter(av::VideoFilterType::FlipVertical);
        m_buttonVideoFilterFlipVertical->setText("添加垂直翻转滤镜");
    }
}

void ControlWidget::onVideoFilterGrayButtonClicked() {
    if (!m_player) {
        return;
    }
    if (m_buttonVideoFilterGray->text() == "添加黑白滤镜") {
        m_player->AddVideoFilter(av::VideoFilterType::Gray);
        m_buttonVideoFilterGray->setText("移除黑白滤镜");
    } else {
        m_player->RemoveVideoFilter(av::VideoFilterType::Gray);
        m_buttonVideoFilterGray->setText("添加黑白滤镜");
    }
}

void ControlWidget::onVideoFilterInvertButtonClicked() {
    if (!m_player) {
        return;
    }
    if (m_buttonVideoFilterInvert->text() == "添加反色滤镜") {
        m_player->AddVideoFilter(av::VideoFilterType::Invent);
        m_buttonVideoFilterInvert->setText("移除反色滤镜");
    } else {
        m_player->RemoveVideoFilter(av::VideoFilterType::Invent);
        m_buttonVideoFilterInvert->setText("添加反色滤镜");
    }
}

void ControlWidget::RemoveAllVideoFilter() {
    m_player->RemoveVideoFilter(av::VideoFilterType::FlipVertical);
    m_buttonVideoFilterFlipVertical->setText("添加垂直翻转滤镜");
    m_player->RemoveVideoFilter(av::VideoFilterType::Gray);
    m_buttonVideoFilterGray->setText("添加黑白滤镜");
    m_player->RemoveVideoFilter(av::VideoFilterType::Invent);
    m_buttonVideoFilterInvert->setText("添加反色滤镜");
}

void ControlWidget::SetButtonsEnabled(bool enabled) {
    m_buttonPlay->setEnabled(enabled);
    m_buttonExport->setEnabled(enabled);
    m_buttonVideoFilterFlipVertical->setEnabled(enabled);
    m_buttonVideoFilterGray->setEnabled(enabled);
    m_buttonVideoFilterInvert->setEnabled(enabled);
}