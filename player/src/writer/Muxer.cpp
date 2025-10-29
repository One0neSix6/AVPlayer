#include "Muxer.h"

extern "C" {
#include "libavutil/opt.h"
}

#include "../test/debug.h"

namespace av {

IMuxer* IMuxer::Create() {
    return new Muxer();
}

Muxer::Muxer() {}

Muxer::~Muxer() {
    if (m_formatContext) {
        av_write_trailer(m_formatContext);
        avio_closep(&m_formatContext->pb);
        avformat_free_context(m_formatContext);
        m_formatContext = nullptr;
    }
}

bool Muxer::Init(const std::string& filePath, const FileParam& param) {
    std::lock_guard<std::mutex> lock(m_formatContextMutex);
    // 创建输出上下文
    if (avformat_alloc_output_context2(&m_formatContext, nullptr, "mp4", filePath.c_str()) < 0) {
        LogDebug("Muxer alloc output context fail");
        return false;
    }
    // 创建音视频流
    m_audioInfo.stream = avformat_new_stream(m_formatContext, nullptr);
    if (m_audioInfo.stream == nullptr) {
        LogDebug("muxer new audio stream fail");
        return false;
    }
    m_videoInfo.stream = avformat_new_stream(m_formatContext, nullptr);
    if (m_videoInfo.stream == nullptr) {
        LogDebug("muxer new video stream fail");
        return false;
    }

    // 设置音视频流参数
    AVCodec* codec = avcodec_find_encoder(AV_CODEC_ID_AAC);
    if (codec) {
        AVCodecContext* codecContext = avcodec_alloc_context3(codec);
        if (codecContext) {
            codecContext->sample_rate = param.audioInfo.sampleRate;
            codecContext->channel_layout = av_get_default_channel_layout(param.audioInfo.channels);
            codecContext->time_base = {1, param.audioInfo.sampleRate};
            codecContext->channels = param.audioInfo.channels;
            codecContext->sample_fmt = AV_SAMPLE_FMT_FLTP;
            codecContext->bit_rate = 128000;
            codecContext->frame_size = 1024;

            if (avcodec_open2(codecContext, codec, nullptr) == 0) {
                avcodec_parameters_from_context(m_audioInfo.stream->codecpar, codecContext);
                m_audioInfo.stream->time_base = codecContext->time_base;
            }
            avcodec_free_context(&codecContext);
        }
    }
    codec = avcodec_find_encoder(AV_CODEC_ID_H264);
    if (codec) {
        AVCodecContext* codecContext = avcodec_alloc_context3(codec);
        if (codecContext) {
            codecContext->width = param.videoInfo.width;
            codecContext->height = param.videoInfo.height;
            av_opt_set(codecContext->priv_data, "preset", "medium", 0);
            av_opt_set(codecContext->priv_data, "crf", "23", 0);
            int fps = static_cast<int>(param.videoInfo.fps);
            codecContext->time_base = {1, fps};
            codecContext->framerate = {fps, 1};
            codecContext->gop_size = fps;
            codecContext->max_b_frames = 1;
            codecContext->pix_fmt = AV_PIX_FMT_YUV420P;
            if (avcodec_open2(codecContext, codec, nullptr) == 0) {
                avcodec_parameters_from_context(m_videoInfo.stream->codecpar, codecContext);
                m_videoInfo.stream->time_base = codecContext->time_base;
            }
            avcodec_free_context(&codecContext);
        }
    }

    // 打开输出文件
    if (!(m_formatContext->oformat->flags & AVFMT_NOFILE)) {
        if (avio_open(&m_formatContext->pb, filePath.c_str(), AVIO_FLAG_WRITE) < 0) {
            return false;
        }
    }

    // 写文件头
    AVDictionary* movOpt = nullptr;
    av_dict_set(&movOpt, "movflags", "faststart", 0);
    auto ret = avformat_write_header(m_formatContext, &movOpt);
    if (ret < 0) {
        char errbuf[128];
        av_strerror(ret, errbuf, sizeof(errbuf));
        return false;
    }
    return true;
}

void Muxer::NotifyAudioPacket(std::shared_ptr<IAVPacket> packet) {
    if (packet == nullptr || packet->avPacket == nullptr) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_muxerMutex);
    if (m_audioInfo.stream && !m_audioInfo.isFinish) {
        AVPacket* out = av_packet_alloc();
        av_packet_ref(out, packet->avPacket);
        out->stream_index = m_audioInfo.stream->index;
        out->pts = av_rescale_q(out->pts, packet->timeBase, m_audioInfo.stream->time_base);
        out->dts = av_rescale_q(out->dts, packet->timeBase, m_audioInfo.stream->time_base);
        out->duration = av_rescale_q(out->duration, packet->timeBase, m_audioInfo.stream->time_base);
        av_interleaved_write_frame(m_formatContext, out);
        av_packet_free(&out);
    }
}

void Muxer::NotifyVideoPacket(std::shared_ptr<IAVPacket> packet) {
    if (packet == nullptr || packet->avPacket == nullptr) {
        return;
    }
    std::lock_guard<std::mutex> lock(m_muxerMutex);
    if (m_videoInfo.stream && !m_videoInfo.isFinish) {
        AVPacket* out = av_packet_alloc();
        av_packet_ref(out, packet->avPacket);
        out->stream_index = m_videoInfo.stream->index;
        out->pts = av_rescale_q(out->pts, packet->timeBase, m_videoInfo.stream->time_base);
        out->dts = av_rescale_q(out->dts, packet->timeBase, m_videoInfo.stream->time_base);
        out->duration = av_rescale_q(out->duration, packet->timeBase, m_videoInfo.stream->time_base);
        av_interleaved_write_frame(m_formatContext, out);
        av_packet_free(&out);
    }
}

void Muxer::NotifyAudioFinish() {
    std::lock_guard<std::mutex> lock(m_muxerMutex);
    m_audioInfo.isFinish = true;
}

void Muxer::NotifyVideoFinish() {
    std::lock_guard<std::mutex> lock(m_muxerMutex);
    m_videoInfo.isFinish = true;
}

}
