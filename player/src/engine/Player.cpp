#include "Player.h"

#include "../test/debug.h"
#include "../define/RecordFileParam.h"

namespace av {

IPlayer* IPlayer::Create(std::shared_ptr<GLContext> glContext) {
    return new Player(glContext);
}

Player::Player(std::shared_ptr<GLContext> glContext) : m_glContext(glContext) {
    m_glContext->Initialize(GLContextIndex::GUI);
    m_glContext->MakeCurrent(GLContextIndex::GUI);

    m_fileReader = std::shared_ptr<IFileReader>(IFileReader::Create());
    m_avSynchronizer = std::make_shared<AVSynchronizer>(m_glContext);
    m_audioPipeline = std::shared_ptr<IAudioPipeline>(IAudioPipeline::Create());
    m_videoPipeline = std::shared_ptr<IVideoPipeline>(IVideoPipeline::Create(m_glContext));
    m_audioSpeaker = std::shared_ptr<IAudioSpeaker>(IAudioSpeaker::Create(2, 44100));

    m_fileReader->SetListener(this);
    m_avSynchronizer->SetListener(this);
    m_audioPipeline->SetListener(this);
    m_videoPipeline->SetListener(this);
}

Player::~Player() {
    m_fileReader->Stop();
    m_audioSpeaker->Stop();
    m_videoPipeline->Stop();

    m_fileReader = nullptr;
    m_avSynchronizer = nullptr;
    m_audioPipeline = nullptr;
    m_videoPipeline = nullptr;
    m_audioSpeaker = nullptr;
    m_videoDisplayView = nullptr;
    m_fileWriter = nullptr;

    m_glContext->DoneCurrent(GLContextIndex::GUI);
}

bool Player::Open(const std::string& url) {
    if (!m_fileReader) {
        return false;
    }
    if (!m_fileReader->Open(url)) {
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(m_openFileListenerMutex);
        if (m_openFileListener) {
            m_openFileListener->NotifyOpenFileSuccess(m_fileReader->GetVideoWidth(), m_fileReader->GetVideoHeight());
        }
    }
    return true;
}

void Player::Play() {
    if (!m_fileReader) {
        return;
    }
    m_fileReader->Start();
    m_playing = true;
}

void Player::Pause() {
    if (!m_fileReader) {
        return;
    }
    m_fileReader->Pause();
    m_playing = false;
}

void Player::Seek(double progress) {
    if (!m_fileReader) {
        return;
    }
    m_fileReader->Seek(progress, IsPlaying());
    m_avSynchronizer->Reset();
}

bool Player::IsPlaying() {
    return m_playing;
}

bool Player::IsRecording() {
    return m_recording;
}

void Player::StartRecording(const std::string& path) {
    if (!m_fileReader) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_fileWriterMutex);
    m_fileWriter = std::shared_ptr<IFileWriter>(IFileWriter::Create(m_glContext));
    RecordFileParam param;
    param.width = m_fileReader->GetVideoWidth();
    param.height = m_fileReader->GetVideoHeight();
    m_recording = m_fileWriter->Start(path, param);
}

void Player::StopRecording() {
    std::lock_guard<std::mutex> lock(m_fileWriterMutex);
    if (m_fileWriter) {
        m_fileWriter->Stop();
        m_fileWriter = nullptr;
        m_recording = false;
    }
}

void Player::AddVideoFilter(VideoFilterType type) {
    if (m_videoDisplayView) {
        m_videoDisplayView->AddVideoFilter(type);
    }
}

void Player::RemoveVideoFilter(VideoFilterType type) {
    if (m_videoDisplayView) {
        m_videoDisplayView->RemoveVideoFilter(type);
    }
}

void Player::OnFileReaderNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    if (m_avSynchronizer) {
        m_avSynchronizer->NotifyAudioSamples(audioSamples);
    }
}

void Player::OnFileReaderNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (m_avSynchronizer) {
        m_avSynchronizer->NotifyVideoFrame(videoFrame);
    }
}

void Player::OnAVSynchronizerNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    // LogDebug("OnAVSynchronizerNotifyAudioSamples");
    if (m_audioPipeline) {
        m_audioPipeline->NotifyAudioSamples(audioSamples);
    }
}

void Player::OnAVSynchronizerNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    if (m_videoPipeline) {
        m_videoPipeline->NotifyVideoFrame(videoFrame);
    }
}

void Player::OnAudioPipelineNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) {
    if (!audioSamples) {
        return;
    }
    if (m_audioSpeaker) {
        m_audioSpeaker->PlayAudioSamples(audioSamples);
    }

    {
        std::lock_guard<std::mutex> lock(m_fileWriterMutex);
        if (m_fileWriter && m_recording) {
            m_fileWriter->NotifyAudioSamples(audioSamples);
        }
    }

    {
        std::lock_guard<std::mutex> lock(m_playbackListenerMutex);
        if (m_playbackListener) {
            // LogDebug(audioSamples->getTimeStamp(), " ", m_fileReader->GetDuration());
            m_playbackListener->NotifyPlaybackTimeChange(audioSamples->getTimeStamp(), m_fileReader->GetDuration());
        }
    }
}

void Player::OnVideoPipelineNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) {
    m_videoDisplayView->NotifyVideoFrame(videoFrame);
    std::lock_guard<std::mutex> lock(m_fileWriterMutex);
    if (m_fileWriter && m_recording) {
        m_fileWriter->NotifyVideoFrame(videoFrame);
    }
}

void Player::SetPlaybackListener(std::shared_ptr<IPlaybackListener> listener) {
    std::lock_guard<std::mutex> lock(m_playbackListenerMutex);
    m_playbackListener = listener;
}

void Player::SetVideoDisplayView(std::shared_ptr<IVideoDisplayView> view) {
    m_videoDisplayView = view;
}

void Player::SetOpenFileListener(std::shared_ptr<IOpenFileListener> listener) {
    std::lock_guard<std::mutex> lock(m_openFileListenerMutex);
    m_openFileListener = listener;
}
}
