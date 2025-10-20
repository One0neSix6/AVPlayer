#include "DeMuxer.h"

#include "test/debug.h"

namespace av {
    IDeMuxer* IDeMuxer::Create() {
        return new DeMuxer();
    }

    DeMuxer::DeMuxer() {
        Debug("DeMuxer::DeMuxer()");
    }

    DeMuxer::~DeMuxer() {
        Debug("DeMuxer::~DeMuxer()");
    }

    void DeMuxer::SetListener(IDeMuxer::Listener* listener) {
        std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
        m_listener = listener;
    }

    bool DeMuxer::Open(const std::string& url) {
        std::lock_guard<std::mutex> lock(m_formatMutex);
        Debug("DeMuxer::Open, url = ", url);
        if (avformat_open_input(&m_formatCtx, url.c_str(), nullptr, nullptr) < 0) {
            Debug("open input fail");
            return false;
        }
        if (avformat_find_stream_info(m_formatCtx, nullptr) < 0) {
            Debug("find stream info fail");
            return false;
        }
        for (int i = 0; i < m_formatCtx->nb_streams; ++i) {
            if (m_formatCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
                m_audioStream.index = i;
                std::lock_guard<std::recursive_mutex> lock(m_listenerMutex);
                if (m_listener) {
                    m_listener->OnNotifyAudioStream(m_formatCtx->streams[i]);
                }
            } else if (m_formatCtx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                m_videoStream.index = i;
            }
        }
        if (m_audioStream.index == -1 || m_videoStream.index == -1) {
            Debug("audio or video stream not found");
            return false;
        }
        return true;
    }
}
