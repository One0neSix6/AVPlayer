#pragma once

namespace av {

enum class VideoFilterType {
    None,
    FlipVertical, // 垂直翻转
    Gray, // 灰度
    Invent // 反转色相
};

}