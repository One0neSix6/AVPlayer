#pragma once

#include <list>
#include <memory>
#include <mutex>

#include <QIODevice>
#include <QMediaDevices>
#include <QAudioDevice>
#include <QAudioSink>
#include <QAudioFormat>

#include "../interface/IAudioSpeaker.h"

namespace av {

class AudioSpeaker final : public QIODevice, public IAudioSpeaker {
public:
    AudioSpeaker(unsigned int channels, unsigned int sampleRate, QObject* parent = nullptr);
    ~AudioSpeaker() override;

    void PlayAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
    void Play() override;
    void Pause() override;
    void Stop() override;
private:
    qint64 readData(char* data, qint64 maxlen) override;
    qint64 writeData(const char* data, qint64 len) override;
    qint64 bytesAvailable() const override;
private:
    std::list<std::shared_ptr<IAudioSamples>> m_audioQueue;
    mutable std::mutex m_audioQueueMutex;

    QMediaDevices* m_mediaDevices{nullptr};
    QAudioDevice m_audioDevice;
    QAudioSink* m_audioSink{nullptr};
    IAudioSamples m_audioSamples;

    bool m_paused{false};
    qreal m_savedVolume{1.0};
};

}