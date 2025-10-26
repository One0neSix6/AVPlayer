#include "DeMuxer.h"

#include "../test/debug.h"

namespace av {
    IDeMuxer* IDeMuxer::Create() {
        return new DeMuxer();
    }

    DeMuxer::DeMuxer() {
        // LogDebug("DeMuxer::DeMuxer()");
        m_audioStream.pipelineReleaseCallback = std::make_shared<std::function<void()>>([&]() -> void {
            ReleaseAudioPiplineResource();
        });
        m_videoStream.pipelineReleaseCallback = std::make_shared<std::function<void()>>([&]() -> void {
            ReleaseVideoPiplineResource();
        });
        m_thread = std::thread(&DeMuxer::ThreadLoop, this);
        LogDebug("DeMuxer thread create success, threadId = ", m_thread.get_id());
    }

    DeMuxer::~DeMuxer() {
        // LogDebug("DeMuxer::~DeMuxer()");
        Stop();
        if (m_thread.joinable()) {
            LogDebug("[thread] DeMuxer thread join begin");
            m_thread.join();
            LogDebug("[thread] DeMuxer thread join end");
        }
        std::lock_guard<std::mutex> lock(m_formatMutex);
        if (m_formatCtx) {
            avformat_close_input(&m_formatCtx);
        }
    }

    void DeMuxer::SetListener(IDeMuxer::Listener* listener) {
        std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
        m_listener = listener;
    }

    bool DeMuxer::Open(const std::string& url) {
        std::lock_guard<std::mutex> lock(m_formatMutex);
        // LogDebug("DeMuxer::Open, url = ", url);
        if (avformat_open_input(&m_formatCtx, url.c_str(), nullptr, nullptr) < 0) {
            LogDebug("open input fail");
            return false;
        }
        if (avformat_find_stream_info(m_formatCtx, nullptr) < 0) {
            LogDebug("find stream info fail");
            return false;
        }
        for (int i = 0; i < m_formatCtx->nb_streams; ++i) {
            if (m_formatCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
                m_audioStream.index = i;
                std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
                if (m_listener) {
                    m_listener->OnNotifyAudioStream(m_formatCtx->streams[i]);
                }
            } else if (m_formatCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                m_videoStream.index = i;
                std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
                if (m_listener) {
                    m_listener->OnNotifyVideoStream(m_formatCtx->streams[i]);
                }
            }
        }
        if (m_audioStream.index == -1 || m_videoStream.index == -1) {
            LogWarn("audio or video stream not found");
        }
        return true;
    }

    void DeMuxer::Start() {
        m_paused = false;
        m_notifier.Notify();
    }

    void DeMuxer::Pause() {
        m_paused = true;
        m_notifier.Notify();
    }

    void DeMuxer::Stop() {
        m_stoped = true;
        m_notifier.Notify();
    }

    void DeMuxer::Seek(float progress, bool isPlay) {
        m_progress = progress;
        m_seek = true;
        m_seekResume = isPlay;
        m_notifier.Notify();
    }

    double DeMuxer::GetDuration() {
        std::lock_guard<std::mutex> lock(m_formatMutex);
        if (!m_formatCtx) {
            return 0;
        }
        return static_cast<double>(m_formatCtx->duration / AV_TIME_BASE);
    }

    void DeMuxer::ThreadLoop() {
        while (true) {
            m_notifier.Wait(100);
            if (m_stoped) {
                break;
            }
            if (m_seek) {
                ProcessSeek();
            }
            if (!m_paused && (m_audioStream.pipelineResourceCount > 0 || m_videoStream.pipelineResourceCount > 0)) {
                if (!ReadAndSendPacket()) {
                    break;
                }
            }
        }
        // LogDebug("DeMuxer ThreadLoop end");
    }

    bool DeMuxer::ReadAndSendPacket() {
        int res = 0;
        AVPacket packet;
        {
            std::lock_guard<std::mutex> lock(m_formatMutex);
            if (m_formatCtx == nullptr) {
                m_paused = true;
                return true;
            }
            res = av_read_frame(m_formatCtx, &packet);
        }
        if (res >= 0) {
            std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
            if (m_listener == nullptr) {
                av_packet_unref(&packet);
                return true;
            }
            if (packet.stream_index == m_audioStream.index) {
                --m_audioStream.pipelineResourceCount;
                auto avPacket = std::make_shared<IAVPacket>(av_packet_clone(&packet));
                avPacket->releaseCallback = m_audioStream.pipelineReleaseCallback;
                m_listener->OnNotifyAudioPacket(avPacket);
            } else if (packet.stream_index == m_videoStream.index) {
                --m_videoStream.pipelineResourceCount;
                auto avPacket = std::make_shared<IAVPacket>(av_packet_clone(&packet));
                avPacket->releaseCallback = m_videoStream.pipelineReleaseCallback;
                m_listener->OnNotifyVideoPacket(avPacket);
            }
            // LogDebug("DeMuxer audio count = ", m_audioStream.pipelineResourceCount, ", video count = ", m_videoStream.pipelineResourceCount);
            av_packet_unref(&packet);
        } else if (res == AVERROR_EOF) {
            m_paused = true;
            // LogDebug("ReadAndSendPacket , res = EOF");
        } else {
            LogDebug("ReadAndSendPacket error, res = ", res);
            return false;
        }
        return true;
    }

    void DeMuxer::ReleaseAudioPiplineResource() {
        ++m_audioStream.pipelineResourceCount;
        m_notifier.Notify();
    }

    void DeMuxer::ReleaseVideoPiplineResource() {
        ++m_videoStream.pipelineResourceCount;
        m_notifier.Notify();
    }

    void DeMuxer::ProcessSeek() {
        if (!m_formatCtx) {
            return;
        }
        int64_t timestamp = llround(m_progress * static_cast<double>(m_formatCtx->duration));
        {
            std::lock_guard<std::mutex> lock(m_formatMutex);
            if (av_seek_frame(m_formatCtx, -1, timestamp, AVSEEK_FLAG_BACKWARD) < 0) {
                LogDebug("av seek frame fail");
                m_seek = false;
                return;
            }
        }
        {
            std::lock_guard<std::recursive_mutex> listenerLock(m_listenerMutex);
            auto audioPacket = std::make_shared<IAVPacket>(nullptr);
            audioPacket->flags |= AVFrameFlag::kFlush;
            m_listener->OnNotifyAudioPacket(audioPacket);

            auto videoPacket = std::make_shared<IAVPacket>(nullptr);
            videoPacket->flags |= AVFrameFlag::kFlush;
            m_listener->OnNotifyVideoPacket(videoPacket);
        }

        if (m_seekResume) {
            m_paused = false;
        } else {
            m_paused = true;
        }

        m_progress = -1.0f;
        m_seek = false;
    }
}
