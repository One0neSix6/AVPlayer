#pragma once

#include <memory>
#include <atomic>
#include <mutex>

#include "IPlayer.h"
#include "../interface/IFileReader.h"
#include "AVSynchronizer.h"
#include "../interface/IAudioPipeline.h"
#include "../interface/IVideoPipeline.h"
#include "../interface/IAudioSpeaker.h"
#include "IPlaybackListener.h"
#include "IVideoDisplayView.h"
#include "../interface/IFileWriter.h"

namespace av {

class Player final : public IPlayer,
                     public IFileReader::Listener,
                     public AVSynchronizer::Listener,
                     public IAudioPipeline::Listener,
                     public IVideoPipeline::Listener {
public:
    explicit Player(std::shared_ptr<GLContext> glContext);
    ~Player() override;

    // IPlayer
    bool Open(const std::string& url) override;
    void Play() override;
    void Pause() override;
    void Seek(double progress) override;

    void AddVideoFilter(VideoFilterType type) override;
    void RemoveVideoFilter(VideoFilterType type) override;

    bool IsPlaying() override;
    bool IsRecording() override;

    void StartRecording(const std::string& path) override;
    void StopRecording() override;

    // IFileReader::Listener
    void OnFileReaderNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
    void OnFileReaderNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;
    void OnFileReaderNotifyOpenFileSuccess(const FileParam& param) override;

    // AVSynchronizer::Listener
    void OnAVSynchronizerNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
    void OnAVSynchronizerNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;

    // IAudioPipeline::Listener
    void OnAudioPipelineNotifyAudioSamples(std::shared_ptr<IAudioSamples> audioSamples) override;
    // IVideoPipeline::Listener
    void OnVideoPipelineNotifyVideoFrame(std::shared_ptr<IVideoFrame> videoFrame) override;

    void SetPlaybackListener(std::shared_ptr<IPlaybackListener> listener) override;
    void SetVideoDisplayView(std::shared_ptr<IVideoDisplayView> view) override;
    void SetOpenFileListener(std::shared_ptr<IOpenFileListener> listener) override;
private:
    // 文件读取（读取文件、获取原始音视频数据、解码、重采样/格式转换等处理）
    std::shared_ptr<IFileReader> m_fileReader;
    // 音画同步
    std::shared_ptr<AVSynchronizer> m_avSynchronizer;
    // 音视频处理管线，处理音画同步后的数据
    std::shared_ptr<IAudioPipeline> m_audioPipeline;
    std::shared_ptr<IVideoPipeline> m_videoPipeline;
    // 音频播放器
    std::shared_ptr<IAudioSpeaker> m_audioSpeaker;
    // 播放器回调
    std::shared_ptr<IPlaybackListener> m_playbackListener;
    std::mutex m_playbackListenerMutex;
    // 打开文件后的回调，将部分参数传给 OpenGL
    std::shared_ptr<IOpenFileListener> m_openFileListener;
    std::mutex m_openFileListenerMutex;
    // 文件录制导出
    std::shared_ptr<IFileWriter> m_fileWriter;
    std::mutex m_fileWriterMutex;

    std::atomic<bool> m_playing{false};
    std::atomic<bool> m_recording{false};

    std::shared_ptr<GLContext> m_glContext;
    std::shared_ptr<IVideoDisplayView> m_videoDisplayView;

    FileParam m_fileParam;
};

}