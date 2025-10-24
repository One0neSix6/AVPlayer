#include "AudioSpeaker.h"

#include <QDebug>

#include "test/debug.h"

namespace av {

IAudioSpeaker* IAudioSpeaker::Create(const unsigned int channels, const unsigned int sampleRate) {
    return new AudioSpeaker(channels, sampleRate);
}

AudioSpeaker::AudioSpeaker(const unsigned int channels, const unsigned int sampleRate, QObject* parent) : QIODevice(parent) {
    m_mediaDevices = new QMediaDevices(nullptr);
    m_audioDevice = m_mediaDevices->defaultAudioOutput();

    QAudioFormat format = m_audioDevice.preferredFormat();
    format.setChannelCount(channels);
    format.setSampleRate(sampleRate);
    format.setSampleFormat(QAudioFormat::Int16);
    LogDebug("AudioSpeaker Create, channels: ", channels, ", sampleRate: ", sampleRate, ", sampleFormat: ", format.sampleFormat());

    m_audioSink = new QAudioSink(m_audioDevice, format);

    if (!m_audioSink->format().isValid()) {
        LogDebug("Audio format invalid!");
    }

    // 增大缓冲区大小，避免频繁的数据耗尽问题
    const int frameSize = format.channelCount() * 2;
    m_audioSink->setBufferSize(format.sampleRate() * frameSize * 80 / 1000); // ~80ms

    QIODevice::open(QIODevice::ReadOnly);
    m_audioSink->start(this);
    qDebug() << "QIODevice isOpen: " << isOpen() << ", isReadable: " << isReadable();

    connect(m_audioSink, &QAudioSink::stateChanged, [this](QAudio::State state){
        qDebug() << "AudioSink State changed:" << state;
    });
}

AudioSpeaker::~AudioSpeaker() {
    QIODevice::close();
    if (m_audioSink) {
        m_audioSink->stop();
        delete m_audioSink;
        m_audioSink = nullptr;
    }
    delete m_mediaDevices;
    m_mediaDevices = nullptr;
}

void AudioSpeaker::PlayAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    // LogDebug("AudioSpeaker::PlayAudioSamples call");
    std::lock_guard<std::mutex> lock(m_audioQueueMutex);
    m_audioQueue.push_back(audioSamples);
    emit readyRead();
}

void AudioSpeaker::Play() {
    if (!m_audioSink) {
        return;
    }

    m_audioSink->setVolume(m_savedVolume);
    m_audioSink->resume();
    m_paused = false;
    emit readyRead();
}

void AudioSpeaker::Pause() {
    if (!m_audioSink) {
        return;
    }
    m_paused = true;
    m_savedVolume = m_audioSink->volume();
    m_audioSink->suspend();      // 暂停拉取
    m_audioSink->setVolume(0.0); // 立即静音，避免尾帧发声
}

void AudioSpeaker::Stop() {
    std::lock_guard<std::mutex> lock(m_audioQueueMutex);
    m_audioQueue.clear();
}

qint64 AudioSpeaker::bytesAvailable() const {
    size_t queuedBytes = 0;

    if (!m_audioSamples.pcmData.empty()) {
        const size_t totalBytes = m_audioSamples.pcmData.size() * sizeof(int16_t);
        if (m_audioSamples.offset < totalBytes) {
            queuedBytes += totalBytes - m_audioSamples.offset;
        }
    }

    {
        std::lock_guard<std::mutex> lock(m_audioQueueMutex);
        for (auto& sp : m_audioQueue) {
            queuedBytes += sp->pcmData.size() * sizeof(int16_t);
        }
    }
    // LogDebug("AudioSpeaker m_audioQueue.size = ", m_audioQueue.size());
    return static_cast<qint64>(queuedBytes) + QIODevice::bytesAvailable();
}

qint64 AudioSpeaker::readData(char* data, qint64 maxlen) {
    // 每次读取数据的大小最多为 maxlen，因此可能需要多次读取，offset 用来记录当前已经读取的大小
    if (m_audioSamples.pcmData.empty() || m_audioSamples.offset >= m_audioSamples.pcmData.size() * sizeof(int16_t)) {
        std::lock_guard<std::mutex> lock(m_audioQueueMutex);
        if (m_audioQueue.empty()) {
            return 0;
        }
        m_audioSamples = *m_audioQueue.front();
        m_audioQueue.pop_front();
    }
    // 计算可以读取的数据大小，不能超过 maxlen
    qint64 bufferSize = std::min((size_t)maxlen, m_audioSamples.pcmData.size() * sizeof(int16_t) - m_audioSamples.offset);
    (void)std::memcpy(data, reinterpret_cast<const char*>(m_audioSamples.pcmData.data()) + m_audioSamples.offset, bufferSize);

    m_audioSamples.offset += bufferSize;
    return bufferSize;
}

qint64 AudioSpeaker::writeData(const char* data, qint64 len) {
    return 0;
}
}
