#include "DeMuxer.h"

#include "test/debug.h"

namespace av {
    IDeMuxer* IDeMuxer::Create() {
        return new DeMuxer();
    }

    DeMuxer::DeMuxer() {
        LogDebug("DeMuxer::DeMuxer()");
    }

    DeMuxer::~DeMuxer() {
        LogDebug("DeMuxer::~DeMuxer()");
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
        LogDebug("DeMuxer::Open, url = ", url);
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
}
